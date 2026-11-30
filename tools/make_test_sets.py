"""Build per-type and mixed ITCH 5.0 test files from a full BinaryFILE day.

Every output file is valid BinaryFILE: whole [2-byte BE length][message]
records, never a partial message. The source file is only read.

Output (under <out_dir>):
  by_type/<T>_<name>/<T>_<N>.itch   first N messages of type T in the day,
                                    for N in 1, 10, 100, 1000, 10000. A size
                                    is skipped when the day has fewer than N
                                    of that type; <T>_all.itch then holds
                                    every one there is.
  mixed/slice_<time>_<N>.itch       N consecutive messages of the real stream
                                    starting at the first message at or after
                                    <time>.
  mixed/every_type_<N>.itch         N of each type the day has (or all of it,
                                    if fewer), interleaved round-robin.
  mixed/random_<N>_seed<S>.itch     N messages drawn at random from the
                                    per-type pools, equal weight per type,
                                    fixed seed so it is reproducible.
  manifest.json                     per-file total and per-type counts.
  MANIFEST.md                       the same, as tables.

usage: python3 -I tools/make_test_sets.py <source> <out_dir>
Takes about 10 minutes on a full day. Check the result afterwards with
tools/verify_test_sets.py.
"""
import json
import mmap
import os
import random
import sys

NS = 1_000_000_000

# ITCH 5.0 message lengths, including the type byte.
SPEC = {
    "S": (12, "system_event"),
    "R": (39, "stock_directory"),
    "H": (25, "stock_trading_action"),
    "Y": (20, "reg_sho_restriction"),
    "L": (26, "market_participant_position"),
    "V": (35, "mwcb_decline_level"),
    "W": (12, "mwcb_status"),
    "K": (28, "ipo_quoting_period_update"),
    "J": (35, "luld_auction_collar"),
    "h": (21, "operational_halt"),
    "A": (36, "add_order"),
    "F": (40, "add_order_mpid"),
    "E": (31, "order_executed"),
    "C": (36, "order_executed_with_price"),
    "X": (23, "order_cancel"),
    "D": (19, "order_delete"),
    "U": (35, "order_replace"),
    "P": (44, "trade"),
    "Q": (40, "cross_trade"),
    "B": (19, "broken_trade"),
    "I": (50, "noii"),
    "N": (20, "retail_price_improvement"),
    "O": (48, "direct_listing_capital_raise"),
}
ORDER = list(SPEC)  # spec order, used for every table and round-robin
SIZES = [1, 10, 100, 1000, 10000]
POOL = max(SIZES)


def hms(h, m, s=0):
    return (h * 3600 + m * 60 + s) * NS


# (label, start time). Each gets one file per SLICE_SIZES entry.
SLICE_TIMES = [
    ("0000_start_of_day", 0),
    ("0700_premarket", hms(7, 0)),
    ("0930_market_open", hms(9, 30)),
    ("1200_midday", hms(12, 0)),
    ("1559_close", hms(15, 59)),
    ("1700_after_hours", hms(17, 0)),
]
SLICE_SIZES = [100, 1000, 10000, 100000]
EVERY_TYPE_SIZES = [1, 10, 100]
RANDOM_MIXES = [(1000, 1), (10000, 2)]


def counts_of(records):
    c = {}
    for r in records:
        t = chr(r[2])
        c[t] = c.get(t, 0) + 1
    return {t: c[t] for t in ORDER if t in c}


def write(path, records, manifest, out, note):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        for r in records:
            f.write(r)
    manifest[os.path.relpath(path, out)] = {
        "messages": len(records),
        "bytes": sum(len(r) for r in records),
        "counts": counts_of(records),
        "note": note,
    }


def fmt_ns(ns):
    s, n = divmod(ns, NS)
    return f"{s // 3600:02d}:{s % 3600 // 60:02d}:{s % 60:02d}.{n:09d}"


def main(src, out):
    f = open(src, "rb")
    m = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
    size = len(m)

    pools = {t: [] for t in ORDER}
    day_counts = {t: 0 for t in ORDER}
    unknown = {}
    pending = sorted(SLICE_TIMES, key=lambda s: s[1])
    active = []  # [label, start_ns, start_offset, records, cap]
    done_slices = []
    cap = max(SLICE_SIZES)

    off = 0
    total = 0
    while off + 2 <= size:
        n = (m[off] << 8) | m[off + 1]
        end = off + 2 + n
        if n == 0 or end > size:
            sys.exit(f"bad record at offset {off}: length {n}")
        t = chr(m[off + 2])
        spec = SPEC.get(t)
        if spec is None:
            unknown[t] = unknown.get(t, 0) + 1
        elif n != spec[0]:
            sys.exit(f"type {t} at offset {off} has length {n}, spec says {spec[0]}")
        else:
            day_counts[t] += 1
            if len(pools[t]) < POOL:
                pools[t].append(m[off:end])

        if pending:
            ts = int.from_bytes(m[off + 7:off + 13], "big")
            while pending and ts >= pending[0][1]:
                label, start = pending.pop(0)
                active.append([label, start, off, ts, [], cap])
        if active:
            rec = m[off:end]
            still = []
            for a in active:
                a[4].append(rec)
                (done_slices if len(a[4]) >= a[5] else still).append(a)
            active = still

        total += 1
        off = end
        if total % 50_000_000 == 0:
            print(f"  {total:,} messages, {off / size:.0%}", flush=True)

    if off != size:
        sys.exit(f"{size - off} trailing bytes after the last whole record")
    done_slices.extend(active)  # a slice cut short by end of file

    manifest = {}

    for t in ORDER:
        pool = pools[t]
        if not pool:
            continue
        d = os.path.join(out, "by_type", f"{t}_{SPEC[t][1]}")
        for s in SIZES:
            if len(pool) >= s:
                write(os.path.join(d, f"{t}_{s}.itch"), pool[:s], manifest, out,
                      f"first {s} {t} messages of the day")
        if len(pool) < POOL and len(pool) not in SIZES:
            write(os.path.join(d, f"{t}_all.itch"), pool, manifest, out,
                  f"all {len(pool)} {t} messages of the day")

    mixed = os.path.join(out, "mixed")
    for label, start, start_off, first_ts, recs, _ in done_slices:
        for s in SLICE_SIZES:
            part = recs[:s]
            if len(part) < s:
                continue
            write(os.path.join(mixed, f"slice_{label}_{s}.itch"), part, manifest, out,
                  f"{s} consecutive messages from source offset {start_off}, "
                  f"first timestamp {fmt_ns(first_ts)}")

    present = [t for t in ORDER if pools[t]]
    for s in EVERY_TYPE_SIZES:
        recs = []
        for i in range(s):
            for t in present:
                if i < len(pools[t]):
                    recs.append(pools[t][i])
        write(os.path.join(mixed, f"every_type_{s}.itch"), recs, manifest, out,
              f"up to {s} of each type present, interleaved round-robin")

    for s, seed in RANDOM_MIXES:
        rng = random.Random(seed)
        recs = [rng.choice(pools[rng.choice(present)]) for _ in range(s)]
        write(os.path.join(mixed, f"random_{s}_seed{seed}.itch"), recs, manifest, out,
              f"{s} messages, type chosen uniformly, then a message from that "
              f"type's first-{POOL} pool, random.Random({seed})")

    day = {
        "source": os.path.basename(src),
        "messages": total,
        "bytes": size,
        "counts": {t: day_counts[t] for t in ORDER},
        "unknown_types": unknown,
    }
    with open(os.path.join(out, "manifest.json"), "w") as fh:
        json.dump({"day": day, "files": manifest}, fh, indent=1)
    write_md(os.path.join(out, "MANIFEST.md"), day, manifest)
    print(f"wrote {len(manifest)} files to {out}")


def write_md(path, day, manifest):
    L = ["# Test sets", "",
         f"Generated by `tools/make_test_sets.py` from `{day['source']}` "
         f"({day['messages']:,} messages, {day['bytes']:,} bytes).",
         "Check the files against this manifest with `tools/verify_test_sets.py`.",
         "", "## Whole day, per type", "",
         "| Type | Name | Messages in day |", "|---|---|---|"]
    for t in ORDER:
        L.append(f"| {t} | {SPEC[t][1]} | {day['counts'][t]:,} |")
    missing = [t for t in ORDER if day["counts"][t] == 0]
    if missing:
        L += ["", "Types with no messages on this day (no by_type files): "
              + ", ".join(missing) + "."]

    L += ["", "## by_type", "",
          "Each file holds only one type, so the expected count is the number "
          "in the file name (or the count shown for `_all`).", "",
          "| File | Messages | Bytes |", "|---|---|---|"]
    for name, e in manifest.items():
        if name.startswith("by_type/"):
            L.append(f"| `{name}` | {e['messages']:,} | {e['bytes']:,} |")

    L += ["", "## mixed", "",
          "| File | Messages | Bytes | Per-type counts |", "|---|---|---|---|"]
    for name, e in manifest.items():
        if name.startswith("mixed/"):
            per = ", ".join(f"{t}: {c:,}" for t, c in e["counts"].items())
            L.append(f"| `{name}` | {e['messages']:,} | {e['bytes']:,} | {per} |")
    L += ["", "### How the mixed files were made", ""]
    for name, e in manifest.items():
        if name.startswith("mixed/"):
            L.append(f"- `{name}`: {e['note']}.")
    with open(path, "w") as fh:
        fh.write("\n".join(L) + "\n")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

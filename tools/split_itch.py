"""Split a NASDAQ BinaryFILE ITCH 5.0 day into small test fixtures.

Every fixture is valid BinaryFILE: whole [2-byte BE length][message] records,
never a partial message. The source file is only read.

usage: python3 -I tools/split_itch.py <source> <out_dir>
"""
import mmap
import os
import sys

BUF = 32 * 1024  # matches HOT_BUFFER_SIZE (L1D / 2 on Apple Silicon)
NS = 1_000_000_000

def hms(h, m, s=0):
    return (h * 3600 + m * 60 + s) * NS

# ITCH 5.0 spec section 1 message categories.
CATEGORIES = {
    "system_event":  b"S",
    "stock_related": b"RHYLVWKJh",
    "add_order":     b"AF",
    "modify_order":  b"ECXDU",
    "trade":         b"PQB",
    "noii":          b"I",
    "rpii":          b"N",
    "dlcr":          b"O",
}

# Contiguous slices: (name, start time, byte cap). Start = first message at or
# after that time; messages are taken while the total stays <= cap.
SINGLE = [
    ("single_01_start_of_day", 0,              BUF),
    ("single_02_premarket",    hms(8, 0),      BUF),
    ("single_03_market_open",  hms(9, 30),     BUF),
    ("single_04_market_close", hms(16, 0),     BUF),
]
MULTI = [
    ("multi_01_2.5_buffers_0400",  hms(4, 0),      int(BUF * 2.5)),
    ("multi_02_10_buffers_0930",   hms(9, 30, 5),  BUF * 10),
    ("multi_03_100_buffers_1300",  hms(13, 0),     BUF * 100),
]

def ts(m, off):
    # Timestamp is message bytes 5..10; the record starts with a 2-byte length.
    return int.from_bytes(m[off + 7:off + 13], "big")

def main(src, out):
    f = open(src, "rb")
    m = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
    size = len(m)

    slices = sorted(SINGLE + MULTI, key=lambda s: s[1])
    pending = list(slices)
    slice_start = {}

    per_type_cap = BUF  # enough to fill any category on its own
    per_type = {t: [] for t in b"".join(CATEGORIES.values())}
    per_type_bytes = {t: 0 for t in per_type}

    off = 0
    idx = 0
    while off + 2 <= size:
        n = (m[off] << 8) | m[off + 1]
        end = off + 2 + n
        if end > size:
            sys.exit(f"source truncated at offset {off}")
        t = m[off + 2]
        if pending and ts(m, off) >= pending[0][1]:
            while pending and ts(m, off) >= pending[0][1]:
                slice_start[pending.pop(0)[0]] = off
        if t in per_type and per_type_bytes[t] + 2 + n <= per_type_cap:
            per_type[t].append((idx, off, end))
            per_type_bytes[t] += 2 + n
        off = end
        idx += 1
    if off != size:
        sys.exit(f"trailing {size - off} bytes do not form a record")

    os.makedirs(os.path.join(out, "single_buffer"), exist_ok=True)
    os.makedirs(os.path.join(out, "category"), exist_ok=True)
    os.makedirs(os.path.join(out, "multi_buffer"), exist_ok=True)

    for name, _, cap in slices:
        start = slice_start[name]
        o = start
        while o + 2 <= size:
            n = (m[o] << 8) | m[o + 1]
            if o + 2 + n - start > cap:
                break
            o += 2 + n
        sub = "single_buffer" if name.startswith("single") else "multi_buffer"
        with open(os.path.join(out, sub, name + ".itch"), "wb") as w:
            w.write(m[start:o])

    # Category files: round-robin across the category's types so rare types are
    # represented, then restore original stream order.
    for cat, types in CATEGORIES.items():
        queues = {t: list(per_type[t]) for t in types}
        chosen, total = [], 0
        progress = True
        while progress:
            progress = False
            for t in types:
                q = queues[t]
                if q and total + (q[0][2] - q[0][1]) <= BUF:
                    rec = q.pop(0)
                    chosen.append(rec)
                    total += rec[2] - rec[1]
                    progress = True
        chosen.sort()
        with open(os.path.join(out, "category", cat + ".itch"), "wb") as w:
            for _, a, b in chosen:
                w.write(m[a:b])

    print(f"scanned {idx} messages, {size} bytes")

if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

"""Check every fixture frames cleanly and write MANIFEST.md with per-type counts.

usage: python3 -I tools/verify_fixtures.py <fixtures_dir>
"""
import collections
import os
import sys

BUF = 32 * 1024
NS = 1_000_000_000

# Expected total size (type byte included) per ITCH 5.0 message type.
SIZES = {
    "S": 12, "R": 39, "H": 25, "Y": 20, "L": 26, "V": 35, "W": 12, "K": 28,
    "J": 35, "h": 21, "A": 36, "F": 40, "E": 31, "C": 36, "X": 23, "D": 19,
    "U": 35, "P": 44, "Q": 40, "B": 19, "I": 50, "N": 20, "O": 48,
}

def fmt_ts(ns):
    s, frac = divmod(ns, NS)
    return f"{s // 3600:02d}:{s % 3600 // 60:02d}:{s % 60:02d}.{frac:09d}"

def scan(path):
    data = open(path, "rb").read()
    off, counts, first, last = 0, collections.Counter(), None, None
    straddle = 0
    while off < len(data):
        if off + 2 > len(data):
            raise ValueError(f"partial length prefix at {off}")
        n = int.from_bytes(data[off:off + 2], "big")
        if off + 2 + n > len(data):
            raise ValueError(f"partial message at {off}")
        t = chr(data[off + 2])
        if SIZES.get(t) != n:
            raise ValueError(f"type {t!r} at {off} has length {n}, expected {SIZES.get(t)}")
        t_ns = int.from_bytes(data[off + 7:off + 13], "big")
        first = t_ns if first is None else first
        last = t_ns
        if off // BUF != (off + 2 + n - 1) // BUF:
            straddle += 1
        counts[t] += 1
        off += 2 + n
    return len(data), counts, first, last, straddle

def main(root):
    lines = [
        "# ITCH 5.0 test fixtures",
        "",
        "Cut from `S121225-v50.txt` (NASDAQ sample day, BinaryFILE framing).",
        "Every file is whole `[2-byte BE length][message]` records: no partial",
        "messages at the end. `Straddles` counts messages that cross a 32 KB",
        "(32,768-byte) read boundary inside the file.",
        "",
    ]
    for sub in ("single_buffer", "category", "multi_buffer"):
        lines += [f"## {sub}", "",
                  "| File | Bytes | Messages | Straddles | First ts | Last ts | Per-type counts |",
                  "|---|---:|---:|---:|---|---|---|"]
        for name in sorted(os.listdir(os.path.join(root, sub))):
            size, counts, first, last, straddle = scan(os.path.join(root, sub, name))
            per = " ".join(f"{t}:{c}" for t, c in sorted(counts.items()))
            lines.append(f"| `{name}` | {size:,} | {sum(counts.values()):,} | {straddle} | "
                         f"{fmt_ts(first)} | {fmt_ts(last)} | {per} |")
        lines.append("")
    with open(os.path.join(root, "MANIFEST.md"), "w") as w:
        w.write("\n".join(lines))
    print("\n".join(lines))

if __name__ == "__main__":
    main(sys.argv[1])

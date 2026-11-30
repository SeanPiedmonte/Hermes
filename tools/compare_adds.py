"""Compare hermes' printed Add Orders against an independent decode of a fixture.

usage: python3 -I compare_adds.py <fixture.itch> <hermes_output.txt>
"""
import re
import sys

FIELDS = ["TrackingNumber", "Timestamp", "Stock", "StockLocate",
          "OrderReferenceNumber", "BuySellIndicator", "Shares", "Price"]

def truth(path):
    d = open(path, "rb").read()
    off, adds = 0, []
    while off < len(d):
        n = int.from_bytes(d[off:off + 2], "big")
        m = d[off + 2:off + 2 + n]
        if m[0:1] in (b"A", b"F"):
            adds.append({
                "file_off": off,
                "StockLocate": int.from_bytes(m[1:3], "big"),
                "TrackingNumber": int.from_bytes(m[3:5], "big"),
                "Timestamp": int.from_bytes(m[5:11], "big"),
                "OrderReferenceNumber": int.from_bytes(m[11:19], "big"),
                "BuySellIndicator": m[19],
                "Shares": int.from_bytes(m[20:24], "big"),
                "Stock": m[24:32].decode("latin-1"),
                "Price": int.from_bytes(m[32:36], "big"),
            })
        off += 2 + n
    return adds

def printed(path):
    adds, cur = [], None
    for line in open(path, encoding="latin-1"):
        if line.startswith("ADD ORDER"):
            cur = {}
            adds.append(cur)
            continue
        if cur is None:
            continue
        mm = re.match(r"\s+(\w+)\s*:\s?(.*)$", line.rstrip("\n"))
        if mm and mm.group(1) in FIELDS:
            v = mm.group(2)
            cur[mm.group(1)] = v if mm.group(1) == "Stock" else int(v)
        elif not line.startswith(" "):
            cur = None
    return adds

def same(f, a, b):
    return a == b if f == "Stock" else a == b

def main(fix, out):
    t, p = truth(fix), printed(out)
    print(f"fixture adds: {len(t)}  printed adds: {len(p)}")
    n = min(len(t), len(p))
    bad = []
    for f in FIELDS:
        good = sum(1 for i in range(n) if same(f, t[i][f], p[i].get(f)))
        print(f"  {f:22s} {good}/{n}")
    for i in range(n):
        diffs = [f for f in FIELDS if not same(f, t[i][f], p[i].get(f))]
        if diffs:
            bad.append((i, diffs))
    for i, diffs in bad[:5]:
        print(f"\nmismatch add #{i} (fixture offset {t[i]['file_off']}):")
        for f in diffs:
            print(f"  {f}: expected={t[i][f]!r} got={p[i].get(f)!r}")
    if t:
        print(f"\nlast add: expected ref={t[-1]['OrderReferenceNumber']} "
              f"got ref={p[-1].get('OrderReferenceNumber') if p else None}")
    print("RESULT:", "PASS" if not bad and len(t) == len(p) else f"FAIL ({len(bad)} adds differ)")

if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

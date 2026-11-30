"""Compare hermes' per-type message counts against the fixture itself.

Counts the type label lines hermes prints and compares them with an
independent count of the type bytes in the fixture. Debug lines are ignored.
hermes currently prints the same "ADD ORDER" label for A and F, so those two
are compared as one combined count.

usage: python3 -I tools/check_counts.py <fixture.itch> <hermes_output.txt>
exit status: 0 if every count matches, 1 otherwise
"""
import sys
from collections import Counter

LABELS = {
    "SYSTEM_EVENT_MESSAGE": "S",
    "STOCK_DIRECTORY_MESSAGE": "R",
    "STOCK_TRADING_ACTION_MESSAGE": "H",
    "REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR": "Y",
    "MARKET_PARTICIPANT_POSITION_MESSAGE": "L",
    "MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE": "V",
    "MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE": "W",
    "QUOTING_PERIOD_UPDATE": "K",
    "LULD_AUCTION_COLLAR": "J",
    "OPERATIONAL_HALT": "h",
    "ADD_ORDER_ORDER_EXECUTED_MESSAGE": "E",
    "ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE": "C",
    "ORDER_CANCEL_MESSAGE": "X",
    "ORDER_DELETE_MESSAGE": "D",
    "ORDER_REPLACE_MESSAGE": "U",
    "TRADE_MESSAGE": "P",
    "CROSS_TRADE_MESSAGE": "Q",
    "BROKEN_TRADE_MESSAGE": "B",
    "NOII_MESSAGE": "I",
    "RETAIL_INTEREST_MESSAGE": "N",
    "DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE": "O",
}


def fixture_counts(path):
    d = open(path, "rb").read()
    c, off = Counter(), 0
    while off + 2 <= len(d):
        n = int.from_bytes(d[off:off + 2], "big")
        if n == 0 or off + 2 + n > len(d):
            break
        t = chr(d[off + 2])
        c["A+F" if t in "AF" else t] += 1
        off += 2 + n
    return c


def output_counts(path):
    c = Counter()
    for line in open(path, encoding="latin-1"):
        s = line.rstrip("\n")
        if s.startswith("ADD ORDER"):
            c["A+F"] += 1
        elif s in LABELS:
            c[LABELS[s]] += 1
        elif s.startswith("Error Not a Correct Message"):
            c["unknown"] += 1
    return c


def main(fix, out):
    want, got = fixture_counts(fix), output_counts(out)
    ok = True
    print(f"{'type':8s} {'fixture':>9s} {'hermes':>9s}")
    for t in sorted(set(want) | set(got)):
        mark = "" if want[t] == got[t] else "   <-- mismatch"
        ok &= not mark
        print(f"{t:8s} {want[t]:9d} {got[t]:9d}{mark}")
    print(f"{'total':8s} {sum(want.values()):9d} {sum(got.values()):9d}")
    print("RESULT:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))

"""Check every file listed in a test-set manifest.json against its contents.

Recounts each file from its bytes: framing must be whole records with no
trailing bytes, and the total and per-type counts must equal the manifest.

usage: python3 -I tools/verify_test_sets.py <test_sets_dir>
exit status: 0 if every file matches, 1 otherwise
"""
import json
import os
import sys


def recount(path):
    d = open(path, "rb").read()
    c, off, n_msgs = {}, 0, 0
    while off + 2 <= len(d):
        n = int.from_bytes(d[off:off + 2], "big")
        if n == 0 or off + 2 + n > len(d):
            return None, f"bad record at offset {off}"
        t = chr(d[off + 2])
        c[t] = c.get(t, 0) + 1
        n_msgs += 1
        off += 2 + n
    if off != len(d):
        return None, f"{len(d) - off} trailing bytes"
    return (n_msgs, len(d), c), None


def main(root):
    man = json.load(open(os.path.join(root, "manifest.json")))
    bad = 0
    for name, e in man["files"].items():
        got, err = recount(os.path.join(root, name))
        if err:
            print(f"FAIL {name}: {err}")
            bad += 1
            continue
        n, size, c = got
        if n != e["messages"] or size != e["bytes"] or c != e["counts"]:
            print(f"FAIL {name}: manifest {e['messages']} msgs {e['counts']}, "
                  f"file {n} msgs {c}")
            bad += 1
    print(f"{len(man['files']) - bad}/{len(man['files'])} files match the manifest")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))

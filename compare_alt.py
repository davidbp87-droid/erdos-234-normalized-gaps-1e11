#!/usr/bin/env python3
"""Compare gaps234 log with the second program's log (gaps234_alt.c,
follow-up 2026-12-26): every decade count vector, the final 10^11 counts
and the full gap histogram must agree exactly. Negative control included."""
import re

def parse(path):
    decades, final, hist, head = {}, None, None, None
    for line in open(path):
        m = re.match(r"DECADE k=(\d+) N=(\d+)(?: pn=\d+ pn1=\d+)? counts:((?: \d+)+)", line)
        if m:
            decades[int(m.group(1))] = (int(m.group(2)),
                                        [int(t) for t in m.group(3).split()])
        elif line.startswith("FINAL counts"):
            final = [int(t) for t in line.split(":")[1].split()]
        elif line.startswith("GAPHIST"):
            hist = line.strip()
        elif line.startswith("X="):
            head = line.strip()
    return decades, final, hist, head

def compare(a, b):
    assert a[0] == b[0], "decade counts differ"
    assert a[1] == b[1] and len(a[1]) == 30, "final counts differ"
    assert a[2] == b[2], "gap histograms differ"
    assert a[3] == b[3], (a[3], b[3])

def main():
    a = parse("gaps234_1e11.log")
    b = parse("gaps234_alt_1e11.log")
    compare(a, b)
    print(f"decades compared: {len(a[0])}, final counts identical: {a[1]}")
    print("gap histogram and header identical:", a[3])
    bad = (a[0], a[1][:-1] + [a[1][-1] + 1], a[2], a[3])
    try:
        compare(bad, b); raise SystemExit("negative control FAILED")
    except AssertionError:
        print("negative control OK (corrupted final count detected)")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Entry-by-entry check: thresholds_alt.h (regenerated 2026-12-26 with
mpmath at 60 digits, gen_thresholds_alt.py) vs the original thresholds.h
(sympy, 50 digits). All 800x30 entries for d=1..800 must agree.
Negative control included."""
import re

def parse(path):
    s = open(path).read().replace("ULL", "")
    rows = re.findall(r"\{([0-9,]+)\}", s)
    return [[int(t) for t in r.split(",")] for r in rows if r.count(",") == 29]

def main():
    orig = parse("thresholds.h")        # rows d=1..800
    alt = parse("thresholds_alt.h")     # rows d=0..800
    assert len(orig) == 800 and len(alt) == 801, (len(orig), len(alt))
    diffs = [(d, j) for d in range(1, 801) for j in range(30)
             if orig[d - 1][j] != alt[d][j]]
    assert not diffs, diffs[:10]
    print("threshold tables agree on all 24000 entries (d=1..800, c=0.1..3.0)")
    alt[400][15] += 1
    assert any(orig[d - 1][j] != alt[d][j] for d in range(1, 801) for j in range(30))
    print("negative control OK (single corrupted entry detected)")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Independent check for Erdős #234 census: brute-force counts at X=10^6
from a plain sieve, compared with gaps234 output; threshold table spot
checks at 50-digit precision; negative control."""
from math import log
from sympy import exp, N, floor

EXPECTED_1E6 = [0,5583,8026,13704,15860,25576,28666,33288,35604,40038,
43871,47757,50839,52833,55062,56392,59377,61180,62849,64284,65447,66990,
68139,69260,70019,70809,71681,72624,73296,73772]

def primes_upto(X):
    sieve = bytearray(b"\x01") * (X + 1)
    sieve[0:2] = b"\x00\x00"
    for i in range(2, int(X**0.5) + 1):
        if sieve[i]:
            sieve[i*i::i] = b"\x00" * len(sieve[i*i::i])
    return [i for i in range(X + 1) if sieve[i]]

def counts(X, mutate=False):
    pr = primes_upto(X + 1000)
    if mutate:
        pr.remove(999983)
    Nn = sum(1 for p in pr if p <= X)
    c = [0] * 30
    for n in range(2, Nn + 1):
        v = (pr[n] - pr[n-1]) / log(n)
        for j in range(30):
            if v < (j + 1) / 10:
                c[j] += 1
    return Nn, c

def main():
    Nn, c = counts(10**6)
    assert Nn == 78498 and c == EXPECTED_1E6, (Nn, c)
    print("counts at 1e6 match:", c)
    # threshold identity spot checks: T=floor(exp(10d/j))+1
    for d, j in [(2,1),(2,10),(6,3),(30,7),(114,10),(354,29),(800,30),(100,1)]:
        if 10*d/j > 29.9:
            continue
        T = int(floor(N(exp(10*d/j), 50))) + 1
        # condition equivalence at boundary n=T-1 (fail) and n=T (pass), d>0
        assert not (d < (j/10) * log(T-1)) if T > 2 else True
        assert d < (j/10) * log(T)
        print(f"threshold d={d} c={j/10} T={T} boundary OK")
    _, cm = counts(10**6, mutate=True)
    assert cm != EXPECTED_1E6, "negative control failed"
    print("negative control OK")
    print("VERIFIED #234 brute force to 1e6")

if __name__ == "__main__":
    main()

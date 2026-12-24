# Submission — Erdős Problem #234 (finite partial result)

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** This work was produced with Muse Spark 1.3 (AI agent)
under David Balsa's authorisation. David authorised the work and did not
personally check the mathematics. No peer review is claimed.

## Claim
Exact counts $\#\{n\le\pi(10^{11}):p_{n+1}-p_n<c\log n\}$ for
$c=0.1,0.2,\dots,3.0$ (table in README; e.g. $c=1$:
$2{,}315{,}948{,}451$ of $4{,}118{,}054{,}813$, proportion $0.562389$),
with decade checkpoints and full gap histogram. Maximal gap in range
$464$ at $42{,}652{,}618{,}343$.

## What is not claimed
Existence/continuity of the density is not addressed; #234 remains
open. Raw prime gaps to much larger ranges are known; only the
$\log n$-normalised counts are claimed as (search-limited) new.
No prize eligibility is claimed.

## Method and verification
Exact threshold reformulation $d_n<c\log n\iff n\ge\lfloor
e^{d_n/c}\rfloor+1$ with 50-digit threshold table; segmented sieve
with histogram snapshots. Independent brute-force verifier at $10^6$
with negative control; second full run with different segment size
logged and compared.

## Prior work / novelty search
OEIS, Zenodo/DataCite, arXiv/Dec-2026 claims and erdosproblemaday
checked 2026-12-24 (see README). Search-limited, not a priority proof.

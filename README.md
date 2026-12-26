# Erdős #234 — exact normalised prime-gap counts to 10^11 (finite partial result)

Problem: for each $c\ge0$, does the density of $n$ with
$(p_{n+1}-p_n)/\log n<c$ exist, and is it continuous in $c$? Open.
This package is finite data only; it does not solve #234 and no prize
is claimed. Raw prime gaps are known far beyond $10^{11}$ (e.g.
Oliveira e Silva et al. to $4\times10^{18}$); the claim here is only
the exact $\log n$-normalised threshold counts below, which we did
not find published (search-limited, see below).

## Result
Exact counts $\#\{n\le\pi(10^{11}):p_{n+1}-p_n<c\log n\}$,
$\pi(10^{11})=4{,}118{,}054{,}813$, maximal gap $464$ at
$p_n=42{,}652{,}618{,}343$ in range:

| c | count | proportion | c | count | proportion |
|---|---|---|---|---|---|
|0.1|195240195|0.047411|1.6|3121293167|0.757953|
|0.2|419611717|0.101896|1.7|3221177548|0.782209|
|0.3|804727858|0.195415|1.8|3293918007|0.799872|
|0.4|1018678386|0.247369|1.9|3364601981|0.817037|
|0.5|1252869548|0.304238|2.0|3457446974|0.839583|
|0.6|1562688734|0.379473|2.1|3516237895|0.853859|
|0.7|1758770418|0.427088|2.2|3570153596|0.866951|
|0.8|1902209840|0.461920|2.3|3624752633|0.880210|
|0.9|2143416595|0.520492|2.4|3666469460|0.890340|
|1.0|2315948451|0.562389|2.5|3710085418|0.900932|
|1.1|2480668974|0.602389|2.6|3747643664|0.910052|
|1.2|2649561299|0.643401|2.7|3777212830|0.917232|
|1.3|2765252486|0.671495|2.8|3817330395|0.926974|
|1.4|2922089838|0.709580|2.9|3846048656|0.933948|
|1.5|3041817665|0.738654|3.0|3870542833|0.939896|

Decade checkpoints and the full gap histogram are in
`gaps234_1e11.log`. Proportions lie below the heuristic $1-e^{-c}$
(e.g. $0.562$ vs $0.632$ at $c=1$), as expected at this range since
$\log n<\log p_n$; this comparison is heuristic only.

## Method
$d_n<c\log n\iff n\ge\lfloor e^{d_n/c}\rfloor+1=:T(d_n,c)$.
`thresholds.h` tabulates $T(d,j/10)$ for $d\le800$, generated at
50-digit precision (sympy) and capped at $10^{13}>\pi(10^{11})$.
Segmented odd-only sieve streams the gaps; snapshots of the
gap-size histogram at each threshold give the exact counts with no
floating-point comparison per gap.

## Reproduce
```
gcc -O2 -o gaps234 gaps234.c -lm
nice -n 10 ./gaps234 100000000000       # full run
nice -n 10 ./gaps234 100000000000 18    # second run, other segment size
python3 verify234.py                    # brute force to 10^6
```
`verify234.py` recounts directly from the definition at $10^6$,
spot-checks threshold boundaries at 50-digit precision, and includes
a negative control. The second full run is logged in
`gaps234_1e11_seg18.log` and must agree exactly. Follow-up 2026-12-26
(FOLLOWUP.md): a second, separately written program `gaps234_alt.c`
(bit-packed segments, difference-array counting, independently
regenerated 60-digit threshold table) was run over the full $10^{11}$
range; `compare_alt.py` and `check_thresholds.py` confirm exact
agreement on all decade/final counts, the gap histogram, and all
24,000 threshold entries.

## Novelty search (2026-12-24, search-limited)
OEIS, Zenodo/DataCite (incl. a Dec 2026 raw-gap census to $10^{12}$),
arXiv/Dec-2026 claims (Lean partial/conditional results on
normalisations and densities) and erdosproblemaday checked; no exact
$\log n$-normalised threshold table at this scale found. Raw gaps
themselves are not new. Not a proof of priority.

AI disclosure: produced with Muse Spark 1.3 under David Balsa's
authorisation; David did not personally check the mathematics.
No peer review claimed.

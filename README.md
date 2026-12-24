# Erdős Problem #244 — exact representability count for C=3/2 to 10^10 (partial)

Erdős #244 asks: for every C>1, does {p+⌊C^k⌋ : p prime, k≥0} have
positive lower density? Open, no prize. Romanoff proved it for integer C;
Ding proved it for almost every real C>1; a July 2026 working report
claims it for real algebraic integers C>1 whose other conjugates have
modulus ≤1. C=3/2 is rational but not an algebraic integer, so it is not
covered by those criteria; Ding's almost-every result does not by itself
cover a specified base.

## Result (exact, exhaustive)

For C=3/2, with shifts ⌊(3/2)^k⌋ computed exactly as ⌊3^k/2^k⌋
(56 distinct shifts ≤10^10, largest 7,262,907,400):

| X | #{n≤X : n=p+⌊(3/2)^k⌋} | ratio |
|---|---|---|
| 1,000 | 827 | 0.827000 |
| 10,000 | 8,053 | 0.805300 |
| 100,000 | 86,407 | 0.864070 |
| 1,000,000 | 899,666 | 0.899666 |
| 10,000,000 | 9,023,063 | 0.902306 |
| 100,000,000 | 91,565,351 | 0.915654 |
| 1,000,000,000 | 916,246,058 | 0.916246 |
| 10,000,000,000 | 9,210,799,513 | 0.921080 |

π(10^10) = 455,052,511 reproduced. Finite evidence only: a positive
ratio at 10^10 does not prove positive lower density.

## Method / verification

Segmented odd sieve to 10^10 building a prime bitset, then shift-and-OR
over the 56 exact shifts (`census244.c`); no floating point
for shifts, no probable-prime test. `verify.py` (stdlib only) recomputes
the shifts with exact fractions, recomputes counts to 10^7 by an
independent prime-list marking, checks monotonicity and π(10^10), and
runs negative controls. `./run.sh` = pilot + verifier; `FULL=1` reruns
10^10 and diffs the log.

## Novelty search (2026-12-24)

erdosproblems.com/244 (open), Erdős Problem a Day, OEIS (no sequence for
p+⌊(3/2)^k⌋ counts found), Zenodo/DataCite and web searches: no exact
census for C=3/2 found. Dated search, not a priority proof.

## Authorship / AI disclosure

Signed **David Balsa** <davidbp87@gmail.com>. Consent to publication: **yes**.
The work was carried out by an AI agent (Muse (Meta) Spark 1.3, with
adversarial subagent-style self-review: an independent standard-library
verifier, negative controls, and clean-copy rerun) at David Balsa's
direction; he authorised the work and its publication but did not
personally check the mathematics. No human peer review. Outcome:
**partial finite result only — no complete solution, no prize claim.**

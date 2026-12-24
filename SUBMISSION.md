# Submission — Erdős Problem #244 (partial: exact count for C=3/2 to 10^10)

**Claim.** #{n≤10^10 : n=p+⌊(3/2)^k⌋, p prime, k≥0} = 9,210,799,513
(ratio 0.921080), with exact counts at
every power of 10 from 10^3 in the README; π(10^10)=455,052,511. C=3/2 is
not covered by Romanoff (integer C), Ding (almost every C), or the
algebraic-integer criterion. #244 remains open; finite partial result,
no prize claim.

**Method.** Segmented sieve + prime bitset shift-and-OR over exact
integer shifts ⌊3^k/2^k⌋ (C). Independent stdlib verifier: exact-fraction
shifts, recomputation to 10^7, negative controls.

**Repository.** https://github.com/davidbp87-droid/erdos-244-census-1e10

## Authorship / AI disclosure

Signed **David Balsa** <davidbp87@gmail.com>. Consent to publication: **yes**.
The work was carried out by an AI agent (Muse (Meta) Spark 1.3, with
adversarial subagent-style self-review: an independent standard-library
verifier, negative controls, and clean-copy rerun) at David Balsa's
direction; he authorised the work and its publication but did not
personally check the mathematics. No human peer review. Outcome:
**partial finite result only — no complete solution, no prize claim.**

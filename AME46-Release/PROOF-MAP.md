# Proof map for the proposed minimum of 60

The question is the number of nonzero coordinates in a product of four local orthonormal bases. An arbitrary decomposition into product vectors measures something different. The existence of a real 60-term example is prior work. The proposed contribution is a universal lower bound for complex states.

## Two separate optimization steps

1. **Bound the classical entries first (§§2–4, pp. 2–10).** Multiply the normalized coefficients by six so that the three balanced 36 by 36 matrices are unitary. Each entry of modulus one, called a classical word, occupies an entire row and column by itself in every split. Write t for their number. The proposed bound t ≤ 19 applies in every basis at any support. This part maximizes t. A local change increasing t is a contradiction here even if it increases total support.
2. **Now minimize support (§5, pp. 10–11).** Suppose a counterexample exists and take a global minimum s over states and bases. Delete the t isolated entries and their rows and columns. Each remaining matrix has order p = 36 − t ≥ 17 and at least two entries on each line. Its 2p + h residual entries give s = 36 + p + h. Thus p + h ≤ 23. The replacement arguments in §6 must preserve all three unitarities and strictly reduce s. They can change t.

## Complete case list below 60

The order lemma in §5 rules out h = 1. For h = 0, 4, 5 the order p is even. For h = 2, 3 it is odd. At h = 6 only p = 17 fits. These restrictions leave eleven pairs. Each entry below is (p, h).

| Total s | §6, pp. 11–14 | §7, pp. 14–16 | §8, pp. 16–19 | §9, pp. 20–23 |
| --- | --- | --- | --- | --- |
| ≤52 | None by p ≥ 17 | — | — | — |
| 53 | (17, 0) fails parity | — | — | — |
| 54 | (18, 0) | — | — | — |
| 55 | — | (17, 2) | — | — |
| 56 | (20, 0) | (17, 3) | — | — |
| 57 | — | (19, 2) | — | — |
| 58 | (22, 0) | (19, 3) | (18, 4) | — |
| 59 | — | (21, 2) | (18, 5) | (17, 6) |

## Where to try to break the proof

- **§§3–4.** Check the rank-three product decomposition, simultaneous assignment of labels, reversibility of two-label choices and preservation of classical entries in a basis change. Verify that partial rows are handled when swaps are forced. A failure of the bound on t would reopen cases absent from the table.
- **§§5–8.** Distinguish a matrix operation used only to classify one block from a replacement of tensor entries in a state. Inspect disconnected components, first-use names and completeness of the exceptional-block forms. Classical completion applies once the residual budget has been filled. Short closures need their own argument.
- **§9.** A hypothetical state supplies doubly stochastic projections. Check that retaining possible matchings and propagating required edges preserves all positive weights, including fractional ones. Then check the symmetries, pairing and subset search. A shared single nonzero term cannot cancel for any complex phase. The new [verification notes](verification/README.md) separate the computational checks from these proof obligations.
- **§10, pp. 24–25.** The upper-bound calculation checks 7,776 Gram entries exactly for the transcription of Pandya’s Table I. A one-sign perturbation fails 12 entries. This check is independent of the lower bound.

The [source map](REPRODUCE.md) identifies the programs and transcripts. A zero count excludes actual states only if every admissible state reaches the relevant search and every deletion is sound. This project has had no independent human verification of the complete proof.

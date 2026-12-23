# Adversarial review of the proposed minimum of 60 for AME(4,6)

Tyler Goodell research project · 22 December 2026 · Internal AI-assisted audit

**Verdict.** I found no invalid inference that defeats the proposed proof and no counterexample. All main computation stages passed. The claim remains a candidate computer-assisted theorem subject to independent review. The key unresolved verification risk is whether every admissible support reaches the enumerations, especially the generation of the 59-term candidates before the last rejection test.

This package preserves the original AME46-Bound-60.zip unchanged. The claim concerns the number of nonzero coefficients over all local orthonormal product bases for a complex AME(4,6). The upper bound is the construction in [Pandya, Table I](https://arxiv.org/abs/2610.16673v2). Testing the six oriented Gram matrices gave zero errors in 7,776 checks, while a one-sign perturbation gave twelve errors. The contribution under review is the lower bound.

## Dependency audit

Write t for the number of modulus-one words after multiplying the amplitudes by six, p = 36 − t and h = s − 36 − p for support s. A global minimum below 60 has p + h ≤ 23. The most economical way to check that no case was omitted is to apply the support-independent t ≤ 19 argument first. This requires the earlier exclusions for t ≥ 23, then 22, then 21, then 20. None may rely on a support cap, because a rotation can increase support. The packing and rotation arguments use this order.

The resulting p is between 17 and 23. Excess one is impossible. Excess zero needs even p. Excess two needs odd p. Excess three is excluded by the full 3 × 3 block and mass argument. Excess four and five each require even p by the connected unitary reductions. These rules leave exactly the following tests.

| p | h still to test | s | How the proof handles it |
|---:|---|---|---|
| 17 | 2, 6 | 55, 59 | Exceptional lines, then projected matchings and exact support |
| 18 | 0, 4, 5 | 54, 58, 59 | Ordinary components and the respective exceptional blocks |
| 19 | 2 | 57 | Exceptional lines |
| 20 | 0 | 56 | Ordinary components |
| 21 | 2 | 59 | Exceptional lines |
| 22 | 0 | 58 | Ordinary components |
| 23 | None | — | Zero excess requires even order |

The older size-specific arguments were also replayed, including those made redundant by the later t bound. The 53 through 59 driver outputs, including the original adversarial check, agree byte for byte with their archived reference logs. At 60 the four stages of the primary driver were run separately and passed. The primary excess-two replay was quick.cpp. The two longer optional variants at 60 had run during the proof construction and were not repeated for this audit. The supplemental stress and referee variants at 57 were also outside this replay.

## Mathematical pressure tests

**Low-rank rounding.** The exceptional projector has rank three and two full three-dimensional marginals. Its complement has an orthonormal product basis, so partial transposition preserves positivity. The cited [low-rank separability result](https://arxiv.org/abs/quant-ph/0002089) fits the normalized projector. The independent Schur-complement argument included with the base proof also yields separability. Equality of the two local purity differences forces each distinct pair of product rays to be orthogonal on both factors. The crucial minor is a principal minor of a unitary with blocks of size at most three and nonzero diagonal. In a three-block it is a nonzero complementary cofactor. If the two labels belong to different blocks, a ray using both has nonzero overlap with each assigned column by its diagonal entry. Thus the mixed case does not permit a hidden orthogonality conflict. The final contradiction is [nonexistence of orthogonal Latin squares of order six](https://www.sciencedirect.com/science/article/pii/009731658490044X).

**Transpositions and rotations.** Projected factors from the retained degree-two slices remain orthogonal to classical words in the unrounded slices. Reversing the rounding for one perpendicular ray pair interchanges exactly those two symbols in every affected row. Because applying the same transposition in two rows preserves compatibility, an actual reversal gives a union of conflict components avoiding partial-row conflicts. Requiring one such witness per complete row is necessary. A rotation on labels unused by the original classical words preserves those words. A free line supported entirely over such labels with a third coordinate fixed is a unit vector and can become a new classical word.

**Shorter proof for the five exceptional t = 20 domains.** Under the verified incidence conditions eight marked labels have weight two each and cannot overlap in a word. They therefore account for all sixteen units of residual mass. The two-label decomposition gives sixteen unit product terms. Add the twenty classical terms, absorbing phases. In each split the scaled matrix is U = XYᵀ, with X and Y square of order 36, each column a unit pair-factor. Since 1 = |det U| = |det X| |det Y| and each factor is at most one by Hadamard's inequality, equality holds in both. Their columns are orthonormal in every split. This justifies simultaneous rounding without any assumption that different slices have separately chosen global bases.

**Disconnected ordinary components.** A replacement on a closed component changes no pair-values used outside it. The distance-one replacement, forced parity seed and sixteen-word replacement are local. The [new counting argument](ordinary/README.md) rules out size 20 without another search. Every ordinary component in a global minimum then needs at least 24 words. Thus a zero-excess residual of at most 44 words must be connected. The consolidated search also treated the all-saturated case by selecting two degree-three slices. At sizes 36, 40 and 44, all classical completion counts were zero. This is a check using adapted existing enumerators.

**Exceptional blocks.** Merging columns in the degree-two argument only proves restrictions on one unitary matrix at a time. No transformed tensor is needed. At excess two I checked all 96 projected incidence tables after sorting multiplicities, before normalizing the three matchings at A. Sixteen pass the necessary core tests, eight in each of the two stated types. The equal type violates the core weights. In the unequal type a low neighbor with one binary coordinate would force two weights each greater than one half on the same unit line. The three outside labels per party thus have the five stated equality patterns. At excess three the incidence check gave 864 surviving tables out of 73,873 and the stated mass contradiction applies to each. Independent orbit counts for the projected high lines reproduced 5,759 graphs at excess four and 1,031,121 at excess five. These totals check symmetry coverage at the level of counts. They do not reimplement the following block-completion searches.

## The last and riskiest case

For each fixed C symbol, the matrix over A,B of squared amplitudes summed over D is doubly stochastic. Every permutation in a positive convex decomposition must contain each entry equal to one and avoid every zero. Consequently the projection search can group permutations by their classical cells. It need never assume integral weights on the free cells. The two singleton masks cannot share a free AB edge because the full word there would be unique. Exchanging C and D is legitimate after choosing the two least deficit profiles for A and B. The search allows empty classical color classes and repeated such classes.

1. The original driver reproduced 3,618 starting graphs, 158,907,673,065 candidate coloring pairs, 618,171 candidate domains and zero survivors. The independent labeled graph count in the archive was also rerun.
2. I wrote a separate Boolean search in boolean.cpp. It branches on single words instead of enumerating subsets of a line. For each live word on a line, every retained pair containing it must have a second common position in the opposite orientation. For a mandatory pair, the common words of its possible completing rectangles are mandatory. For a mandatory word with no specified mate, intersect the witness triples across all possible rectangles. A line must retain at least two words and each orientation must admit forty in total. If propagation stops, branch on excluding or requiring one undecided word. The fourth corner is computed by replacing two base-six digits. No phases are guessed. This test rejected all 618,171 saved candidate domains in 2,271,861 nodes. It accepted 96 presentations of the known witness with relabelings and optional extra positions, and rejected 48 undersized inputs. The latter are only a count sanity check.
3. I also used an alternative classical-cell coloring routine on all 54 graphs that had yielded any domains plus the ten zero-output graphs with the largest pair counts. It adapts the earlier support-58 row-coloring method, works in cell order, propagates singleton choices without the permutation-decomposition test, and quotients identical neighborhoods on one coloring. It tested 54,228,304,849 pairs and left 4,919 domains, all rejected by the Boolean solver. Multiplicities differ under these symmetries. This is a targeted upstream audit of 64 graphs out of 3,618. It shares the profile ordering and several compatibility rules with the main argument.

The Boolean solver consumes the original search's candidate domains. A bug omitting an entire graph, coloring or class before that stage could pass this check. A complete separate implementation of the upstream generator remains the most useful next test. The h = 4 and h = 5 closing searches likewise merit external reimplementation.

## One concrete software weakness

In the support-57 exclusion, the older excess-five finish.cpp checks its three expected counts but could still return success with an extra unlisted closure size between 20 and 36. That would leave a new case needing an argument. The complete printed histogram was identical on rerun and showed only sizes 13, 33 and 37. This is a regression-test weakness with no effect on this run. The later bound on t also excludes that entire p = 16 case. The main replay in this audit compares complete transcripts.

## Reproduction

Extract the audit archive. From its root run Python 3.9 or later and a C++17 compiler supporting unsigned 128-bit integers. The original proof archive is embedded unchanged. No network is needed. The basic checks are short. Full replay uses temporary disk space and is slower.

~~~sh
python3 -B audit.py
python3 -B audit.py --ordinary
python3 -B audit.py --subset
python3 -B audit.py --domains
python3 -B audit.py --chain
~~~

Use --all for every stage. The domains command regenerates the candidate files from the original source before applying the Boolean test. The audit itself used the saved candidate files, then separately reran the original generator and compared its counts. The ordinary and subset tests and the original drivers were executed separately. The combined --all wrapper has not been timed or run end to end. The subset input is fixed in subset.txt. The first 54 lines gave nonempty domains and the last ten are negative checks. Logs are included. Expected counts are comparisons after computation.

This report makes no priority determination. It is an internal adversarial review with AI assistance. External specialist review and a full independent reproduction remain outstanding.

# Minimum support of AME(4,6)

**Tyler Goodell · Independent researcher and project lead**  
**Proposed computer-assisted proof · Version 1 · Unrefereed preprint**

Can an absolutely maximally entangled state of four six-level systems have fewer than 60 nonzero coefficients in a product of local orthonormal bases?

[Palash Pandya’s Table I](https://arxiv.org/abs/2610.16673v2) gives a real example with 60. This preprint proposes that **60 is the minimum**, even allowing complex coefficients and any choice of local orthonormal bases. The contribution under review is the lower bound.

[Read the paper](AME46-Release/AME46-Preprint-v1.pdf) · [Follow the proof](AME46-Release/PROOF-MAP.md) · [Reproduce the calculations](AME46-Release/REPRODUCE.md)

## Who did the work

I chose the problem from suggestions generated with AI, directed the project, set its goals and asked for repeated attempts to find errors. I also relayed critiques from Claude, Gemini and Grok on intermediate drafts.

OpenAI ChatGPT and Codex, including parallel AI agents, developed the mathematical arguments, wrote and ran the search programs, interpreted the results and drafted the manuscript and this page. That includes the central ideas of the proposed proof.

**I have not personally verified the full proof or all computations.** The checks by separate AI agents were internal to this project. The complete proof has not been independently verified by a human or checked by a formal proof assistant. The paper gives a fuller account in §10.2.

## What the checks show

In the final case, a second implementation matched four counts on each of 3,618 graphs. A separately written checker rejected all 618,171 candidate sets it received. The key remaining question is whether every possible state with fewer than 60 terms must enter one of the cases the argument rules out.

[See the verification results and their limits](AME46-Release/verification/README.md)

## Reading notes for version 1

- **Section 9.6, page 23.** For a line with compatible pairs, a position common to all of them is mandatory. If those pairs share no position, this rule forces nothing. The [checker](AME46-Release/verification/tester.cpp) allows an empty intersection.
- **Reference 6.** The earlier work mentioned there remains unverified. An archived working note describes it more definitively than the available evidence supports. The proof does not rely on it. I make no claim of priority.

## How to help

I welcome specific objections, especially to the label assignments and reversals in §§3–4, the component replacements in §6 and the case searches in §§8–9. If you find a gap, please open an issue with the first affected step, an omitted case or an input that reproduces the problem.

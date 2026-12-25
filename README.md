# Minimum support of AME(4,6)

**Tyler Goodell · Independent researcher and project lead**  
**Proposed computer-assisted proof · Version 1.1 · Unrefereed preprint**

Can an absolutely maximally entangled state of four six-level systems have fewer than 60 nonzero coefficients in a product of local orthonormal bases?

[Palash Pandya’s Table I](https://arxiv.org/abs/2610.16673v2) gives a real example with 60. This preprint proposes that **60 is the minimum**, even allowing complex coefficients and any local orthonormal product basis. [Cole Dexter's earlier technical note](https://github.com/cole-dexter/research/blob/8c58bac7793bc73b9bd7c036cfb879af30fec187/notes/ame-six-support.md) gives a lower bound of 44. The [Open Quantum Problems catalogue (E14)](https://openquantumproblems.com/p/E14) lists 44–60 and the proposed equality at 60 pending independent verification.

## Read and reproduce

- [Version 1.1 — revised manuscript, full computational package, and coverage audit](https://github.com/DonKonkey/ame46-minimum-support/releases/tag/v1.1.0)
- [Original immutable release v1.0.0](https://github.com/DonKonkey/ame46-minimum-support/releases/tag/v1.0.0)

For v1.1, download the attached journal package ZIP from the release. It contains the revised PDF and LaTeX source, proof map, reproduction instructions, original computational evidence, and the coverage audit with code, inputs and transcripts. The tracked AME46-Release directory is the original v1 source tree. The revision is distributed through the v1.1 release assets.

## Who did the work

I chose the problem from suggestions generated with AI, directed the project, set its goals and asked for repeated attempts to find errors. I also relayed critiques from Claude, Gemini and Grok on intermediate drafts.

OpenAI ChatGPT and Codex, including parallel AI agents, developed the mathematical arguments, wrote and ran the search programs, interpreted the results and drafted the manuscript and this page. That includes the central ideas of the proposed proof and the subsequent internal audit.

**I have not personally verified the full proof or all computations.** The complete proof has not undergone independent human verification or formal proof-assistant certification. The revised manuscript gives a fuller account in §10.3.

## What has been checked

The [catalogue's AI-assisted technical review](https://github.com/jpbruneton/open_quantum_problems/issues/199) of v1 reproduced the computational results and separately checked the final graph count and Pandya's upper-bound witness. The subsequent internal AI-assisted audit compared starting configurations, tested supplied terminal domains, independently examined exceptional-block forms, and checked selected branching and propagation rules. Sections 10.1 and 10.2 of the revised manuscript and the coverage audit document their exact scope.

## What remains open

A reviewer should trace a hypothetical state with 20 or more isolated entries through the intermediate packing and coloring steps, and verify that every admissible smaller support reaches a tested branch of the remaining searches. Some checks start from supplied seeds or domains, and some are sampled. No missed case emerged in the targeted audit, but complete coverage and the theorem still await independent verification. No priority claim is made.

I welcome specific objections, including an omitted case, an invalid reduction or an input that reproduces a problem. Please open an issue with the first affected step.

## Additional verification supplement (25 December 2026)

- [Proposition 11 — alternative proof and verification supplement](https://github.com/DonKonkey/ame46-minimum-support/releases/tag/v1.1.0-prop11-supplement)

This separate pre-release contains a strengthened mixing restriction, an alternative computer-assisted derivation of the classical-entry cap, the reproducibility package and verified FreeTSA receipt. The computational replay and independent checks of small symmetry and profile reductions passed. Independent verification of the full enumeration, the remaining proof and its later domains is still open.

# Minimum support of absolutely maximally entangled states of four six-level systems

**Tyler Goodell · Research preprint v1 · 22 December 2026 · Unrefereed**

This package presents a proposed computer-assisted proof that 60 is the smallest number of nonzero coefficients of a complex AME(4,6) state in a local orthonormal product basis. A real example with 60 terms was already known. The new claim is the exclusion of a smaller support. It concerns a modern optimization question and makes no claim to have discovered the first quantum solution of Euler’s puzzle.

**Authorship and AI.** Goodell directed the project, selected the question and requested repeated challenges and revisions. OpenAI ChatGPT and Codex, including parallel agents, developed the substantive mathematics, wrote and ran the programs, assessed the results and drafted the paper. Goodell supplied critiques from Claude, Gemini and Grok on intermediate work. No independent human verification of the complete proof or proof-assistant certification is claimed. See the opening disclosure and §10.2 of the paper.

## Where to start

- Read [the preprint](AME46-Preprint-v1.pdf), especially §§4, 5, 8, 9.6 and 10. Its [LaTeX source](AME46-Preprint-v1.tex) includes the bibliography.
- [The proof map](PROOF-MAP.md) gives the case split at supports 53–59 and pinpoints remaining review risks.
- [The reproducibility guide](REPRODUCE.md) maps the paper to the programs. [The reconstruction notes](verification/README.md) explain exactly which procedures share assumptions.
- To try the new support checker on known examples without running a large search, use the command below from the package root. It needs Python 3.9+ and a C++17 compiler. All checks run offline.
 
```sh
python3 -B verification/verify.py controls
```

## Scope of the evidence

Reproducing a search answers a conditional question. Do any candidate supports pass its tests? A separate obligation is to establish that every actual state is represented and that each rejection is mathematically safe. The new checks target the most extensive final case. Signed timestamps, counts and agreement of programs cannot certify the full proof.

The historical supplement preserves intermediate bounds and earlier descriptions of what had or had not yet been rerun. Use the integrated manuscript and the current verification guide for the conclusions of this version. If reporting a possible flaw, the first affected lemma, graph, or discarded branch is particularly useful.

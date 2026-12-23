# The reconstruction of Section 9

**Scope.** These tests address the last case at support 59. There are 19 isolated classical entries and 40 remaining words, with 17 free pair-values in each orientation. A domain is a set of possible residual words. Its presence does not establish that any choice of amplitudes works. A valid state would have to supply a surviving subset of 40 words.

## What ran

| Calculation | Graphs examined | Graphs producing domains | Domains checked | Solver visits | Survivors |
| --- | ---: | ---: | ---: | ---: | ---: |
| Original generator and line-subset search, §9.4 | 3,618 | 54 | 618,171 | 3,607,819 | 0 |
| Original generator and earlier word checker, §9.5 | 3,618 | 54 | 618,171 | 2,271,861 | 0 |
| Rebuilt generator and new word checker, §9.6 | 3,618 | 54 | 618,171 | 1,281,469 | 0 |
| Cell-by-cell enumeration and new word checker, §9.6 | 3,618 | 56 | 4,921 | 7,073 | 0 |

The first two rows refer to historical runs. The new primary replay verified the graph set and six generator counts per graph. The fresh generator and cellwise calculation each passed their own output to the new solver. Solver visits depend on the branching rule. The rows overlap and their counts must not be added.

## Reproduction

Run from the directory containing the PDF. Use Python 3.9+, an executable temporary directory, a C++17 compiler such as Clang or GCC, and enabled assertions. Set CXX to a compiler path if needed. The searches run offline. Allow at least 500 MB of temporary space for the new checks. The largest runs can take several minutes each. Choose 1–6 workers with --jobs.

```sh
python3 -B verification/compare.py
python3 -B verification/forced.py
python3 -B verification/verify.py controls
python3 -B verification/verify.py primary --jobs 4
python3 -B verification/verify.py new --jobs 4
python3 -B verification/verify.py cellwise --jobs 4
python3 -B verification/harden.py
```

The first two commands inspect archived data. The controls compare against brute force on 589,824 small instances and check two positive and one negative full-size synthetic examples. Each of the three longer invocations also runs the controls. To perform all three searches in one temporary directory use `python3 -B verification/verify.py all --jobs 4`. This command covers the graph checks. The separate initialization test and [historical audit](../REPRODUCE.md) have their own commands. Nonzero exits, failed assertions, incomplete streams and mismatches require investigation. A positive example in the controls is deliberately accepted.

## What was implemented independently

- **Primary.** This replay extracts the original graph.cpp and match.cpp from the historical archive and regenerates the graph list and per-graph table. It does not repeat the historical line-subset search.
- **Reconstruction.** The new [generator](regenerate.cpp) takes no graph or coloring files. It uses degree-ordered row construction and sorted columns, nonattacking rooks on the 19 classical cells and a recurrence on free edges to compute perfect-matching unions and intersections. The code was developed within this project from the written argument. The implementing AI knew the earlier discussion and target counts. It did not start from a copy of the old generator.
- **Terminal solver.** A separate OpenAI agent wrote [tester.cpp](tester.cpp) from mathematical descriptions without consulting the other solver sources or their logs. It branches on inclusion or exclusion of a word. [Its specification and controls](tester.md) describe the rules and the input format. Positive examples show that the checker can return survivors.
- **Cellwise.** The historical [color.cpp](../supplement/color.cpp) now covers every graph in the primary list. It assigns each classical cell a color and propagates singleton choices instead of decomposing weights into matchings. It shares graph inputs and some pairing logic with the historical search. It retains a representative first coloring under permutations of identical row and column neighborhoods. These symmetry choices change the multiplicities. All of its domains go to the new terminal solver.

The reconstruction is an internal replication of parts of the proof. The mathematical reductions are shared. Agreement cannot establish the coverage of the initial case split or the validity of earlier lemmas. There has been no external human audit of the full chain.

## Comparing graphs and counts

The fresh and original generators cover the same 3,618 classes and account for 1,845,939,420 labeled graphs. [compare.py](compare.py) matches representatives under independent permutations of rows and columns, preserving the chosen orientation. It checks uniqueness, total coverage and equality of the last four counts for **each** graph, including graphs with no domains. This compares counts rather than the full identity of word lists.

| Stage | Primary | Reconstruction |
| --- | ---: | ---: |
| After profile test | 807,921,476 | 3,310,881,727 |
| After propagation | 740,745,188 | 740,745,188 |
| Pairs | 158,907,673,065 | 158,907,673,065 |
| Pairs without repeated classical CD | 1,110,377,060 | 1,110,377,060 |
| Domains passing line tests | 618,171 | 618,171 |

The fresh generator postpones two edge tests until propagation. The unequal preliminary counts are expected. The cellwise method considers 77,735,902,059 pairs with different symmetry and pruning choices. Its raw counts are not directly comparable.

### The seven extra domains

The earlier 64-graph sample produced 4,919 cellwise domains. The full search adds two more. Among the 4,921, seven occur on graphs that emitted no primary domains. Five belong to graph 1642 inside the sample and two belong to graph 2540 outside the sample. Graph numbers are zero-based positions in the primary table.

[extra.txt](extra.txt) gives the graph number followed by the encoded words of each domain. The cellwise replay checks the seven records against the generated stream. [forced.py](forced.py) independently locates two mandatory words in each. Each is needed on a line with only two candidates. In a different orientation their rows share a single possible column occupied by both. The corresponding inner product has one nonzero term, impossible for every choice of complex phases. [forced.log](forced.log) gives the graph, first word and forcing projection, second word and forcing projection, then the common column projection. The paper works the first example.

## Data and other controls

The three tables are headerless, whitespace-delimited integers. Each row contains 12 fields. The primary and cellwise masks set bit b of row a for a free pair (a,b). The reconstruction reads its columns from the other end of each six-bit mask, using bit 5 − b for label b in its generated words. The graph comparison sorts columns, so this difference is immaterial.

- [primary-comparison.tsv](primary-comparison.tsv) and [cellwise.tsv](cellwise.tsv) contain six row masks followed by six counts in order of preliminary colorings, profile passes, propagated colorings, pairs, distinct CD pairs and domains. The preliminary tests differ by generator.
- [regenerated.tsv](regenerated.tsv) uses its own zero-based graph number, six masks and five counts starting with profile passes. Use the graph signature to join the tables.
- The summaries are [primary.log](primary.log), [new.log](new.log), [cellwise.log](cellwise.log) and [controls.log](controls.log). The reports in [new-reports.txt](new-reports.txt) and [cellwise-reports.txt](cellwise-reports.txt) give batch summaries. The new run has six batches. The cellwise run has 36 batches and invokes the solver only for nonempty streams. The package regenerates the large streams locally.
- [quick.log](quick.log) records small historical audit controls. [harden.py](harden.py) explicitly zero-initializes spare array slots in a temporary copy of the §8 excess-five program and reruns it and the witness controls. The output matched both archived transcripts byte for byte, as recorded in [harden.log](harden.log). This is a portability check. The source archive is unchanged.

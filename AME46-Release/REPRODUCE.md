# Reproducing the AME(4,6) support calculation

Read `AME46-Preprint-v1.pdf` or its standalone source `AME46-Preprint-v1.tex` for the argument. The supplement preserves the original searches and internal audit. Older notes describe intermediate bounds. The numbers on those checks identify historical checkpoints.

The byline and detailed disclosure of human and AI contributions are in the manuscript, especially Section 10.2. This is an unrefereed research preprint. The supplement contains developing research notes, including prior stages with narrower claims. The integrated manuscript states the argument now proposed. References to online priority in older notes are provisional. In particular, the GitHub item in reference 6 could not be retrieved for this manuscript.

## Building the paper

The source contains its bibliography and all tables. From the package root run `tectonic AME46-Preprint-v1.tex` with the standard LaTeX packages available. The supplied PDF was built with Tectonic 0.17.0. A new TeX installation may need to fetch fonts or packages. No TeX installation is required to check the mathematics or run the programs.

## New checks in version 1

From the package root, the first two commands inspect the saved graph tables and the seven additional domains. The third builds and tests the new solver. The fourth reruns all three graph calculations and the fifth performs the separate initialization test for §8. See [verification/README.md](verification/README.md) for resources, scope and individual commands.

```sh
python3 -B verification/compare.py
python3 -B verification/forced.py
python3 -B verification/verify.py controls
python3 -B verification/verify.py all --jobs 4
python3 -B verification/harden.py
```

## Original searches and audit

Use Python 3.9 or later with assertions enabled and a C++17 compiler supporting unsigned 128-bit integers, such as GCC or Clang. The default compiler is `c++`. Set `CXX` to a compiler executable if needed. Leave `PYTHONOPTIMIZE` unset. Allow several hundred MB of temporary space and permission to run compiled programs there. The searches use the Python standard library and run offline.

From the unpacked package root, verify the manifest and run the basic checks.

```sh
shasum -a 256 -c SHA256SUMS
cd supplement
python3 -B audit.py
```

On systems with GNU coreutils, `sha256sum -c SHA256SUMS` also verifies the manifest. The driver checks the digest of `AME46-Bound-60.zip`, extracts it temporarily, and runs the small incidence tests, orbit counts and Boolean solver controls.

For the full historical audit, run this command from `supplement/`.

```sh
python3 -B audit.py --all
```

To isolate a stage, replace `--all` with one of these flags. Each invocation also runs the basic checks.

| Flag | Additional work |
| --- | --- |
| `--chain` | Run the original drivers and compare their standard output byte for byte with the archived `logs/*.out` transcripts. |
| `--ordinary` | Test classical completion at residual sizes 36, 40 and 44 using three adapted searches. See `ordinary/results.txt`. |
| `--domains` | Regenerate all 618,171 domains at order 17, run `boolean.cpp` on them and verify the selection in `subset.txt`. |
| `--subset` | Use `color.cpp` for an alternative enumeration on 64 selected graphs, then test its domains with `boolean.cpp`. |

The `--jobs` option controls only `--domains` and accepts 1 through 8 workers, default 4. The order-17 search in `--chain` uses five workers. Treat any assertion failure, transcript mismatch or nonzero exit as a failed replay.

## Manuscript and source map

Paths here start in `supplement/`. To inspect the original sources, run `python3 -m zipfile -e AME46-Bound-60.zip review`. Inside `review/AME46-Bound-60/`, the top level is checkpoint **60**. Descending one `prior/` directory at a time gives **59**, **58**, **57**, **56**, **54**, **53**, in that order. Checkpoint 56 contains both `check55.py` and `extension/check56.py`. Transcript names below are relative to `logs/`.

| Section | Source or argument | Recorded checks |
| --- | --- | --- |
| 1–2 | Definitions and elementary obstructions are analytic. The witness is checked in Section 10. | See Section 10 |
| 3 | For at least 23 classical words, see 53 `audit/README.md` and the rank argument in 53 `README.md`. Run the star searches via `audit/run.py` and their symmetry check via `check.py`. | `53.out`, `53extra.out` |
| 4 | For 22, 21 and 20 classical words use 56 `check55.py`, 58 `check58.py` and 59 `check59.py`, respectively. All use the earlier packing results. | `55.out`, `58.out`, `59.out` |
| 5 | The block reduction and order restrictions are analytic. See also 57 `five/README.md`. | No enumeration required |
| 6 | `ordinary/check_ordinary.py` modifies temporary copies of 59 `k2/` and `slices/` sources. | `../ordinary/results.txt` |
| 7 | `high.py` checks excesses two and three. Excess-two extensions at orders 17, 19 and 21 use 56 `extension/`, 58 `two/` and 60 `two/`. | `high`, `56.out`, `58.out`, `60two.out` |
| 8 | Use 59 `four/` and 60 `five/` for order 18. The latter uses 58 `five/` for graph generation. `burnside.py` checks both orbit counts. | `59.out`, `60five.out`, `burnside` |
| 9 | In 60 `six/`, see `graph.cpp`, `audit.py`, `match.cpp` and `exact.cpp`. The separate solver and sample checks are in the outer supplement. | `60six.out`, `boolean`, `alternate`, `controls` |
| 10 | In 53 `audit/verify.py`, all 7,776 Gram entries agree. One sign change causes 12 failures. | `53.out`, `60ctl.out` |

After extraction, the following runs the witness and support controls alone.

```sh
python3 -B review/AME46-Bound-60/check60.py --only controls
```

Replace `controls` with `two`, `five` or `six` for the final excess-specific searches. The standard replay uses `quick.cpp` at order 21. Use `--only two --cross` to include its two slower variants.

## Scope and timing

The preparation run on 22 December 2026 used Python 3.12.16 and Apple Clang 21.0.0 on arm64 macOS for `python3 -B audit.py --domains`. Its unedited output is in `domain-replay.log` at the package root. The four worker lines may occur in a different order. Together they give 618,171 domains, 2,271,861 search nodes and zero survivors. The script also checks which graphs produced domains and the selection of ten additional graphs. This replay used the original domain generator, followed by a different terminal solver.

The original audit ran stages separately. In `logs/status`, the order-17 search took 251 seconds, order-18 excess five took 32 seconds and order-21 excess two took 132 seconds. Other stages ran concurrently. The combined `--all` command has not been run end to end as one invocation.

The 64-graph sample in the historical audit was subsequently extended to all 3,618 graphs. In addition, a new generator and a new solver were implemented for §9.6. During preparation, the new and cellwise runs were executed in separate batches. Their actual streams and tables were checked using the packaged comparison routines. The original graph generator and its six counts per graph were also replayed. The combined command is provided for convenience. Neither this comparison nor the earlier audit is an independent human verification of the complete proof.

The historical discrepancy about a regression assertion in `supplement/README.md` concerns a superseded order-16 branch. Section 4 excludes that order separately. The historical drivers and source archive are retained for provenance. For the full case table, limits and priorities for external review, see [PROOF-MAP.md](PROOF-MAP.md).

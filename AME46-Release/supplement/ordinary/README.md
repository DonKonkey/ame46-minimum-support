# Ordinary components below support 60

This cross-check assumes the support-independent bound of 19 classical terms, the ordinary-square rule, and the distance-one replacement and parity seed in §§4–5 of the original base proof. It reuses the support-58 search routines. It checks all zero-excess cases remaining under that bound in a single pass for each implementation.

## An ordinary component needs at least 24 words

Work in a global support minimum. In an ordinary component all occupied pair-values occur twice. Each component is a union of complete 2 × 2 squares in any one flattening, so its size is divisible by four. A used label has local degree equal to half its occurrence count, at least two. If every degree is at least three, each party uses at least three labels and there are at least 18 words. Otherwise a degree-two label forces the 16-word parity seed. A size-16 component is replaceable by the eight nonzero words of the ternary construction in the base proof. Both replacement arguments preserve the occupied pair-values, even if other components share individual labels.

**Size 20 is impossible by counting alone.** A degree-two label and any of its partners cannot both have degree two. In the 16-word seed from that label, each original binary partner occurs twice in the initial slice and four times among the companions for the other two binary coordinates. Its local degree is therefore at least three.

Twenty words give ten distinct pairs in every projection. At most one party can use three or fewer labels, since two such parties could give only nine distinct pairs. In each of at least three parties the positive degrees sum to ten over at least four labels. At least two of these labels have degree two, since otherwise the sum is at least 2 + 3 + 3 + 3 = 11. This requires at least 3 × 2 × 4 = 24 degree-two label occurrences, but each of the twenty words can contain at most one. Thus 24 is a lower bound for any ordinary component in a global minimum. This does not require a search at size 20.

## Why the three orders suffice

Write t for the classical count and p = 36 − t. For zero excess below support 60 with 14 ≤ t ≤ 19, the residual order p is even, hence 18, 20 or 22. The residual support has size 36, 40 or 44 and is connected since two components would need 48 words. At 13 classical terms the order would be odd.

If any label has degree two, use the parity seed of the support-58 k2 searches. Otherwise, in a party with no saturated label all six degrees are at least three with sum at most 22. At least two must be three, since 3 + 5 × 4 = 23.

If instead all four parties have a saturated label, select one such label in each party. Their four six-word classical stars meet pairwise once, so their union has at least 18 terms. This forces t = 18 with no triple meetings and no classical terms outside the union. The intersections of the B, C and D stars taken in pairs use three distinct A labels outside the A star. Any two such intersections already share one selected star, so sharing their A label would repeat a pair. Each of the two remaining A labels therefore occurs in three distinct classical terms, one per B, C and D star. Both have degree three. This brings the saturated case under the same two-slice search.

## Cross-check

The Python driver patches temporary copies of three support-58 sources and leaves the original files untouched. Run the following with Python 3 and a C++17 compiler. The argument is the directory containing the support-58 k2 and slices subdirectories, normally the first prior directory in the minimum-60 archive.

~~~sh
python3 -B check_ordinary.py /path/to/support-60/prior
~~~

The search budget remains 44 words and 22 distinct lines per projection. These are valid upper bounds for all three sizes. At each closure of size 36, 40 or 44, all remaining lines must admit an exact classical cover by connectivity. The k2 searches reserve no classical words. The slice search reserves its six classical words and covers only the other free lines. Its new cover routine branches on the first free AB pair, tries every free CD pair and requires the other four pairs to be free too. The routine first accepts a known twelve-word cover and rejects an inconsistent set missing one projected pair.

| Starting case | Size 36 | Size 40 | Size 44 | Successful covers |
|---|---:|---:|---:|---:|
| Two degree-three slices, both roots combined | 38,640 | 24,576 | 0 | 0 |
| Degree two, each of the two searches | 48 | 4,744 | 480 | 0 |

Counts are search branches and may include equivalent supports. The results log records the source hashes. This is a consolidation using existing enumerators. It does not independently establish the support-independent classical bound or the completeness of the original seed and slice generation.

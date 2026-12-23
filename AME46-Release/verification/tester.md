# Independent check of the forty-word selection in Section 9.4

This C++17 program checks the support conditions on each supplied domain. Its
specification came from the written descriptions in the earlier draft
(sections now integrated as §§1–2 and 9 of the preprint). The implementation was written without inspecting the earlier
programs or their logs. It branches on individual words, so node counts depend
on this implementation. A negative result applies to the input records only.
It does not certify completeness of the domain generator.

## Running the check

From this directory, with GCC or Clang and a C++17 standard library, run

```sh
c++ -std=c++17 -O3 -Wall -Wextra -Wpedantic tester.cpp -o tester
./tester --self-test
./tester < domains.txt
```

Each input line consists of a signed integer graph ID, a count n, and n distinct
decimal integers in [0,1295]. The encoding is 216a + 36b + 6c + d for labels
0 through 5. Repeated IDs are permitted. Each line is processed independently.
Use spaces or tabs between fields. There is no header. A domain must use only
free lines. With p free lines in each orientation, a projection of size less
than p precludes a solution, and size greater than p violates the input contract.

The defaults are p = 17 and target K = 40. For small controls one may instead
use `./tester --test-targets P K`. This keeps the six-symbol encoding.

| Exit | Meaning |
| --- | --- |
| 0 | The complete nonempty stream was rejected, or the requested self-test passed. |
| 1 | A support passed. The program stopped immediately and printed its record number, graph ID, size and word list. |
| 2 | An input, consistency or self-test error occurred. Discard the run. |

The summary gives `read` records processed, `visited` search nodes including one
root per record and both kinds of branch, and `survivors` (0 or 1). Compare
`read` with the generator's record count. If using a pipeline, also check the
producer's exit status. End of input after any complete record could be a
truncated stream. A witness establishes only passage of these necessary
combinatorial conditions. The checker never infers the existence of phases,
weights, a compatible classical packing, or an AME state.

## Search and correctness

For each orientation AB, CD, AC, BD, AD, BC, a line is a 36-bit mask of
complementary labels. Complementary orientations are transposes. Every change
to a word is recorded in all six orientations. The search maintains allowed
words S and required words L. Initially S is the domain and L is empty.
Every pruning step preserves any valid support H with L contained in H and H
contained in S.

1. Reject if fewer than K words are available or more than K are required.
   Every free line needs at least two words. In each orientation the lines
   partition H. Thus the sum of max(2, number required on that line) is a
   lower bound on its size. Reject if it exceeds K. At equality, a line with
   two or more required words cannot take any optional words. More
   requirements during a sweep can only increase the lower bounds.
2. For each row r, consider every pair of available columns c and d after
   omitting the optional words excluded by the equality rule. Intersect the
   two transposed masks and remove r. If the result is empty, the pair
   cannot be selected together. Otherwise the two columns could meet again.
   A singleton intersection *before* removing r would leave exactly one
   nonzero term in the columns' inner product. Thus when one endpoint of
   an incompatible pair is required, block the other. When both endpoints
   of a compatible pair are required and the other common row is unique,
   require both entries on that row. Only words already in S can be required
   this way.
3. Every selected word on r must belong to a compatible pair there. Reject
   if no pair exists. Delete all words absent from the union of compatible
   pairs and require every word in their intersection. Reject a conflict
   between blocked and required words. Some pairs may still use a word
   blocked during this sweep. Retaining extra pairs can only enlarge the
   union and shrink the intersection. Repeat until no set changes.
4. If either S or L reaches size K with consistent bounds, the only candidate
   is that set. Directly check the minimum row degree and every unordered
   pair of rows in all six orientations for exactly one common column. Only
   a set passing every test is returned as a witness.
5. Otherwise choose an undecided word, preferring a line short of two
   required words, then fewest undecided entries. Recurse with it required
   and, if that fails, with it deleted. These two cases cover every H.
   Each branch strictly reduces the undecided count. There are no search
   cutoffs or truncated lists.

Therefore a completed zero-survivor run excludes every support satisfying the
stated conditions in the supplied domains.

## Reproducible controls

The built-in self-test uses the 16 words on two symbols per party, relabeled to
exercise low and high mask bits. A separate oracle constructs ordinary 4 by 4
integer tables directly from the four binary coordinates. It checks all 65,536
supports. For each domain M it combines the sizes of valid supports from M
itself and from every one-word deletion of M. Every proper subset omits some
word, so these sizes are exact. It compares the solver's answer for every
domain and every target from 8 through 16, and checks every returned witness
with the oracle. The even-parity eight-word support is a positive example.
Replacing 0000 by a word differing in one bit gives a negative example.

Expected output is

```text
self-test passed cases=589824 positive=3120 negative=586704 visits=604029
```

The following synthetic controls use the production defaults. They check the
terminal search independently of any packing. The first 16 words have labels
in {0,1,2}, with exactly one zero and an even number of twos. The other 24
use {3,4,5}. Their first three labels are all distinct with any fourth label,
or all equal with the fourth equal to that label or its cyclic successor.
These disjoint parts give 8 and 9 lines per projection, respectively.

```sh
left="43 50 80 85 223 230 253 258 290 300 440 445 470 480 505 510 777 778"
right="826 827 855 856 857 1005 1006 1007 1036 1037 1065 1066 1067 1215 1216 1217 1245 1246 1247 1293 1295"
echo "1 40 $left 825 $right" | ./tester
echo "2 43 $left 825 $right 779 1035 1294" | ./tester
echo "3 40 $left 813 $right" | ./tester
```

Expect exits 1, 1, 0 respectively. The second case adds three optional words
and exercises branching. In the third case replacing 3453 by 3433 keeps 17
lines per projection and minimum degree two. The AB rows 33 and 34 now
intersect only in CD column 33, so the only forty-word subset fails.

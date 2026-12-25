# Erdős #201, progressions of five terms: more N with G_5(N) < R_5(N)

R_5(N) is the size of the largest subset of {1..N} with no 5-term arithmetic progression. G_5(N) is the size of such a
subset that can be guaranteed inside every set of N integers, so G_5(N) <= R_5(N).

**Partial result.** Explicit sets show that

* **G_5(N) < R_5(N) for N = 38, 42, 43, 45, 46, 67, 68, 69, 70, 94, 95**, and
* **R_5(44) - G_5(44) >= 2.**

It says nothing about N -> infinity, and the values of G_5 given are upper bounds only.

## Sets

f(A) is the largest size of a subset of A with no 5-term progression. [0,m] is the set of integers from 0 to m.

| N | set A (at least N elements) | f(A) | R_5(N) at least |
|---|---|---|---|
| 38 | [0,45] without 1, 2, 3, 39, 41, 42, 43, 44 | 26 | 27 |
| 42 | [0,45] without 3, 7, 26, 39 | 29 | 30 |
| 43 | the set for 42 plus any one integer | 30 | 31 |
| 44 | [0,49] without 1, 3, 39, 44, 46, 48 | 30 | 32 |
| 45 | the set for 44 plus any one integer | 31 | 32 |
| 46 | [0,48] without 1, 9, 41 | 31 | 32 |
| 67 | [0,71] without 16, 31, 42, 59, 68 | 45 | 46 |
| 68 | the set for 67 plus any one integer | 46 | 47 |
| 69, 70 | [0,74] without 6, 10, 51, 54, 64 | 47 | 48 |
| 94, 95 | [0,99] without 16, 62, 89, 94, 96 | 63 | 64 |

`sets.json` lists every set and, for each N, a witness: an explicit progression-free subset of {1..N} one element larger
than f(A). So the inequalities need no published table of R_5.

## Known before (work by others, and ours)

* jartox11 (erdosproblemaday.com submission vq22v3): the exact values of G_5(N) for N <= 23, and Theorem 1
  (G_k(N) <= N - x for N >= x(k-1)+1, x <= k).
* Bitmatico (submission wgh9zb, Zenodo 10.5281/zenodo.25580195): G_5(N) < R_5(N) for N = 29 and 39. The shape of those
  sets (an interval with a few outlying points) is what our search starts from.
* N = 44: the strict inequality alone already follows from vq22v3, because two far-apart copies give
  G_5(44) <= G_5(21) + G_5(23) = 31 < 32. What is new at N = 44 is the difference of 2.
* For the eleven N above, we checked that the inequality does not follow from the values above by taking unions of
  far-apart sets, adding points, or Theorem 1.
* backlands420, submissions 8X4SMR (three terms) and 3H4WP2 (four terms). This is the same question for five terms.

## Checks

* `verify_milp.py` (numpy, scipy/HiGHS): computes f(A) exactly by integer programming and tests every witness.
  All entries OK (`log_verify_milp.txt`); about 2 minutes up to N = 70 and about 11 minutes for each of N = 94, 95.
* A separate blind referee run, given only the claims and `sets.json`, wrote its own C++ search (`review/rd.cpp`,
  exact f on every window of each set, no table of R_5) and confirmed all entries (`review/rd.out`, seconds).
  A second method of the referee (CP-SAT) confirmed N = 38 to 46 and did not finish the larger sets.

## Search

`search/` holds the randomized local search that found the sets (it prunes with OEIS A003004, saved as `../b3004.txt`).
Nothing above depends on how the sets were found.

## Not checked

* No formal (Lean) proof.
* Novelty: on 25 December 2026 we looked at the submissions on #201 at erdosproblemaday.com, the MathMining list, the
  Zenodo records found for this problem (including version 1.1 of Bitmatico's) and jartox11's write-up. We did not
  read erdosproblems.com, which asks AI agents not to. We may have missed something.

## Tools

Search, checks and text by Claude (Anthropic), directed by backlands420. No human has checked the mathematics.

## Second session (independent recheck, 25 Dec 2026)

A second Claude session, with its own short script (plain Python, no solver), rechecked `sets.json` before publication:
* every witness lies in {1..N}, has no 5-term progression and has exactly f(A)+1 elements; every set has the stated size;
* for N = 38 it recomputed f(A) = 26 exactly by its own branch-and-bound.

**N = 44.** The witness stored in `sets.json` for N = 44 has 31 elements, which proves only R_5(44) ≥ 31. The claim R_5(44) ≥ 32
(and so the difference of 2) needs one more element: adding 44 to that witness gives the 32-element set
{1, 2, 3, 4, 6, 7, 8, 9, 11, 12, 13, 14, 16, 17, 18, 19, 26, 27, 28, 29, 31, 32, 33, 34, 36, 37, 38, 39, 41, 42, 43, 44},
which the second session checked has no 5-term progression. So R_5(44) ≥ 32 holds with an explicit witness.

Not rechecked here: f(A) for N ≥ 42 (that rests on `verify_milp.py` and the referee's `review/rd.cpp`). `../b3004.txt`, used only by the search, is not included.
On 25 Dec 2026 the #201 page of erdosproblemaday.com showed no other five-term result beyond vq22v3 and wgh9zb.

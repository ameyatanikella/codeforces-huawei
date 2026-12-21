# Opening two loops after an even exchange

An even number of cuts in one cyclic shift of the destinations always disconnects a tour. A second exchange with opposite permutation sign can restore it. This gives a different move from the [odd cycles](reroute.md) tried in v37c. The starting solution and both changes refer to the same order.

## A missed move

Fix the endpoints of a ten-agent path. Give the nine edges of the reference order a gain of 60. Six new edges can earn 64 each. Other gains and all risks are zero. Identical token parameters make every order cost the same.

| Order | Gain | Points |
|---|---:|---:|
| 1 2 3 4 5 6 7 8 9 10 | 540 | 71.9462032402 |
| 1 6 4 5 2 3 7 8 9 10 | 492 | 68.6256092445 |
| 1 8 9 6 4 5 2 3 7 10 | 564 | 73.6065002380 |

The middle row is the best of the other 40,318 legal orders. Shift the destinations after tails (1, 7, 9, 5) cyclically. This produces a path A = (1, 8, 9, 6, 7, 10) and a cycle B = (2, 3, 4, 5). Swap the destinations after 6 and 3 to open B as (4, 5, 2, 3) and insert it before 7. The only improving order requires a four-cycle and a disjoint transposition of destinations. A single cyclic shift cannot make that exact change. A search that accepts a loss can also reach it in stages.

[Input](witness/patch.in) · [Full enumeration and scorer](witness/patch.log) · [Reproduction](../v36/witnesspatch37.py)

## Search

[Turkensteen et al., Iterative patching and the asymmetric traveling salesman problem](https://pure.rug.nl/ws/portalfiles/portal/191391790/Iterative_patching_and_the_Asymmetric_Traveling_Salesman_Problem.pdf#page=7), Section 3, describe how two subtours can be joined by exchanging a pair of edges. Here a zero-link dummy closes the current order. Apply a proposed cyclic shift of two, four or six heads and retain only outcomes with exactly two circuits. Removing the dummy yields A. For each gap i of A, insert the remaining circuit B opened at each possible j. Each pair of cuts leads to a single path. Feasibility and the full score depend on the whole path.

Let O and P denote total output and input price of a sequence. For m agents in B, the variable token bill is the sum of the two internal bills, O(A before i) × P(B) and O(B) × P(A from i). Moving the gap past u adds O(u)P(B) − O(B)P(u). Advancing j past v adds O(B)P(v) − O(v)P(B). One scan gives both arrays. The only adjacency correction from the circuits is the two removed and two added links, including zero-valued dummy edges.

Precedence inside A is independent of the opening. Cross-circuit requirements impose bounds on i. A dependency from u to v inside B forbids opening anywhere in the clockwise arc strictly after u through v. A circular difference array marks these intervals. For A the prefix stays fixed and the suffix moves exactly m places. For B an agent at ordinal t moves to i+t−j, plus m when t precedes j. Prefix and suffix intersections of shifted windows give the interval of uncharged gaps and the interval with at most eight slots of violation per agent. Charge the exact soft penalty on survivors. The proposal uses a single acceptance draw and pays the same bill, risk and budget tests as the rest of the search. Only legal orders enter the final record.

## Test

[patchpanel37.sh](../v36/patchpanel37.sh) runs [full reconstruction](check_patch.inc) against the [scan](patch_arcs.inc) with optimized and instrumented binaries. The primary screen uses 50 fresh inputs and the unchanged v36d control. Compare the fraction of accepted moves changing five or more outgoing links, large shifts, rotations and throughput. A useful implementation should make distant changes without sacrificing the token bill or repair rate.

## Findings

The [optimized run and sanitizer run](checkpatch.log) both matched a direct reconstruction over 20,880 proposals, including 17,022 two-circuit states, 507,878 ways to open them and 76,571 feasible changes. An additional 2,400 large trials passed. All 850 [timed results](../../results/v37/patchroute37_primary.md) were valid. In the main setting [1,080 changes](patchroute37_changes.csv) survived from 43,144 attempts. Only 63 replaced at least five real outgoing destinations. The main setting lost 0.0232 per 25 against v36d. Higher temperature than the main setting scored +0.0926 with a 95% family interval from −0.1519 to +0.3233. Across all eleven active settings the change averaged −0.0607. The setting selected on one draw lost 0.1337 on the other draw, averaging both directions. The witness shows additional reach that is seldom used on these inputs.

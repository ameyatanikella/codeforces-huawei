## 106. A stable binary partition around one new adjacency

Let u → v be a desired connection with v somewhere to the left of u in the current order. Consider the interval starting with v and ending with u. Place every member either before the desired connection (including u) or after it (including v), keeping the old order inside each side. This guarantees u → v. A rotation suffices if the membership array is all right followed by all left. Alternating right, left, right, left permits a new four-piece move. On jobs 1 2 3 4, requesting 4 → 1 can give 2 4 1 3, a permutation that cannot be obtained from a single exchange of consecutive ranges.

### Reach in same-input independent answers

Use the 84 paired historical trajectories from the directional tests. For each missing reverse request at four checkpoints, assign the jobs according to which side of the link they occupy in the independent final order. This is one ideal split for this link. It preserves precedence because both sides preserve the old order within each group and every cross-group precedence agrees with the independent reference. It also preserves all already correct internal adjacencies. Any correct link between groups would have to be u → v, which was missing. The previous exterior links into v and out of u cannot be correct either. This is geometry only. It says nothing about time limits, individual windows, or token cost. Do not use the other answer in the actual optimizer.

| Number of alternating pairs | Opportunities | Mean length | Mean additional correct links |
|---|---:|---:|---:|
| One | 8,052 | 12.89 | 1.325 |
| Two | 4,785 | 25.09 | 1.529 |
| Three | 2,970 | 37.38 | 1.610 |
| Four or more | 5,245 | 76.63 | 1.774 |

Only 38.25% have a canonical one-rotation split. This does not mean only those links can be introduced with a rotation. The second row motivates a solver that splits into two pairs. For that row, conditioning on a previously observed request, estimating the cardinality of the left side by the absolute position of u in a past observation was exact 8.92% of the time and within one in 25.12%. Restrict the comparison to the jobs in this interval. Counting how many were earlier than or equal to u gave 27.04% and 58.59% respectively. Reproducing the entire grouping from old ranks would give 20.04% agreement. See bifurcation.log. These opportunities are correlated even within an input.

### Method and invariant

For a half-open interval [a,e), choose a left cardinality H, giving right cardinality R=e−a−H. Split the old order into B1 A1 B2 A2. The new one is A1 A2 B1 B2. The length p of B1 ranges from 1 through R−1 and the length q of A1 from 1 through H−1. The other two lengths are fixed. The internal cuts are b=a+p, c=b+q, d=a+R+q. This enumerates each such partition once in (R−1)(H−1) trials. A1 shifts by −p, A2 by −R, B1 by H and B2 by H−q. Apply full current window charges to each of the four pieces. The only precedence inversions possible are B1 to A1 or A2 and B2 to A2. The changes in scheduling cost are exactly the determinants for those same three pairs. Five new adjacencies replace five old ones. With maximum gain 100000 and risk 1000 in milliunits the sums fit 19 and 13 bits, including their simultaneous packed representation.

Compare the highest-scoring admissible partition with an independent full reconstruction on tiny inputs. Include windows, precedence, non-negligible pressure, price above one, score noise, full-cardinality enumeration and a near-binding budget. Use the same annealing log increment as the solver and check the final nonlinear value separately. All acceptance tests are complete. A generated request does not carry any precomputed charge into the ordinary optimization.

### Experiment

Use divide01, input seed 3065072707, order seed 844199. Once per 512 proposals from fraction .29, allow up to three draws of a backward link. Restrict the interval to length at most 48. Conditional on finding a link, use one exponential threshold for the entire decision, and an independent Gumbel perturbation to choose among admissible options. Compare the relative-rank estimate, absolute position, random cardinality, a separate request table, position noise, exhaustive enumeration of shorter intervals, other times and frequencies and a greedy choice. Report unchanged and inactive versions, actual proposals, threshold passes, accepted and improved routes and utility changes at matched time.

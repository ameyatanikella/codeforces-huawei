## Exact reversal experiment

I generated 25 additional inputs with outputs and input prices from 1 through 10,000. On each I set every output price equal to the request length, 1,500. The order-independent part of the cost was then 1,500 times the sum of all outputs and input prices. For the paired instance I swapped the two resource columns, transposed both directed matrices, reversed all precedence edges, and reflected every interval [l,r] to [N+1−r,N+1−l]. This preserves the budget and makes every order correspond to an equally scoring reversed order. All 250 full-run outputs retained their exact integer costs, gains, risks and points to the scorer's precision after mapping them to their partners.

This test distinguishes two questions. The reversed representation can lead a heuristic to new solutions. Reaching them requires search time, so I tested whether two shorter runs actually help.

| Solver | Average of full orientation totals | Best of both full runs, double budget | Best of two half runs, equal budget | Effect of splitting |
|---|---:|---:|---:|---:|
| v20 | 955.6121 | 956.2458 | 954.6134 | −0.9988 |
| v25 | 958.3612 | 959.0761 | 957.3554 | −1.0058 |
| v26 | 958.2932 | 958.8638 | 957.7744 | −0.5188 |

Both full searches ran for 1.85 seconds each. The equal-budget strategy kept the better of two 0.925-second runs. The split lost on 15 of the 25 base instances for v26. Its paired bootstrap interval was −1.029 to −0.009 points. I retained one full search. These local totals use different instances from the competition and cannot be compared with 914.

On the same 25 pairs, v26 averaged −0.0681 versus v25, +0.1094 versus v26 without the temporary credit, and −0.4257 versus v26 with the new precedence repair disabled. The approximate 95% intervals were [−0.596, +0.395], [−0.286, +0.483] and [−0.916, +0.038], respectively. I treated the two orientations as one statistical unit. The last difference motivated an additional comparison with independent seeds.

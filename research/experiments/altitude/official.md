## Codeforces check on 18 December 2026

The [standings](https://codeforces.com/contest/2291/standings/page/5) showed ameya. in 265th place with 912.951, and 100th place at 913.984. The [statement](https://codeforces.com/contest/2291/problem/A) assigns the last positive submission to 100 new tests, with four siblings of each preliminary case. As of the check, that rule selects the 912.384 run.

| Verified source | Compiler | Displayed | Sum of pasted scores | Max time | Max memory |
|---|---|---:|---:|---:|---:|
| [v39b](https://codeforces.com/contest/2291/submission/402669914) | G++23 | 912.951 | 912.9523304974 | 4,718 ms | 45 MB |
| [Sundial](https://codeforces.com/contest/2291/submission/402730016) | G++23 | 912.384 | 912.3824656862 | 4,687 ms | 52 MB |

Rounding each test independently to three decimals and summing reproduces the [displayed totals](checkscores.log). The earlier result was referred to as v38b. The rendered source matched the local v39b fingerprint after normalizing one space in the vector include. The newer listing matched Sundial. Both comparisons trim the ends of the source. See [fingerprints](fingerprint.log).

The total of the pasted changes was −0.569865 on 8 wins, 14 losses and 3 ties. Cases 3, 10 and 23 contributed −0.427063. Case 19 gained 0.043186. Even selecting the highest historical score on each test separately across all 89 recorded labels gives only 913.864629. That is a hindsight comparison across the archive, with no implication that future scores are bounded by it. See [test differences](differences.csv).

On 12 locally modeled cases from those three profiles and three random seeds, Sundial scored 0.0115 ± 0.0149 points per case above v39b at 2 seconds. Restricting Sundial to 1 second cost 0.1347 ± 0.0170 per case relative to itself. This is a sensitivity check. These are generated inputs, and the clock experiment cannot establish causality for the two official runs. The [timing log](diagnostic.log) reports descriptive SE over 36 trials with repeated inputs.

# Sharing construction across complete searches

The [historical maximum](hindsight.md) picks after knowing the score of every full run. Here each candidate reads the input, constructs a legal starting order and builds the price and preference arrays once. All of its searches together get the ordinary single-run budget. Each resets search state and fills its own history before the local optimizers run. Only a whole feasible order can replace the record. The two strategies enable or disable v36d’s double rotation. The remaining code is shared.

The replay checked 1,412 individual orders for legality and recomputed their token cost from suffix prices. The maximum score in each group agreed with the solver output for every successful launch. Scores use the same 50 inputs. The primary reference is the exact v36d source with the same simulated clock. Intervals resample the 25 profiles with all draws kept together. Differences are expressed per 25. A failed run contributes zero.

| Setting | vs v36d | 95% interval | vs one rotation run | Mean search vs v36d | Best minus mean | Later wins | Repair work | Failures |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| One rotation run | +0.1649 | -0.1714 to +0.4986 | +0.0000 | +0.1649 | +0.0000 | 0 | 99.33% | 0 |
| One without rotations | -0.0755 | -0.4407 to +0.2301 | -0.2403 | -0.0755 | -0.0000 | 0 | 101.80% | 0 |
| Two equal, mixed | -0.0158 | -0.4222 to +0.3661 | -0.1807 | -0.4805 | +0.4647 | 20 | 96.61% | 0 |
| Two equal, rotations | +0.0472 | -0.2557 to +0.3315 | -0.1177 | -0.3442 | +0.3913 | 23 | 95.87% | 0 |
| Two equal, plain | -0.1199 | -0.5539 to +0.2514 | -0.2848 | -0.4740 | +0.3541 | 24 | 97.14% | 0 |
| 72% rotations then 28% plain | -0.1182 | -0.5986 to +0.2498 | -0.2831 | -0.6509 | +0.5327 | 9 | 97.80% | 0 |
| 72% plain then 28% rotations | -0.0476 | -0.4436 to +0.2944 | -0.2125 | -0.5215 | +0.4739 | 11 | 97.71% | 0 |
| Three equal, mixed | -0.4341 | -1.0863 to +0.0398 | -0.5990 | -0.9920 | +0.5579 | 23 | 92.13% | 0 |
| Four equal, mixed | -0.6379 | -1.6534 to +0.0223 | -0.8028 | -1.5563 | +0.9184 | 36 | 89.06% | 0 |
| Ten equal, mixed | -1.5720 | -3.0059 to -0.5803 | -1.7369 | -3.2400 | +1.6679 | 38 | 78.83% | 0 |

If the two single-search controls each had a full budget and an oracle could pick between them, their observed total would change by +0.3021 per 25 against v36d. This estimate spends two budgets. In a shared budget, later wins count instances in which a later search beat the first complete result. The mean-search column averages all the individual results before picking a winner. The next column measures what selection recovers. The sum gives the actual change. Repair work compares total chain calls against the instrumented v36d with the same time guard, using the geometric mean on active inputs.

[Full run results](racebudget37_primary.md) · [By case](racebudget37_cases.csv) · [Reproduce](../../experiments/v36/racepanel37.sh)

# Endpoint prices in chain repair

The original v38 solver orders the three exposed links by immediate merit. The proposed change gives priority to a low-merit link when both endpoints also have good substitutes. It updates the estimates throughout annealing. Input, objective, final checks, history graph, regional search and proposal limits come from original v38. The eight-lane position check was independently developed during v46. This build omits the v46 prefix reservoir.

## Development

The [first screens](../../results/v46/pricing.log) and [throughput](../../results/v46/pricing_work.log) are under v46, where this work started during the judge run. The implementation is in [dual.py](../v46/dual.py) with [frozen variants](../v46/market_build.py). Panel markets had high load during browser use and reran a loaded batch. The same setting gained +0.480 there, −0.012 on dualrep and +0.073 on the 50-case advance panel. The latter used sibling indices 0 and 1 in bin/v45_study/spanSet. A variant with more weight on the repair location lost 0.081 on that panel. Adding captures as well lost 0.093. Selection was exploratory.

## Reproduce from the root

```bash
D=research/experiments/v47
B=bin/v47_study
R=research/results/v47
mkdir -p "$B" "$R"
bash "$D/compile.sh" v38_original v36d scorer
python3 "$D/freeze.py" priced
bash "$D/compile.sh" release release_readable
python3 research/tools/cf_local.py generate "$B/dev" --seed 47571652 --siblings 4 -j 3
python3 "$D/six.py" confirm "$B/dev" 2.0 all release
python3 "$D/six.py" shadow research/experiments/research_v20/bench_shadow_holdout default all release
python3 "$D/report.py" confirm shadow
python3 "$D/audit_results.py" confirm shadow
bash "$D/oracle.sh"
bash "$D/validate.sh"
bash "$D/gnu23.sh" release
```

Use fresh tags to repeat a timed run. The native panels use six workers, below half the physical cores. They pause when external CPU exceeds 740% of one core or free memory falls below 25%. The original v38 and v36d controls use the same compiler flags. Results from a shared Apple Silicon Mac have material timing variation. The separate GNU test uses a cached Docker image without network access and checks examples only.

## Formula and independent test

A tail x may join one of its first ten current candidates y. The score on the auxiliary graph equals the current linearized quality less risk and an estimated placement penalty. A row message to y is the maximum of the other connection scores minus their incoming messages. The column update uses the reverse incidence lists. Both directions have a fallback 0.4 units below the original dual value. The updates are simultaneous for three rounds. Keeping the best, its endpoint and the runner-up answers every exclusion in constant time. The [independent test](marketcheck.cpp) instead loops over all other jobs separately for each exclusion.

The final row and column estimates blend the original values with the average of the best and runner-up. The new estimates have weight 0.64. For ranking a newly exposed link the solver subtracts 0.56 times the sum of endpoint prices. The same updated prices enter the allowance for approaching a repair and the credit used to choose the next provisional rotation. Neither the placement estimate nor this credit contributes to a committed score.

## Decision on the original price model

The first compact model generated with freeze.py priced remains a research control. Its score changes vs the two-run original v38 mean were −0.0132 on [100 independent cases](../../results/v47/confirm.log) and +0.0492 on the [25 archived cases](../../results/v47/shadow.log). The full-time sum was 913.4344, with +0.8534 from quality, +0.5772 from risk and −1.3814 from token cost. The original controls differed by 0.2072 on these 25 cases. [Direct comparison of 191,750 messages](../../results/v47/oracle.log) passed. No official trial on this uncorrected variant.

The learned panel in learn.py stores the residual of the unpenalized objective change after completing a chain. Its strongest setting reduced the number of repair calls by 16% compared with the instrumented control. The alternative in conflict.py estimates how the token bill would change if adjacent jobs moved individually in opposite directions. Each estimate uses a clipped neighborhood and the current prefix sums.

## Feedback and changing predecessor lists

The adaptive build grad uses the price model and measures changes in the current objective and the normalized token bill. An exponentially weighted least-squares slope determines whether higher token spending has been accompanied by enough improvement in the other objective terms. Regularization uses the current temperature squared. The response has a smooth start and stop. The stored score still uses the unmodified token bill. The control reactive applies feedback without the price model. The feedback study used sibling 2 of the v46 development set. The compact models were compared on previously unused sibling pairs.

```bash
python3 research/tools/cf_local.py generate "$B/independent" --seed 47846477 --siblings 4 -j 3
python3 "$D/next.py" combined crossed
python3 "$D/adapt.py" grad gradient
python3 "$D/adapt.py" reactive react
bash "$D/compile.sh" combined grad grad_readable reactive
python3 "$D/six.py" choice "$B/independent" 2.0 0,1 combined release
python3 "$D/six.py" ind2 "$B/independent" 2.0 2,3 grad reactive release
python3 "$D/report.py" choice ind2
```

The reverse index merges the 12 original predecessors with high-ranking successors pointing into each destination. It keeps two of the original predecessors and fills three slots using a cost estimate for moving either job next to the other. It does this every 65,536 proposals. The instrumented indexF uses this change with the eight-position checks, and indexP also uses the matching model. The file indexcheck.cpp compares the lists to those obtained by removing and reinserting each job, recalculating the entire cost, then sorting the eligible pairs.

```bash
python3 "$D/incoming.py"
python3 -c 'import sys;sys.path.insert(0,"research/experiments/v47");from common import *;write("counter",counts(base()))'
bash "$D/compile.sh" indexF indexP counter
python3 "$D/six.py" long research/experiments/research_v20/bench_shadow_holdout default all grad indexF counter indexP
python3 "$D/report.py" long
python3 "$D/work.py" long
bash "$D/indexcheck.sh"
bash "$D/grad_oracle.sh"
bash "$D/response_check.sh"
bash "$D/verify_grad.sh"
bash "$D/gnu23.sh" grad
```

## Confirm the combined model

The combined model revprice uses the moving predecessor lists and the endpoint prices. The build reverse uses the lists alone. Neither uses the adaptive token controller. The commands below rebuild the frozen sources. The commands run from the repository root after installing the controls and generating the development set above. The full verification includes an independent feedback calculation on the earlier grad build.

```bash
python3 "$D/incoming_build.py" reverse 0
python3 "$D/incoming_build.py" revprice 1
bash "$D/compile.sh" reverse revprice revprice_readable
python3 research/tools/cf_local.py generate "$B/new" --seed 47937013 --siblings 4 -j 2
python3 "$D/six.py" validIndex "$B/new" 2.0 0,1 revprice reverse
python3 "$D/report.py" validIndex
bash "$D/finalchecks.sh"
bash "$D/gnu23.sh" revprice
```

Let x occupy slot i and y occupy slot j. Write O and P for prefix sums of length and input price. Bringing x immediately before y changes the cost by

```
(O[j] − O[i+1]) × price[x] − (P[j] − P[i+1]) × length[x].
```

Bringing y immediately after x instead gives

```
(P[j] − P[i+1]) × length[y] − (O[j] − O[i+1]) × price[y].
```

For backward joins the signed interval includes both endpoints. The job that moves contributes zero to its own charge. The expressions still hold. The solver adds a window cost to each alternative, takes the lesser charge and clips it before ranking. This is a guide to possible repairs. A selected rotation still undergoes the original precedence and window checks with its actual cost.

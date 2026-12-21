# Global solver experiments, 18 December 2026

**The +1.000 target remains open.** The strongest change after accounting for the repeat of ArcMarket was +0.0695 per 25 for [Chronos](../../versions/chronos.cpp), with a paired standard error of 0.0905. This falls short of both the requested improvement and the guide's earlier +0.300 threshold. Keep the existing contest entry. No browser invocation or contest submission was made for these builds.

## Equal-time results

The comparison used the native C++23 screen at 2.0 seconds, nine workers and the same 100 modeled inputs from s1217a, with four cases per profile. Each candidate is compared to the mean of the two original v38 runs in that batch. Scores, changes and standard errors are normalized to 25. Runs are paired by input. Win, loss and tie counts are over all 100 cases.

| Candidate | v38 mean | v36d | Score | Change ± SE | W / L / T |
|---|---:|---:|---:|---:|---:|
| [Mosaic](../experiments/mosaic/mosaic100.log) | 900.1860 | 900.1292 | 900.1680 | −0.0180 ± 0.0750 | 42 / 40 / 18 |
| [ArcMarket, readable](../experiments/mosaic/market100.log) | 900.0266 | 900.0627 | 900.1084 | +0.0818 ± 0.0976 | 49 / 32 / 19 |
| [ChainMarket](../experiments/mosaic/market100.log) | 900.0266 | 900.0627 | 900.0509 | +0.0243 ± 0.0736 | 41 / 39 / 20 |
| [ArcMarket, packed repeat](../experiments/mosaic/chronos100.log) | 900.2021 | 900.2177 | 900.1499 | −0.0522 ± 0.0710 | 38 / 42 / 20 |
| [Chronos, packed](../experiments/mosaic/chronos100.log) | 900.2021 | 900.2177 | 900.2715 | +0.0695 ± 0.0905 | 46 / 35 / 19 |

The [paired summary](../experiments/mosaic/total.log) gives ArcMarket +0.0148 across its two screens. On the packed comparison Chronos saved 0.130 from token cost, lost 0.051 from link quality and lost 0.010 from risk. Its lowest profile was p10 at −0.0452 per instance. Even an offline selector with all 14 outputs per case from the three comparisons, including six v38 outputs, would gain only 0.808 per 25 over the mean of those six v38 results. This calculation cannot rule out gains from generating better schedules.

The local scorer [independently validated](../experiments/mosaic/rescored.log) all 1,400 outputs and reproduced their points. The 2.0-second setting is the configured time target. Peak wall times exceeded that target on some runs, including controls. The maximum across the three candidate panels was 2.492 seconds. Real judge speed is unverified.

## Separate default-time cases

The first [25-case comparison](../experiments/mosaic/shadowAM.log) on the shadow inputs gave 913.4950 and 913.2058 for original v38, 913.3640 for v36d, 913.4732 for ArcMarket and 913.2625 for Mosaic. ArcMarket gained 0.1228 with SE 0.1615. The difference between the two baseline totals was 0.2892.

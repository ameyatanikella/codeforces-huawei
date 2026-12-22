# vclaude: compass without the arch move and net-edge hints

vclaude is `research/sources/solver_v68.cpp` with two add-ons removed (`make.py`):
- `arch`: the move that carries two blocks to a meeting point.
- `buildNetEdges`/`netStrength`: hints from trellis-route edge frequencies, used by Band.

The packed `versions/compact/vclaude.cpp` has 228 lines and 64,742 bytes, or 64,970 bytes with CRLF.

## Method (anti-overfit)
- Three fresh sets from `cfbench.families`. Each set randomly perturbs the profile parameters (window, edges, slack and others, ±15%), with new master seeds. No archived or judge-tuned cases were used.
  - `vc_dev` (`sets.py`): the ablation of 9 add-ons (`abl.py`; `ABL` bitmask), 2 seeds, 2.0 s.
  - `vc_hold` (`sets.py`): one confirmation of the variants declared from dev, with new seeds 3,4,5.
  - `vc_hold2` (`sets2.py`): generated after the choice was fixed. Seeds 31,32,33.
- Scores are paired by case, scaled to 25 tests, with a bootstrap over cases (`show.py`).

## Results (Δ vs compass, total over 25 tests, 90% CI)
| Set | Runs per arm | vclaude | v38 |
|---|---:|---:|---:|
| vc_dev (no2 / no16 separately) | 100 | +0.155 / +0.105 | +0.164 |
| vc_hold | 150 | +0.175 [+0.014, +0.351] | −0.113 |
| vc_hold2 | 150 | +0.002 [−0.221, +0.241] | +0.033 |
| Both holdout sets pooled | 300 | +0.089 [−0.052, +0.234] | — |

In the pooled holdout sets, vclaude vs v38 was +0.129 [−0.027, +0.299]. On vc_dev, vclaude was also positive against compass at 1.4 s (+0.32) and 3.0 s (+0.35), using 1 seed.

Other add-ons on vc_dev (Δ when removed): mirror −0.146, drift −0.133, Band cost price −0.100, final net pass −0.058, window DP +0.051, trellis price retry +0.043, cutoff rule +0.010. All of these CIs include zero, so they were kept. The cutoff rule fires on about half the cases in all three sets, so it is not a narrow special case.

## Verdict
vclaude is simpler and smaller, and it is not worse on unseen data. The gain is weak: +0.09 pooled, which is not significant and is far below the ±2 noise of one official run. The official 913.028 for compass is not reproduced locally: compass was ≈ v38 on all three fresh sets.

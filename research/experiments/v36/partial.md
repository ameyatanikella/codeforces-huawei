## 20. Who earns the points?

Bash ablate.sh runs 75 development examples at 1.90s with the current submission, the v27b control, its instrumented stages version and the earlier standalone vstar and an instrumented equivalent. All 825 attempts valid. When a stage is removed, return unused time to the remaining search. "No DP" here refers to removal of both of the new algorithms. The proposal and repair paths and the movement feedback controller are still present. Per 25 from partial1.csv, instrumented.

| Exploration share | History DP | Beam | Before stages vs v27b | Added history | Added beam | Net after polish | Profile SE |
|---:|:---:|:---:|---:|---:|---:|---:|---:|
| 97.8% | no | no | +.216 | 0 | 0 | +.243 | .115 |
| 96.1% | yes | no | +.256 | .297 | 0 | +.568 | .134 |
| 77.9% | no | yes | −.211 | 0 | .545 | +.334 | .141 |
| 77.9% | yes | yes | −.018 | .429 | .206 | +.617 | .122 |
| 48.5% | yes | yes | −.415 | .543 | .450 | +.578 | .178 |
| 65.9% | yes | yes | −.363 | .503 | .301 | +.441 | .111 |
| 87.5% | yes | yes | .091 | .384 | .122 | +.598 | .151 |

The instrumented v27b measured +.094, vstar +.581. The new DP over archived sets took 17.38 ms on average at the default exploration share. The contributions of two individual stages do not add independently. The beam is worth more when the first search was shorter or its archive was unavailable. On the 63 large cases the instrumented solver increased entries per second to the chain kernel despite spending more time per iteration on active moves. See ablate.log, strata.py, totals.py and stats.py.
The same build passed audit36.sh. Check for equality with the exact best tangent on the reachable ideal graph and on unrestricted small orders using a full-width beam with no missing candidate, for linear objectives and for the nonlinear cases with a returned change. An unchanged nonlinear route can simply mean the tangent maximizer did not improve the true objective. Other tests check 2,697 signed interval displacements, 80,169 proposal deltas and 7,915 calls with random continuation parameters and state checks. See audit36.cpp for the distributions. The final source requires its own run.

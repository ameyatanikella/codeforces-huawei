# Window-aware future link reward

The region optimizer in v36d keeps labels for schedules of up to 126 runs. A label records the set still available, elapsed duration and last run. It ranks a prefix by its linearized gain less the charge for inversions already made and a fixed price for the number of disconnected runs remaining. A prefix may still be very costly to finish. The aim here is to detect such a prefix before pruning competing possibilities.

For each ordered pair of jobs (i,j), let A[i,j] be the original reduced link gain in units of the regional score. Omit pairs that cannot be consecutive due to simple release times, deadlines or a direct precedence. The exterior endpoint m serves as the incoming and outgoing dummy. Update row and column prices u,v by a damped alternation of row and column maxima. The residual value is R[i,j] = A[i,j] − u[i] − v[j]. These prices can be arbitrary finite numbers.

A backward table W[t,i] gives the maximum remaining residual link reward starting at time t after job i. At the final time T it equals R[i,m]. At each earlier time, take the maximum of R[i,j] + W[t+duration[j],j] over jobs j that can begin at t. Repetitions and omissions are allowed except consecutive duplicates. The time index strictly increases. For speed, evaluate only a few best residual links of each row exactly and bound the omitted choices by the best excluded residual plus the maximum valid continuation across all jobs.

For a prefix ending in i at t with remaining set S, every legal suffix has link reward bounded above by

    W[t,i] + u[i] + v[m] + sum(u[j]+v[j] for j in S).

Each remaining job accounts for one incoming and one outgoing price. That sum updates in constant time by subtracting the price of the job just placed. Center by subtracting the bound of the unchanged reference prefix of the same number of jobs. This changes all label scores at a layer by a common amount prior to clipping. Only the link component has this upper bound. Future token interactions can change it in either direction. The clipped weighted estimate affects ranking, while feasibility and final score use the original checks.

The test compares against the v36d regional optimizer on identical saved states, histories, prices and starting random streams from vault1. The archive predates v36d. These are controlled component tests, separate from the fresh full-solver comparisons. Each algorithm gets 325 ms on 150 inputs. Test no ranking effect, both signs, pricing iterations, approximation width, beam width and the gap price. Before timing, compare every finite value with the all-arc relaxation and enumerate legal completions on small arbitrary examples. Reproduce with suffix37.sh first in the sibling v36 directory.

The first compiler invocation in suffix37.log added the entire binary directory to the angle-bracket header search. An earlier executable named locale then shadowed the standard header with the same name. The corrected script uses -iquote so the binary directory applies only to the generated test module.

The first replay after compiling exposed a difference in binary layout. The original history writer included an unused array of 505 integers after the last observed link. The reader now consumes it explicitly before reading prices. An independent walk of the 144 saved histories checked every list length, job index and final byte offset. The remaining six small inputs have no history and are carried through unchanged for every method.

## Findings

The [enumeration](guide37.log) checked 1,981,724 completions and 273,760 states per build. The eleven [active settings](../../results/v37/frozen.md) averaged +0.00844 per 25 over the ordinary v36d regional optimizer. Five price iterations with a 0.65 multiplier had the largest in-sample gain at +0.04332. Selecting on five draws per profile and testing on the remaining draw yielded +0.02175. All versions used the same fixed starts and histories. This gain is far smaller than the remaining official gap.

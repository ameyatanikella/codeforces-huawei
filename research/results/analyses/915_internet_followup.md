# Internet-guided routing follow-up

The best Codeforces score remains **914.157** from [PathLK65](https://codeforces.com/contest/2291/submission/403093043). I used memo1024 as the control because its two judge runs, [914.139](https://codeforces.com/contest/2291/submission/403106681) and [913.959](https://codeforces.com/contest/2291/submission/403108122), varied less than the two PathLK65 runs.

## Experiments

- **Assignment reduced costs.** Inspired by [LKH's candidate selection](https://keldhelsgaun.github.io/LKH/LKH-3/), I reused the existing Hungarian solver's dual prices to rank directed joins by how much they conflict with the one-in, one-out relaxation. The original solver still scores and validates routes against the contest objective. The variant gained +0.270 ± 0.165 points per 25 on the initial screen and moved −0.071 ± 0.117 on the 50 fresh holdout inputs. [Submission 403110019](https://codeforces.com/contest/2291/submission/403110019) scored **913.725** displayed with 25 valid outputs, maximum runtime 4,734 ms and 62,348 KB memory. The packed build is 65,015 bytes including CRLF and all 48,949 expanded solver tokens matched after reversing the name map. The protocol values are in the official ledger.
- **Directed 3-exchange and larger exact moves.** The [precedence-aware SOP-3-exchange paper](https://www.researchgate.net/publication/220669535_An_Ant_Colony_System_Hybridized_with_a_New_Local_Search_for_the_Sequential_Ordering_Problem) motivated scanning every legal third cut per shortlisted join. The broader 4-cut swap sweep and exact DP for reconnecting directed segments also ran on 50 completed routes. Each recovered zero points. The 3-exchange feasibility decisions were compared against the existing explicit checks on all cut triples of the sample instances below 200 agents. A separate exact DP over scattered fixed positions recovered zero on 25 completed routes.
- **Edge assembly.** Applying [edge assembly crossover](https://www.jstage.jst.go.jp/article/jjsai/14/5/14_848/_article/-char/en) to 431 pairs of saved parents produced 134,366 raw children, 1,512 connected paths and 80 feasible candidates. Selecting the best child in hindsight improved 3 of 25 inputs and recovered +0.0053 points total. This measures the reconnect-free version.
- **Window penalty replicas.** Two variants maintained a second route under a lighter temporary window charge, inspired by [constrained parallel tempering](https://journals.aps.org/prapplied/abstract/10.1103/plr8-xys1). They changed the matched total by −0.182 and −0.169 points per 25. Running the existing block beam within the main walk changed the total by −0.247 and −0.332.
- **Time sensitivity.** On 12 held-out profiles, increasing native CPU time from 2.15 to 4.30 seconds improved the result by +0.436 ± 0.215 per 25. An 8.60-second run improved by +0.688 ± 0.193. These profiles and CPU budgets are local observations. They do not estimate the judge score at those budgets. The fixed-clock prefix transplants produced identical routes over 25 cases and showed no speedup. Tracking positions within four slots of a window boundary gave a 0.989× geometric-mean speed ratio. Updating those bitsets in 64-position batches gave 1.015× and produced identical routes on all 25 fixed-clock cases.

Across 356 complete protocols available at the start of the follow-up, picking the best historical output separately on each test would total 914.966. This retrospective comparison has access to every result on the judge cases. It leaves a search gap even under ideal historical selection.

## Reproduction

Run `python3 research/experiments/915_assignment_candidates/summary.py` for the paired table and the profile bootstrap intervals. Each candidate is compared to the mean of two memo1024 runs, with seeds 12345 and 8675309. Paired standard errors use individual cases. The bootstrap resamples profiles after averaging siblings.

- [Readable assignment candidate](../../experiments/915_assignment_candidates/reduced.cpp)
- [Packed judge source](../../../versions/compact/pathlk65_assignment_reduced.cpp)
- [Fresh-holdout manifest](../../../bin/cf_local/cases/assignment915_fresh/manifest.json)
- [Time sensitivity rows](../../experiments/915_anytime/scores.csv)

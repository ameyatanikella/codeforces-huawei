# Search experiments for the 914 target

V17 Densegate's recorded score is **908.5496546918**. The remaining gap to 914 is **5.4503453082 points**, or **0.5999%**. The experiments below did not establish an improvement at full budget. The recommended submission stays V17 Densegate.

## Full-budget comparison

Each solver ran at the default 4.55-second target on the same 48 fresh inputs, with 12 instances from each of two dense and two sparse families. The solver seed was 12345.

| Candidate | Paired score-sum change | Paired 95% interval | Wins / losses / ties |
| --- | ---: | ---: | ---: |
| Interior join with outgoing-link lookahead | −0.0141% | −0.0780% to +0.0437% | 22 / 21 / 5 |
| Existing V20 comparator, `r4_v20_ifac` | +0.0003% | −0.0626% to +0.0654% | 22 / 21 / 5 |

The interior join showed +0.0490% on random dense, +0.0115% on matched dense, +0.0124% on hard and −0.0949% on planted. The V20 comparator gained +0.0813% on hard and lost −0.0989% on planted. These are exploratory subgroups with 12 inputs each. The bootstrap interval resamples the paired inputs within each family. It does not estimate between-run timing variation or transfer to the judge. Some runs overlapped with other local benchmarks. No candidate was submitted.

## What changed

- **Forced joins on dense instances.** Ported the earlier forced-join dynamic program to the current Densegate baseline. On 24 fresh dense inputs with two seeds and a 1.30-second target, it changed the score sum by **−0.0078%** (95% interval **−0.0439% to +0.0312%**).
- **Temporary precedence violations.** In the main annealing pass, count inverted precedence edges and raise their price as the pass cools. Cap the number of inverted edges at 12 and keep the incumbent strictly feasible. The two price schedules lost **0.1661%** and **0.0600%** on the same dense screen. They processed about **42%** and **36%** fewer main-pass proposals than the control, respectively.
- **Interior joins.** Bring both endpoints of a proposed join inward in one move. The two interior blocks each shift by one position. Precedence stays hard. The normal annealer checks its positional windows, including penalties during the soft-window phase. The initial frequencies gained **0.0476%** and **0.0691%** on hard cases but lost **0.1670%** and **0.1187%** on planted cases. The full-budget candidate uses the lower frequency and also evaluates split positions suggested by the target's preferred successors.

All **480** routes in the three comparisons passed the independent scorer. Sanitized checks compared precedence deltas against full recomputation on 20,000 proposals. A separate sanitized check covered the interior move's gain, risk, cost, hard feasibility and soft-window penalty on 20,000 proposals.

## Replay

From `routing/research_v20`, build the two standalone candidates used by the full-budget comparison and regenerate its inputs. The archived CSV includes the external V20 comparator. Replaying that arm requires its original workspace executable, SHA-256 `d49a210a7d20c5dbc0acd6212c1c9a0111fab40be8aa19320bc0ee332f3f2dc1`.

```sh
clang++ -std=c++20 -O3 ../../local_scorer.cpp -o score
python3 build_dense_experiments.py --only dg_ctrl dg_meet_ahead
python3 generate_dense_holdout.py improvement_replay_inputs 11981723 12
python3 ../research_v19/generate_fresh.py --output improvement_replay_inputs --seed-offset 22779137
J=6 python3 ../research_v19/bench.py improvement_replay improvement_replay_inputs full 12 12345 dg_ctrl dg_meet_ahead
```

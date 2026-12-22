# v37 test release

The [submission](../../../versions/compact/v37.cpp) starts from [v36d](../../sources/solver_v46.cpp). See the [readable v37 source](../../sources/solver_v47.cpp), [diff](../../experiments/v37/v37_vs_v36d.diff), [experiment plan](../../experiments/v37/plan.md) and [source record](../../experiments/v37/v37.lock.json).

It occupies 64,369 bytes, or 64,496 including Windows line endings. Its frozen SHA-256 is `567e5bf9409ff5f1dad324e171825e2e30d1ba93cfee034ae0bda885dca5cd0b`.

## Judge comparison against v36d

| Compiler | v36d | v37 | Change | W/L/T | Gap to 915 |
|---|---:|---:|---:|---:|---:|
| G++20 | 912.7236441376 | 912.3455359244 | -0.37811 | 10/14/1 | 2.65446 |
| G++23 | 912.0719447229 | 912.6145262061 | +0.54258 | 13/9/3 | 2.38547 |

Both builds passed all 25 cases. Peak time was 4,687 ms in C++23 and 4,656 ms in C++20, and both peaked at 46 MB. Averaging the two reports within each case gives 912.48003. The change from v36d averaged +0.08224, with a 95% interval from −0.21749 to +0.38019. The average change from v27b was +0.75239, with a 95% interval from +0.15853 to +1.29826. The intervals describe variation across paired cases in these two submissions.

Averaging compilers, v37 gained 0.13455 over v36d on cases 4, 6 and 10 together and lost 0.05231 elsewhere. Cases 10 and 23 account for 0.59687 of the 0.92069 difference in the v37 versus v36d change between compilers. These are descriptive comparisons. No source conditional depends on those cases. See [judge measurements](../v37/judge_summary.csv), [differences by input](../v37/judge_by_case.csv) and [estimated changes](../v37/judge_averages.csv).

## Search

The fixed-separator move from v36d is still available. One in eight scheduled calls can first select a directed link and find the best position between its endpoints to join them. For each separator, the two adjacent block rotations can independently keep a side fixed or move up to five agents. Each endpoint can travel more than twelve positions. A separate improvement to the candidate lists estimates what both endpoints would cost if they shared all predecessors. The ranking uses a 0.4 weight on the extra charge. Only the actual score can improve the saved legal order. The wall-clock guard now targets 4.80 seconds at reduced CPU share.

## Local comparisons

Results below use the supplied scorer. Each row compares the same inputs and normalizes to 25 cases. The interval resamples families. All failures count as zero. These totals differ from the Codeforces target because input distributions and timing differ. The first screen was exploratory. The four fresh batches, stress condition and unscaled comparison were [registered](../../experiments/v36/cfstat/confirmations/confirm37.json) separately.

| Set | Ref | Cases | v37 | Ref score | Difference | 95% interval | W/L/T | Sets ahead |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| Fresh | v36d | 400 | 905.5833 | 905.6087 | -0.0254 | -0.1030 to +0.0499 | 155/156/89 | 7/16 |
| First screen | v36d | 25 | 912.1369 | 912.3642 | -0.2273 | -0.4038 to -0.0744 | 4/16/5 | 0/1 |
| 55% CPU | v36d | 100 | 906.5220 | 906.6424 | -0.1204 | -0.3486 to +0.0768 | 35/42/23 | 1/4 |
| Default time | v36d | 25 | 886.2841 | 913.5411 | -27.2569 | -81.6399 to +0.1477 | 10/8/7 | 0/1 |

The main reference is the exact v36d submission in every row. Secondary references are in the CSV. The first screen and the four independent batches are separate. The stress check repeats the first fresh batch at 55% simulated CPU share.

On 400 fresh inputs v37 changed the score by -0.0254 per 25 versus v36d. Link quality contributed -0.2596, token cost +0.1287, risk +0.1055 and failures +0.0000.

The default-time v37 run on shh_13_N497 received TLE with 5.0068 s elapsed and 4.5808 s CPU. It scored zero against v36d’s 27.08928. The remaining inputs contributed -0.16764 together. The timing data alone cannot establish the cause.

A separate repeat of the same input and source returned OK with 4.7304 s elapsed and 4.6709 s CPU. The comparison table retains the original zero.

The first screen gained 0.3746 points from lower token bills against v36d. Link quality cost 0.3765 and risk cost 0.2255. See [paired components](../v37/comparisons.csv) for all panels.

## Checks

- The [exhaustive search test](../../experiments/v37/match37_proof.log) covered 5,880 pair searches, 366,264 complete orders and 15,152 ranked lists. The optimal meeting in 302 searches improved on every choice within the old distance limit. The same checks passed with address and undefined behavior sanitizers.
- Three local builds returned identical orders and the enumerated optimum on all 120 small inputs. Both Linux GNU builds passed both public examples, with the release controls checked on the same inputs. These checks cover GCC 13.2 in C++20 mode and GCC 14.2 in C++23 mode. See [GNU results](../../experiments/cf_local/submit37.log).
- An unmodified run on a 497-agent input took 4.68 seconds and reached 35.55 MiB maximum resident memory using macOS time -l. The compact line break between a member-access dot and a method call produces a Clang indentation warning. The reference outputs match the readable build. See [audit log](../../experiments/v37/match37_release.log) and [memory check](../../experiments/v37/match37_peak.log).

| Set | Mode | Outputs | Failed | Max wall, s | Max RSS, MiB |
|---|---|---:|---:|---:|---:|
| First screen | sim | 25 | 0 | 2.9774 | 42.16 |
| Fresh | sim | 400 | 0 | 3.3431 | 44.12 |
| 55% CPU | sim | 100 | 0 | 1.2769 | 42.28 |
| Default time | release | 25 | 1 | 5.0068 | 36.44 |

Simulator wall times are local elapsed times. The rate calibration models judge speed within the search. The release mode runs the exact source and leaves both time and seed overrides unset. See [resource log](../v37/resources.csv).

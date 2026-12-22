# v37c, simultaneous link changes

[Frozen C++ for the trial](../../experiments/v37/release/v37c.cpp) · [Readable source](../../sources/solver_v49.cpp) · [Changes from v36d](../../experiments/v37/v37c_vs_v36d.diff) · [Screen instrumentation](../../experiments/v37/v37c_counters.diff)

Start with the [v36d release](../../../versions/compact/v36d.cpp). Pick a weak or random link, then search a small set of possible new connections in either direction. Reassign 3, 5, 7, 9, 11, 13 or 15 heads at once. Follow the resulting runs and require one connected path. Test the complete token bill, risk, gain, precedence and positional charges before changing the current route. The original solver still checks the final legal order. The [proof and ten-agent example](../../experiments/v37/reroute.md) explain the reach of the change.

The frozen source occupies 64,299 bytes, or 64,422 with CRLF. SHA-256 `ff259ea54789c45448887ffa11c3274380a2f2251a0f969ba02a18c08c0759e6`.

## Official comparison

| Run | v37c | v36d | Difference | Gap to 915 | W/L/T | Time | Memory |
|---|---:|---:|---:|---:|---:|---:|---:|
| G++23 | 912.6157212253 | 912.0719447229 | +0.54378 | 2.38428 | 13/9/3 | 4671 ms | 44 MB |
| G++20 | 912.3022416917 | 912.7236441376 | -0.42140 | 2.69776 | 8/14/3 | 4703 ms | 44 MB |
| Mean | 912.4589814585 | 912.3977944302 | +0.06119 | 2.54102 | 11/12/2 | — | — |

Average the compiler changes within a case, then resample the 25 paired cases. The 95% interval for the change from v36d runs from -0.23581 to +0.43128. Cases 10 and 23 accounted for +0.03798 and +0.13936 respectively. The remaining 23 cases contributed -0.11615 together.

The compiler average changed by -0.05165 against v37b. The stronger v37c run was 0.10792 below the highest v36d total. Taking the better observed score separately on each case across both v37c runs gives 912.7683467365. [Hindsight comparison](../v37/hindsight.md).

[Official totals](../v37c/judge_summary.csv) · [Per-case results](../v37c/judge_by_case.csv)

## Local paired scores

The k3 screen uses the instrumented source selected on the same inputs. The published source omits the counters and logging. Later compact rows use the frozen source with either the simulated judge clock or the unmodified local timer. No local score is treated as an official result. All failures count as zero. Scores are normalized to 25. Intervals resample 25 profiles.

| Study | Reference | Inputs | Score | Difference | 95% interval | W/L/T | Gain | Cost | Risk | Failures |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Screen | v36d | 50 | 901.4998 | +0.2897 | +0.0463 to +0.5603 | 26/14/10 | -0.0926 | +0.3228 | +0.0595 | 0 |
| Screen | v27b | 50 | 901.4998 | +1.2187 | +0.8618 to +1.6000 | 37/3/10 | +1.1277 | -0.2239 | +0.3148 | 0 |

[Numerical record](../v37c/trials.csv) · [All tested settings](../v37/reroute37_primary.md)

The initial screen gained 0.28967 per 25 on 50 modeled inputs. The setting was selected from eleven active choices. Its adjusted sign test gave p = 0.260. This is a tentative lead. The primary repair routine received 98.19% of the control’s calls. On the instrumented test, 1,386 accepted rewirings changed three links, and 382 changed five or more. Only one changed fifteen. Removing all three-link proposals made outcomes worse in the matched setting.

## Checks

- The [independent reconstruction test](../../experiments/v37/checkreroute.log) compared 76,320 exchanges, including 68,360 disconnected proposals, and 2,000 larger searches. Both optimized and sanitizer runs passed.
- Compact C++20, compact C++23 and readable C++20 matched exact optima and returned identical output in 120 tiny cases. Both public examples passed. [Log](../../experiments/v37/crown37_proof.log).
- A separate 497-agent test took 4.69 seconds and 38.72 MiB peak RSS. [Peak memory](../../experiments/v37/crown37_peak.log).
- Linux x86-64 GCC 13.2 and 14.2 both passed the two public examples. [GNU log](../../experiments/v37/crown37dual.log).

# How v42 searches

[Readable v42](../../sources/unreleased/solver_v42.cpp) · [Changes from original v38](../../experiments/v42/relative_to_original.diff) · [Reproduction commands](../../experiments/v42/README.md)

Original v38 periodically combines orders seen at different temperatures. Its merge starts from the best fully legal order and excludes any intermediate prefix that would place the next agent outside its allowed window. The main search can work with a small violation and repair it later. In v42 the merge can use those same states.

## Recombining the working route

On routes with at least 50 agents, up to ten extra passes use the current route and the last 780 sampled orders. A prefix is identified by the set of agents already placed. Two partial orders that use the same set and finish with the same agent have the same next-edge options, next position and total output length. The dynamic program retains the better prefix under its current approximation.

For an extension by agent v after u at position k, the variable part of its reward is

```text
gain(u,v) / (Q + Gcurrent) − 0.002 × risk(u,v)
− price × sumOutput(placed) × inputPrice(v) / budget
− 1.5 × pressure × multiplier(v) × distance(v,k).
```

The transition at the start has no incoming edge. The fixed context and per-agent output charges are common to all complete orders. The live pass permits distances up to eight positions. It uses the same charges on the reference path. It can finish early by reconnecting a changed prefix to the current suffix whenever their memberships match.

Every reconstructed live order is checked for duplicate agents, precedence, maximum window displacement and budget. Only a zero-violation order can improve the saved answer. Adopting an order for further exploration requires a strict improvement after recomputing the nonlinear log quality with the current token and window prices. The solver rebuilds position penalties and prefix sums on adoption. The original hard-window merge, final beam search and polish remain in place. A restricted set of prefixes, linearized quality, and the time and storage limits can all leave better orders undiscovered.

## Other changes

* For a backward request the third cut k matters. With initial cuts i > j the two new positions are i+j−k−1 and i+j−k. Both windows now constrain the sample range. Wrapped trials stop after one pass, avoiding repeated cuts.
* Check the shorter block first because it moves farther. Stop once the accumulated nonnegative penalties already defeat the score bound. In the leftward repair write retained jobs into the suffix during the backward scan.
* For elapsed fraction t of the main walk, use t + 0.8t(1−t)² as the cooling fraction. This advances the initial search while preserving its endpoints. Full repairs are available by a cooling fraction of 0.22. The extra merges begin at 0.48, then recur every 0.05 until 0.965. The default CPU target and wall guard are unchanged.

## Development evidence

All 2,050 timed attempts on the [development panels](screens.log) scored valid orders. The development sets overlap across screens. A control run of original v38 given 4.7 s instead of 2.0 s gained 0.3905 per 25 on 50 inputs. At 0.65 s the change was −0.9649. These are comparisons within that generated set.

* [Caching missed repairs](memo.csv) reduced repair calls. The version allowing higher-value retries gained 0.1634 over v38 but lost 0.0963 to v36d.
* [Moving a detached run and rotating the rest](shuttle.csv) gained at most 0.1260 per 25 on 50 cases. The dynamic program matched exhaustive enumeration on [1,200 subproblems](chain_test.log).
* [Additional rotation proposals](sample.csv), [stable-run endpoints](runs.csv) and [cooling variants](cool.csv) failed to give a clear improvement over both controls.
* On the [50-case selection screen](live.csv), v42's chosen configuration gained 0.1791 per 25 over original v38 and 0.2552 over v36d. The paired 95% interval against v38 was −0.0338 to +0.4415. On active inputs it adopted 9.94 of 10 live merges on average. Summing changes across those merges gave 620.46 changed successors per active input, counting repeated changes. The selection screen alone cannot establish how the build generalizes.

## Correctness checks

* [Independent trellis oracle](soft_test.log) covered 1,926 comparisons over 324,178 complete orders, including 758 charged starts, 33 budget rejections and five nonlinear rejections. It also exercised 480 expired calls.
* [Sanitizers](sanitizer.log) covered 175 additional prefix cases, 252 small beam comparisons, 81,536 move deltas, 7,665 repair chains and 2,697 beam orders. [Backward-copy tests](lift.log) covered 30,000 trials. [Geometry tests](geometry.log) covered 20,475 rotations, 35,100 window intersections and 64,944 sequences of wrapped samples.
* [Clock replay](fixed.log) verified expanded token equality and identical compact, readable and earlier-copy results on 27 inputs. The [final source hashes](hashes.log) refer to the exact files in versions and research/sources.
* [Offline Linux GCC 13.2](gnu23.log) passed both examples in C++23 mode for the candidate and controls. The Windows timer passed syntax checking. GCC emitted [two indentation warnings](gcc_warnings.log) for the compressed candidate. Its earlier array-bounds warning disappeared after the direct-write change. The timed benchmarks used native Apple Clang 21. Neither environment reproduces the Windows judge.

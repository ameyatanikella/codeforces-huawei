# v45 local experiments

Use the project root. The [plan](plan.md) records the baseline, scenario weights and test split. The user authorized browser trials at least ten minutes apart and reserves the final submission. No script contacts the judge. The four-worker shared-host harness records external CPU use, minimum free memory and count of processes above 55% CPU. It pauses above 9.4 cores of external CPU or below 25% free memory. Use the ordinary panel.py driver on an idle machine. A timed result is a local comparison only.

## Development

The first experiment replays one annealing history at a time from the v44 diagnostic archive. The solver it instruments is original v38. That replay uses fixed saved order sets in lieu of time limits. All timed comparisons run end to end with the two original v38 observations and v36d in every comparison. Use new tags to start independent timed runs. The harness checks hashes and skips completed cases when resuming a panel.

```sh
D=research/experiments/v45
B=bin/v45_study
R=research/results/v45
mkdir -p "$B" "$R"
shasum -a 256 -c research/results/v44/controls.sha256
python3 research/tools/cf_local.py generate "$B/dev" --seed 45084129 --siblings 4 -j 4
python3 "$D/lattice.py"
python3 "$D/partition.py"
python3 "$D/study.py"
python3 "$D/steer.py"
python3 "$D/jump.py"
python3 "$D/jumptest.py"
python3 "$D/freeze.py" learn
bash "$D/compile.sh" scorer v38_original v36d part laws counter policy steer jump learn
bash "$D/checkReplay.sh"
bash "$D/oracle.sh" policy
bash "$D/draw_test.sh" testing
python3 "$D/witness.py"
bash "$D/methods.sh" support
bash "$D/methods.sh" steer
bash "$D/draw_screen.sh"
python3 "$D/work.py" support steering paths
python3 "$D/report.py" support steering paths
```

The timed driver uses the project scorer, native C++23 with `-O3 -march=native -Wall`, solver seed 12345, deterministic shuffling, and a two-second screening budget. Changes are per 25 cases. Resample whole profile means with replacement 10,000 times. Each raw CSV includes the order hash, process status, score and components. Placement times and before/after CPU occupancy are machine-specific. The work counts come from a separate instrumented comparison with an identically instrumented control.

## Search experiments

* [Union and intersection](lattice.inc) create new layers by sorting agents by their earlier or later time in two observed orders. Both preserve dependencies. A member of a tie is unrelated to the other member. The proposed order still goes through the original validation.
* [Link support](policy.inc) computes the best score through each link in the graph of observed transitions, allowing recombination whenever the previously served set agrees. [Candidate selection](steer.py) introduces new proposals, including some links outside the usual shortlist, and reprices the incoming candidates. Link estimates never change acceptance tests.
* [Complete path sampling](draw.inc) works backwards over observed transitions to find the best remaining value. If the best attainable score is H, the current reference scores R and the shared exponential draw is L, the minimum permitted tangent score is R + keep × (H − R) − L. At each step subtract the difference between the best possible continuation and that through the selected job from the remaining allowance. These differences telescope, so the final path meets the tangent floor up to rounding. Noise only changes selection among eligible jobs. The floor applies to the linear approximation. The actual decision uses the nonlinear score, token budget, original precedence graph and current window charges. Only a legal answer is eligible to become the incumbent.

The graph key is a 64-bit XOR signature of the set. A collision could distort the proposal. It does not certify output validity. Both mechanisms start from the same single annealing trajectory. Neither alters chainStep.

## Frozen builds

The primary candidate is called `release` in the benchmark and `learn` in the last development run. Their compact files match byte for byte. The second method is called `draw` and was frozen as a separate experiment. Neither uses the result of the other. The [builder](freeze.py) reads the hash-checked original, inlines the parameters, removes instrumentation, and invokes the token-checked v44 packer. The compact baseline and readable baseline stay unchanged.

```sh
D=research/experiments/v45
B=bin/v45_study
R=research/results/v45
python3 "$D/ledger.py"
python3 "$D/freeze.py" draw
bash "$D/compile.sh" draw
bash "$D/prepare.sh"
cmp "$B/learn.cpp" "$B/release.cpp"
python3 "$D/shared.py" fresh "$B/freshset" 2.0 all release draw
python3 "$D/shared.py" shadow research/experiments/research_v20/bench_shadow_holdout default all release draw
python3 "$D/shared.py" stress bin/v36_study/slope 2.0 all release draw
bash "$D/validate.sh"
bash "$D/diagnostics.sh"
bash "$D/gnu23.sh" release draw
python3 "$D/panel.py" show fresh shadow stress
python3 "$D/report.py" fresh shadow stress
python3 "$D/audit_results.py" support steering paths fresh shadow stress
```

The prediction study uses v38 orders from the earlier 48-history walk archive in `bin/v44_study`. At each quarter of the recorded history through 75%, take a fixed diagnostic price of 1 and a window charge of 0.1 times the solver's score scale per unit of weighted violation. Compare only tails whose final successor differs from the current one. The target is another output of the same v38 walk, which can itself be suboptimal. This tests prediction of later v38 choices. It does not measure judge scores.

The closure and memory checks run locally. The GNU check needs the cached, offline Linux GCC 14.2 image on x86-64. The native timed tests use Apple Clang 21. The Windows timer syntax test exercises a separate preprocessing branch. None reproduces the judge's Windows timing.

## Additional checks and follow-up

The [partition search](partition.inc) holds the first job in a late subsequence. At each later position, append the job to the early or late subsequence. An early job pays the exact change in its token bill crossing the late jobs. A bit mask enforces predecessor membership, and a bound on the final early count enforces all deadlines of the late jobs. Every early append can finish a rearrangement. Test lengths up to 48 and widths 6 and 32 for up to three passes. The [independent check](partCheck.cpp) uses exhaustive short intervals.

The [bridge search](bridges.inc) joins saved prefix sets separated by up to five jobs in a single step. For every contained pair of sets, enumerate the legal orders of their difference. A partial result is indexed by its set and final job. This is exact for the linear score on that graph. The full nonlinear score and budget can still reject the proposal. The driver uses the current legal route plus 127 samples and is for offline replay. Stage 0 starts before the original reconstruction and stage 2 starts with the finished route. The [oracle](bridgeCheck.cpp) separately enumerates full permutations and rejects paths with excessively long gaps between sampled sets.

The [block length experiment](span.py) starts again with original v38. When a proposed historical adjacency is missing, count how much of the run on its chosen side is still shared with that particular snapshot. Use the count as the rotation length. The matched counters and compact controls follow the development setup above.

```sh
D=research/experiments/v45
B=bin/v45_study
R=research/results/v45
python3 "$D/bridges.py"
bash "$D/compile.sh" bridges
bash "$D/checkBridges.sh"
python3 "$D/bridgeReplay.py"
python3 "$D/span.py"
bash "$D/compile.sh" span
python3 research/tools/cf_local.py generate "$B/spanSet" --seed 459968731 --siblings 4 -j 3
python3 "$D/shared.py" runs "$B/spanSet" 2.0 0 counter span span:RUN_MODE=1,RUN_CAP=8,RUN_RATE=4 span:RUN_CAP=5,RUN_RATE=8
python3 "$D/report.py" runs
python3 "$D/work.py" runs
python3 "$D/audit_results.py" support steering paths fresh shadow stress runs
python3 "$D/official.py" "$R/v45_g23.txt"
python3 "$D/compare.py"
```

The judge record includes the source checksum after removing the final newline, the displayed score and 25 lines of time, memory and unrounded points. Running the verification command above leaves the ledger unchanged. The separate append option is idempotent for a previously recorded run.

Freeze the block method that passed the first screen. Do not combine the comparison on the archived inputs with the v45 archive as independent cases.

```sh
python3 "$D/spanFreeze.py"
bash "$D/compile.sh" span8 span8_readable
python3 "$D/shared.py" spanConfirm "$B/spanSet" 2.0 1,2,3 span8
python3 "$D/shared.py" spanShadow research/experiments/research_v20/bench_shadow_holdout default all span8
python3 "$D/report.py" spanConfirm spanShadow
python3 "$D/panel.py" show spanConfirm spanShadow
python3 "$D/audit_results.py" support steering paths fresh shadow stress runs spanConfirm spanShadow
bash "$D/finalChecks.sh"
```

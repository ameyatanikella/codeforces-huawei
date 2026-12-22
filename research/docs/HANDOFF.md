# Codeforces 2291 A · Multi-Agent Collaboration Routing

## Current handoff · 2026-12-18

**Continue from [readable Eddy](../sources/solver_v84.cpp) in a new file.** Keep Tempo and Eddy as controls. The user superseded the December 17 v38 guidance. The next goal is to exceed **913.300**. Tempo remains the highest recorded preliminary score, 0.230 short of that mark.

| Build | Codeforces | Points | Peak ms | Role |
|---|---|---:|---:|---|
| [Tempo](../../versions/compact/tempo.cpp) | [402752446](https://codeforces.com/contest/2291/submission/402752446) | 913.070 | 4734 | Preliminary leader |
| [Eddy](../../versions/compact/eddy.cpp) | [402761932](https://codeforces.com/contest/2291/submission/402761932) | 913.029 | 4718 | Highest held-out mean |
| [Hawser](../../versions/compact/hawser.cpp) | [402765729](https://codeforces.com/contest/2291/submission/402765729) | 912.727 | 4718 | Moves shared route segments |
| [Spinnaker](../../versions/compact/spinnaker.cpp) | [402766482](https://codeforces.com/contest/2291/submission/402766482) | 913.059 | 4703 | Best new trial, resamples redundant connections |
| [Ketch](../../versions/compact/ketch.cpp) | [402769284](https://codeforces.com/contest/2291/submission/402769284) | 913.016 | 4734 | Latest positive, retries once |
| [surge](../../versions/compact/surge.cpp) | [402770969](https://codeforces.com/contest/2291/submission/402770969) | 913.022 | 4718 | Eddy + window-penalty repair-cut (WINCUT=0.5); neutral; **current last-positive** |

**Final selection remains with the user.** The user authorized experimental submissions. All runs finished with 25 positive scores each. **surge (402770969) is now the last positive run and therefore the finals default** under the [contest rules](https://codeforces.com/contest/2291/problem/A) unless changed. No final selection was made. Check the live account before any further trial.

### Push to 914 · 2026-12-18 (ceiling verified; multilevel tested, neutral)

Independent measurements of why >913.3 is hard (all on p03/p10/p23, the headroom family):
- **Time ceiling:** Eddy at 16× time (ROUTE_TL=32 vs 2) gains only **+0.30 per-25 on those 3 tests** (p03 +0.25, p10 +0.42, p23 +0.53), still slowly rising. 914 (+0.9 over the cluster) is above even this; the architecture's luckiest total (best-of-64 official) is ~913.9.
- **Phase reclaim = noise:** skipping Band, skipping Trellis, and pushing the anneal cutoff to .95–.985 (reclaiming tail time into anneal) all score within noise (+0.003…+0.017, SE ~0.012; identical-code control reads +0.005). Instrumented build: [research/sources/unreleased/solver_probe.cpp](../sources/unreleased/solver_probe.cpp) (env `ROUTE_CUT`,`ROUTE_NOBAND`,`ROUTE_NONET`).
- **Multilevel contraction (hypothesis #2), built and tested — neutral.** Contract strong gain-edges (from the solver's PREF lists, precedence-safe) into chains; solve the coarse chain-permutation with ILS on the true log-objective (double-bridge perturbation); uncoarsen via `repairToward`; feed as a seed (`ROUTE_ML=1`) or force-start the anneal from it (`ROUTE_ML=2`), in `solver_probe.cpp` (`multilevelSeed`). Family screen (12×3): best +0.012 (SE 0.013), helps p10/p23, hurts p03. **100-case (300 runs/arm, SE 0.002): +0.000…+0.0034, i.e. at/below the identical-code noise floor (+0.0034).**
- **Mechanism — start-independence.** Force-starting the anneal from a radically different coarse-optimized basin converges to ≈ Eddy's result. So construction/coarsening-based approaches (multilevel included) structurally cannot change which basin is reached on this family. This makes hypotheses #1/#2 dead and points only to #3 (basin-level dynamics / population recombination), which borders the instructions.md "splice two trajectories" exclusion and needs user clearance. Verdict: **914 not reachable with this architecture**; reliable target ~913.3, and even that needs an efficiency breakthrough nobody here has found.

### shoal · 2026-12-18 (strengthened narrow-window DP — judge probe on tests 7/13)

Eddy's `exactWindowDP` skipped any instance with >20 agents overlapping a position, so **p07 (overlap 26) was skipped entirely**; p13 (overlap 19) ran but beam/time-limited. [research/sources/solver_v94.cpp](../sources/solver_v94.cpp) raises the cap to 28, widens the beam (memory-guarded: `MAX_ST=min(beam,18e6/N)`), and gives more time + price iterations, all env-tunable (`ROUTE_DPCAP/DPIT/DPBEAM/DPT/DPSLK`, baked defaults 28/8/60000/0.35/0.9). Blast radius across the 25 profiles: **only p07, p13, p20 have overlap ≤28** (p20 already optimal); the other 22 are untouched (DP returns immediately). Packed [versions/compact/shoal.cpp](../../versions/compact/shoal.cpp), 65,001 B CRLF, peak 48 MB on p13.

100-case screen vs Eddy: **−0.0012 (SE 0.0019), neutral**. Submitted [402777756](https://codeforces.com/contest/2291/submission/402777756) = **912.998** (25/25 OK, max 4734 ms, peak 84 MB on test 7). **Test 13 = 25.4545, a new high** (beats the guide's 25.440 and surge's 25.4443, +0.010) — the DP found a better narrow-window route, confirming real headroom there. Tests 7/20 identical. The total drew −0.024 vs surge, but that is judge noise on the 22 untouched tests (test 3 −0.079, test 24 +0.057, etc.; per-test SD ~0.05–0.16) — not a regression (the DP only touches 7/13/20). Displayed leaderboard stays 913.07 (CF shows your best submission). **shoal is now the finals default and the best generalizer available: ≥ Eddy on narrow-window siblings, ≡ Eddy on the other 22.** Per-test rows in official_results.csv as `shoal_g23`.

### trench · 2026-12-18 (pushed DP: 64-bit mask, slope sweep, post-anneal pass; fixes a shoal UB bug)

Strengthened `exactWindowDP` in [research/sources/solver_v95.cpp](../sources/solver_v95.cpp):
- **Bug fix (also latent in shoal):** `nextBit[22]` overflowed when a window layer had >22 agents (p07 maxC=25 triggered it). Harmless on clang -O3 (bad DP route rejected by `considerRoute`), but **undefined behavior and a real finals-crash risk on the judge for p07 siblings.** Fixed to `nextBit[64]`; ASan/UBSan clean on p03/p06/p07/p13/p23/p24.
- **64-bit state mask** (`uint32_t`→`uint64_t`, with `ctzll`/`popcountll`): enables **p24 (maxC=34)**, previously impossible with a 32-bit mask. Cap raised to 40 (clamped), still skips the 22 wide tests.
- **Lagrangian slope sweep** (`MUL` ×{1,0.8,1.25}, each price-converged, every route offered) to trace the gain-cost frontier, plus a **post-anneal DP pass** (N≥150, skips the ~zero-value Band/Trellis on p13) anchored at the annealed gain for a well-calibrated slope.

Blast radius: tests 7/13/24 (and 20, already optimal); other 22 byte-identical to Eddy. 100-case vs Eddy: **+0.0014 (SE 0.0022), neutral** (local understates judge headroom). Packed [versions/compact/trench.cpp](../../versions/compact/trench.cpp), 65,430 B CRLF (106 headroom), peak <85 MB. Submitted as the finals default over shoal: strictly safer (UB removed), p24 enabled, stronger DP on p13; neutral downside.

### rattle · 2026-12-19 (crash bug in the DP traceback — fixed; risk lever probed, structural)

Probing the risk term (score factor `exp(-0.002·Σrisk)`, a directed Hamiltonian-path edge-sum) surfaced a **reproducible crash in `exactWindowDP`**, not a tuning lever. [research/sources/solver_v159.cpp](../sources/solver_v159.cpp) is trench + the one-line fix; packed [versions/compact/rattle.cpp](../../versions/compact/rattle.cpp) (64,853 B / 65,430 CRLF, 106 headroom).
- **Bug (latent in eddy/shoal/trench):** the DP traceback stored the parent layer-index as `int16_t`, but beam layers reach `MAX_ST=60000`; indices >32767 wrap **negative** → OOB read in the reconstruction loop (`solver:3185`) → SIGBUS, **0 points on that instance**. Timing-gated (layer size depends on how far the DP runs before its deadline), so trench's one official run on risk_060 scored 29.91, but a NEW finals instance with any DP layer >32768 states (N≤~549) can crash. Fixed: parent field widened to `int`. Output byte-identical wherever no layer exceeds 32768; where it does, the fix replaces a crash / `considerRoute`-rejected garbage route with the DP's real best path (≥ trench). Verified: risk_060 12/12 valid native, ASan+UBSan clean at a forced long-TL (the repro that previously fired), all 25 valid.
- **Risk bound (diagnostic):** min-risk LB (min-out per node, drop endpoint) is ~0 for every test — too loose to prove slack. Per-test risk levels: **plant and risk families already sit near the floor**; **prec carries huge, n-scaling risk (prec_500 Σrisk≈203) that is precedence-forced**, not recoverable.
- **Risk-reversal operator (built, tested NEGATIVE):** `riskPolish` ranks adjacencies by `rv` and tries directed segment reversals around the worst (flipping `a→b`→`b→a` to exploit risk asymmetry), gated by `considerRoute`. A/B same-seed at TL=4.75: **−0.142 over 25** (plant/prec/risk-small exactly +0.000; the move finds nothing, and the sliver it borrows from `polish` costs ~0.1 on rand_500). Archived [research/sources/unreleased/solver_rattle_riskpolish.cpp](../sources/unreleased/solver_rattle_riskpolish.cpp), not shipped. Confirms the bound: **risk is structural, not a lever.**
- **Editorial:** none exists — contest 2291 ran Dec 8–9, its announcement editorial is an unpublished draft, no leader write-ups found.

Submitted [402857105](https://codeforces.com/contest/2291/submission/402857105) = **912.749** (25/25 OK, max 4734 ms, 99 MB peak on test 7; **test 22/risk_060 ran clean at 29.887** — the overflow path executed safely on the judge). The −0.278 vs trench is inside the ±2 official noise band; per-test values track trench to the third decimal (tests 8/20 identical) — **neutral by design, with the crash path removed.** Per-test rows in official_results.csv as `rattle_g23`.

**rattle supersedes trench as the finals default: strictly safer (removes a real crash path), behavior-identical otherwise.** Unminified controls preserved.

### Population recombination · 2026-12-18 (user-cleared the splice exclusion — tested, NEGATIVE)

The user explicitly cleared the instructions.md line-9 exclusion ("splice two trajectories") for one attempt. Built fresh (not from the forbidden v28 sources) in [research/sources/unreleased/solver_loom.cpp](../sources/unreleased/solver_loom.cpp): build K elites by annealing from diverse seeds, then recombination cycles — `consensusRecombine` contracts adjacencies common to *both* parents into genes and reassembles via `coarseSolve` ILS, then a short warm anneal; `offerBest` keeps the incumbent monotone. Env: `ROUTE_POP` (K), `ROUTE_POPFLOOR`/`ROUTE_POPBUILD` (time fractions), `ROUTE_POPHEAT`, `ROUTE_POPCW`.

Family screen (p03/p10/p23, 12×3, baseline Eddy): **all settings negative** — strong-floor pop3 −0.054 (SE 0.014), pop4 −0.091, heat.15 −0.088, weak-floor −0.149. The result monotonically worsens as more budget shifts from the main anneal to recombination; the best setting is the one nearest "just run Eddy." **Verdict: negative, confirming the exclusion.** Splitting the budget weakens each trajectory and consensus offspring reach no better basin (start-independence). This closes the guide's hypothesis #3.

**Overall: all three structural directions — repair-cut, multilevel (#2), population recombination (#3) — tested and none beats Eddy. 914 is not reachable with this architecture.** Final remains surge (913.022), an Eddy-class generalizer.

### surge · 2026-12-18 (handoff's "repair cut" idea — tested, neutral)

Implemented the one untested idea named above: in `chainStep`'s cut-selection loop, bias the broken-link choice `z` by the recoverable endpoint window penalty, `z -= WINCUT*pressure*(w.D[k-1]+w.D[k])` (guarded by `!w.freeAll`; reads live `w.D`, does **not** carry cached penalties into the continuation, so it stays clear of the instructions.md line-9 exclusion). Readable source [research/sources/solver_v93.cpp](../sources/solver_v93.cpp), packed [versions/compact/surge.cpp](../../versions/compact/surge.cpp) (64,978 B CRLF, 558 headroom; token round-trip verified by the packer).

Two independent 100-case screens (cf_local sim, std 23, baseline Eddy): `s1217a` WINCUT 0.5/1.0/2.0 = **+0.006 / −0.055 / −0.091** per 25; fresh seed 20261218 WINCUT 0.5 = **−0.082** (Spinnaker −0.060 on the same set). Mean ≈ −0.04, inside one SE (~0.07). The gentlest weight ties Eddy; stronger weights regress. Judge: **913.022** (4718 ms, 53 MB, 25/25 positive), i.e. tied with Eddy (913.029) as predicted. **Verdict: the repair-cut idea does not beat Eddy** — consistent with the project-wide finding that local tweaks around Eddy are noise. Per-test rows appended to [official_results.csv](../results/official_results.csv) as `surge_g23`.

### Evidence for choosing a baseline

The [experiment report](../experiments/tidepool/report.txt) covers 18,632 legal outputs and 750 unique synthetic inputs across development and independent validation. Hidden judge families are approximated. See [family distributions and budget bounds](../experiments/tidepool/model_families.csv) and [release hashes](../experiments/tidepool/releases.csv).

Spinnaker gained 0.122 against Eddy on the first 100 cases. Across 400 cases at 1.7 CPU seconds the gain shrank to 0.016. The [separate validation](../experiments/tidepool/heldout.csv) used 100 new instances, four fresh solver seeds and 2.0 CPU seconds per run. Deltas below are on the 25-case scale. The last column compares each solver’s minimum across seeds per case.

| Solver | Mean vs Eddy | Worst seed vs Eddy |
|---|---:|---:|
| Ketch | −0.011 | +0.039 |
| Spinnaker | −0.013 | +0.031 |
| Bollard | −0.023 | +0.017 |
| Tempo | −0.056 | −0.112 |

All four mean intervals include zero. Ketch was submitted for its stronger minima. Bollard stayed local. Neither established a mean improvement over Eddy.

### Where to resume

- [Downloads review](../experiments/tidepool/downloads.txt) covers 23 C++ files. Base_913 matches Tempo after macro expansion. Split restarts, alternate rankings, duplicate suppression and Band feedback all trailed Eddy. Assignment polishing improved only one of 400 trials.
- [Timing samples](../experiments/tidepool/time_samples.csv) put repair chains near 48% of search time. Two window optimizations reproduced all 400 routes per variant and saved under 0.4%. The next untested idea is to choose the repair cut using the window penalties recoverable at its endpoints alongside the value of the broken link. Compare against Eddy before combining with archive changes.
- Use randomized interleaved controls on 50 fresh cases with four seeds, then separate validation. Track means and minima. Avoid tuning to preliminary scores. See [paired comparisons](../experiments/tidepool/cohorts.csv) and [earlier Tempo work](../experiments/landfall/report.txt).
- Verify GNU G++23 14.2, 65,536 bytes including CRLF, 5 seconds and 256 MB. Repeat the 50 smoke tests, 56 budget trials with 2% and 5% cuts at ROUTE_TL=4.0, and 144 threshold checks per release. Preserve original sources and append official test rows to [the ledger](../results/official_results.csv).

## Archived handoff · 2026-12-17

**Start from original v38 on GNU G++23. Disregard everything after original v38.** This includes the revised `versions/compact/v38.cpp`, every later version, and their experiments, patches, benchmarks and recommendations. They are retained as historical records only. Do not use them as starting points, sources of changes, controls or evidence for choosing an approach.

[Original v38](https://codeforces.com/contest/2291/submission/402522968) scored **912.874**. The next milestone is **913.3** (+0.426) and the goal is **915** (+2.126). The user wants structural improvements.

| Purpose | File |
|---|---|
| Exact compact baseline and recommended final source | [versions/compact/v38_original.cpp](../../versions/compact/v38_original.cpp) |
| Copy this file to begin new work | [research/sources/solver_v50.cpp](../sources/solver_v50.cpp) |
| Secondary comparison only | [versions/compact/v36d.cpp](../../versions/compact/v36d.cpp) |
| Build, benchmark and scoring instructions | [AGENTS.md](../../AGENTS.md) |
| Method exclusions | [instructions.md](../../instructions.md) |

Preserve both original files. Work in a new, unused file. The exact compact file is 64,270 bytes with CRLF endings. Its on-disk SHA-256 is `6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5`.

**The user will make the final submission.** The latest positive trial on Codeforces differs from original v38. The [contest rules](https://codeforces.com/contest/2291/problem/A) use the last positive submission for system testing. No further submission is pending from this session.

## Archived handoff through v5, 2026-12-10

The paths, timing recommendations and submission choices below describe the older workspace.

Working directory: `/Users/ameya/Downloads/files/routing`. All paths below are relative to it. Earlier
handoffs are archived in `handoff/archive/` (`HANDOFF_2026-12-09_v3.md`, `HANDOFF_2026-12-09_v3_1.md`,
`HANDOFF_2026-12-09_v3_2.md`, `HANDOFF_2026-12-09_v4.md`).

**2026-12-10 review.** All official figures below were recomputed from `official_results.csv` and match.
The review corrected four interpretations (oracle headroom, timing cause, local time calibration, which
local suite predicts the judge) and re-ranked the v5 plan. The previous wording is in
`handoff/archive/HANDOFF_2026-12-09_v4.md`.

## Status

| Version | Official total (25 preliminary tests) | Avg judge ms | Notes |
|---|---:|---:|---|
| v0 `solver.cpp` | 858.9887 | 3525 | baseline |
| v2 `solver_v2.cpp` | 869.3618 | 3491 | large neighbourhoods; +10.4 at equal time |
| v3 `solver_v3.cpp` | 882.8770 | 4288 | 3-opt exchanges combined by DP, arc penalties, timer change |
| v3.1 `solver_v3_1.cpp`, G++20 | 888.1460 | 4099 | speed changes only; +5.27 over v3 (20W/4L/1T) |
| v3.1, G++23 | 859.6256 (tests 1-24) | 4208 | test 25 missing from pasted result; +4.01 over v3 on 1-24 |
| v3.2 `solver_v3_2.cpp` | not submitted; **not promoted** | — | budget-gated 930 leads; locally neutral within noise |
| v3.3 `solver_v3_3.cpp`, G++20 | 888.3270 | 4105 | Enhanced Dynasearch (`swap(a,c)`) + adaptive Lagrangian (`1+mu`) + `polish` swap sweep; +0.1810 vs v3.1_g20 (13W/11L/1T) |
| **v4 `solver_v4.cpp`, G++20** | **889.6687** | **3888** | best preliminary total; +1.3418 vs v3.3 (14W/10L/1T, SE 0.990, t=+1.36), **+1.5228 vs v3.1_g20** (14W/10L/1T, SE 0.873, t=+1.75) |
| **v5 `solver_v5_submit.cpp`, G++20** | **888.8369** | **4096** | **last submission (current final, positive on all 25)**; same move choices as v4 with faster `propose`/`exchangePass`; −0.8318 vs v4 (12W/12L/1T, SE 0.898, t=−0.93), +0.5099 vs v3.3, +0.6909 vs v3.1_g20 |

- **Current final:** `v5` (`solver_v5_submit.cpp`, `888.8369`, G++20, positive on all 25), the last submission as of 2026-12-10. The v4 notes below are kept for history.
- **Previous final:** `v4` (`solver_v4.cpp`, `889.6687`, submitted on G++20 and scored positive on all 25 tests).
  - Sets new all-time best across all submitted versions on **11/25 tests** (`#1, #3, #4, #5, #11, #12, #13, #15, #17, #20(tie), #23`).
  - Notable official breakthroughs vs `v3.1_g20`: `#3` (`+0.5572`, `33.4011`), `#15` (`+0.2953`, `43.2475`, `+0.5999` vs `v3.3`), `#14` (`+0.2517`), `#22` (`+0.2379`), `#5` (`+0.2289`), `#4` (`+0.2048`), `#17` (`+0.1934`), `#1` (`+0.1736`), `#11` (`+0.1291`).
  - Biggest official drops vs `v3.3`: `#24` (`-0.2595`), `#18` (`-0.2154`), `#9` (`-0.1968`), `#14` (`-0.1262`), `#19` (`-0.1079`), `#2` (`-0.1049`), `#21` (`-0.1041`).
  - **Oracle `max(v3.1_g20, v3.3, v4)` = `891.3042`** (`+1.6354` above `v4`). **This is noise, not headroom.** Per-run judge noise is ~`0.135` points per test (estimated from `v3.3` vs `v3.1_g20`, effectively equal quality, t=+0.19). Simulating three versions with the observed means plus that noise gives an expected oracle-minus-`v4` gap of `1.98` (90% range `1.14–2.92`); the observed `1.64` is below the mean. The per-test drops listed above are ~1.3σ of a paired difference (σ_diff ≈ `0.19`), i.e. ordinary.
  - **Implication:** with σ ≈ 0.135, the SE of a 25-test total difference is ~`0.95`. One official submission cannot reliably separate changes smaller than about **±2 points**. `v4` vs `v3.3` (t=+1.36) is suggestive, not established.
  - Note on timing: `v4` averaged `3888 ms` CPU on the judge (vs `4105 ms` for `v3.3`; `#10` at `2671 ms`; 9 tests under 3.8 s vs 4 for `v3.3`). **Cause: judge load, not the code.** `clock()` returns wall time on the judge (`calib/README.md` sleep test), so `elapsed()` = `max(wall, wall × 0.948)` = wall; the `4.55/4.80` guard never fires and every run stops at **4.55 s wall**. Reported CPU below that means the process was not scheduled. The "CPU budget with a wall cap" the code comment describes does not happen on the judge. Per test, time change vs score change (`v4 − v3.3`) correlates only `0.12`.
- **v5 judged (2026-12-10): 888.8369 on G++20, all 25 positive; it is now the last submission and therefore
  the current final.** vs v4: −0.83 (12W/12L/1T, t=−0.93). That is consistent with noise around the
  expected +0.6. v5 makes v4's exact move choices, so v5 vs v4 doubles as the step-1 noise run: per-test
  difference SD 0.180 → **per-run σ ≈ 0.127** (earlier estimate 0.135). Largest drops #1 −0.45, #5 −0.36,
  #23 −0.30; largest gains #15 +0.21, #11 +0.18, #24 +0.17. Time change vs score change correlation 0.21.
  Oracle of v3.1/v3.3/v4/v5 = 891.82; mean of v4 and v5 = 889.25.
  - **Final choice (pending user decision):** the system test reruns the final on 100 new tests, so the
    preliminary total itself does not carry over. v5 is v4 plus more search per second. Local evidence
    favours it (+0.33% hard, tests3 flat); one judge run is −0.83 ± 0.90. Recommendation: keep v5 unless
    a judge probe shows its speedup does not transfer to G++20. To go back to v4, resubmit it with a
    one-line change (Codeforces rejects identical source) and confirm it is positive on all 25.
- **v5 (2026-12-10; details):** `solver_v5.cpp` = v4 with dead switches removed,
  extra `ROUTE_VERBOSE` counters, and two **behaviour-preserving speedups**. The first is a flat
  candidate array plus branch-free selects in `propose()`. The second is an incremental first-successor
  scan in `exchangePass` that replaces the per-pass (N+1)² `limit` table. Every move choice is identical
  to v4's (proved over 102 M proposals and 34 M limit entries); there is only more search per second
  (+13% annealing iterations, +38–54% exchange rounds). Local: tests_hard **+0.285%** (t=+2.77), fresh
  hard instances **+0.369%** (t=+2.70), tests3 +0.001%; combined estimate ≈ **+0.07% official (~+0.6 points)**.
  Submit **`solver_v5_submit.cpp`** (generated; 57,337 B LF / 59,003 B CRLF, SHA-256 `0a1ce015a9a6f21b...`),
  not the dev file. Same `ROUTE_RNG` default as v4.
- **Not yet reported:** `solver_v3_1_rerun.cpp` and `solver_v3_1_seed2.cpp` noise baselines (still unsubmitted).
- **Leader:** 912.23 in the last public standings snapshot (historical).
- **Goal realism:** Reaching 1,000 is very unlikely; evidence points to a ceiling in the low 900s.

Every per-test official result (`v0`, `v2`, `v3`, `v3.1_g23`, `v3.1_g20`, `v3.3`, `v4`, `v5`) is logged in
`official_results.csv`. Append each new submission there.

## Contest rules that matter (from the statement the user pasted)

- N <= 500; 0 <= Q, S <= 100; 0 <= R <= 1, all with at most 3 decimals; O <= 50000;
  prices <= 10000; L0 <= 200000; M <= 5000; B <= 1e15. Limits are 5 s and 256 MB.
- Points = 100 (Q+G)/(Q+100(N-1)) e^(-Cost/B) e^(-0.002E). An invalid output, TLE, RE or MLE scores 0
  on that test.
- **Only the last submission with a positive score goes to system testing.** Every experiment replaces
  the final. The chosen version must be resubmitted last, and confirmed positive, before the deadline.
- The final set is 100 tests: four new siblings of each preliminary test, with the same N and generator
  family and new seeds. Families are controlled so that gain, cost or risk dominates.
- Unlimited submissions. Codeforces rejects identical source, so make a one-line change for a pure
  timing rerun or change the `ROUTE_RNG` default for a seed rerun.
- **Source limit: 65,536 bytes.** Keep `LF bytes + lines <= 65,536` so even browser CRLF copy-paste fits.
  `solver_v4.cpp` is `63,601` bytes LF / `65,388` bytes CRLF (`1,787` lines): only 148 bytes of CRLF headroom.
  **Fixed in v5:** edit the readable `solver_v5.cpp`, then generate the submission with
  `python3 handoff/tools/make_submit.py solver_v5.cpp solver_v5_submit.cpp`. It strips only `//` comments
  and blank lines (literal-aware) and prints the LF/CRLF sizes. `solver_v5_submit.cpp` is 58,778 B CRLF,
  **6,758 B headroom**. After every regeneration, confirm `clang++ -std=c++20 -O2 -S` on both files gives
  assembly that differs only in the file-name symbol.
- The user submits and runs Custom Invocation probes themselves. Never submit on their behalf.

## Judge environment (measured with Custom Invocation probes)

Built-in N=500 instance, 2.0 s budget. `it1` = main-anneal iterations. Local Apple Silicon Mac does
~22.5 M for v3, ~25.5 M for v3.1 (and ~35–36 M equivalent rate for v4).

| Compiler | Pointer size | exp ns | 64-bit div ns | v3 `it1` | fast-math `it1` |
|---|---:|---:|---:|---:|---:|
| G++17 7.3.0 | 4 (32-bit) | 52.6 | 15.8 | 4.17 M | 5.29 M |
| G++20 13.2 | 8 | 64.2 | 12.1 | 4.20 M | 7.60 M |
| G++23 14.2 | 8 | 52.4 | 12.2 | 5.68 M | 6.62 M |

- On the judge, `clock()` measures wall time (msvcrt), so `elapsed()` (`max(cpu, wall * 4.55 / 4.80)`)
  reduces to wall time and the search stops at 4.55 s wall.
- `exp`/`log` and 64-bit division are slow on every judge compiler; multiply and memory are fast on 64-bit.
- **Second correction (2026-12-10, later): the time ratio depends on the version.** 5.4× was measured on
  v3, whose annealing calls the judge's slow `exp`. The same probe with v3.1-style math ("fast" mode) ran
  7.60 M iterations on G++20 vs ~24.6 M locally, i.e. **~3.2×**. Judge-equivalent local budgets are therefore
  **v0/v2 ≈ 0.65 s, v3 ≈ 0.72 s, v3.1/v3.3/v4/v5 ≈ 1.2 s**. Check: replaying v3.1+ at 1.2 s makes the
  tests_hard v3→v3.1 step +0.79% (official +0.60%), where 0.72 s gave −0.06% (`research_v5/hard/prog_fast.csv`).
  Earlier v5 screens ran v4/v5 at 0.72 s, i.e. ~60% of their judge-equivalent search. Relative verdicts
  between equal-time arms stand, but the time-scaling numbers start from too low a baseline, so true
  headroom from the judge's operating point is somewhat smaller than reported.
- (Superseded first correction, kept for history.) The probe ratio is ~**5.4×** (v3, G++20: 22.5 M local vs 4.20 M
  judge), not 3–4×. The judge also delivers only ~3.9 s CPU per 4.55 s wall. Equivalent local budget ≈
  3.9 / 5.4 ≈ **`TL=0.72`**. Local `TL=1.1` gives ~1.5× more search than the judge, so schedule fractions
  tuned at 1.1 may not transfer. No v4 judge probe has been run yet; v4's ratio may differ from v3's.

## What changed in v3.3 and v4

### v3.3 (`solver_v3_3.cpp`, 59,058 bytes, SHA-256 `b0120c9ed00ead0f...`)
1. **Enhanced Dynasearch (`exchangePass`):** Adds $O(1)$-checked pairwise interchange `swap(a, c)` alongside directed 3-opt block rotations in the same 1D DP (Grosso et al. 2004). Note that `exchangeSearch` wraps this in **guided local search**: every 5th round (or when stuck) it subtracts a penalty `lambda` from the `edge` values of high-regret route arcs, and every 40 rounds it resets to `BEST` and rebuilds `edge`. So the DP optimises penalised edges, and applied moves need not improve the true objective.
2. **Adaptive Lagrangian shadow pricing (`price = 1 + mu`):** Removes the per-move budget veto inside `exchangePass`, recovers multi-move budget-feasible subsets when a combined batch exceeds `B`, and passes `1 + mu` into the DP neighborhood phase.
3. **`polish` swap sweep:** Adds an $O(N^2)$ swap sweep using $O(1)$ `firstSucc`/`lastPred` checks.
4. **Transitive ancestor bitset reuse:** Reuses `isAnc` bitset from `propagateWindows` in `cycleCoverPath`.

### v4 (`solver_v4.cpp`, 63,601 bytes LF / 65,388 CRLF, SHA-256 `93f9c863abfc331b...`)
Built on `v3.3` with three validated upgrades (and negative ablation arms stripped):
1. **Phase-1 `anneal` hot-loop speedup (+36–42% iters/sec locally):**
   - `State` tracks exact integer thousandths `Gi`, `Ei` and cached `invQG = 1.0 / (Qsum + G)`.
   - `deltaBlock` and `deltaSwap` do a single `sr()` lookup per changed edge (halving `SR` reads).
   - `dlogqFast` / `deltaF` have zero FP divisions (`dG * s.invQG`).
   - `propose()` uses integer-threshold bit-splitting instead of multiple RNG/float calls.
   - Local `base_s11_94001.in` (`TL=1.1s`): `v4` ran `17.36M` iters in `0.64 TL` vs `14.31M` in `0.72 TL` for `v3.3`.
2. **Reclaimed S2 schedule + ILS Kick + Exact Common-Interval DP Crossover:**
   - Reclaims the idle `90–97%` cold-anneal tail:
     - `0.00–0.64 TL`: fast `anneal` (`heat=0.7`)
     - `0.64–0.82 TL`: Enhanced Dynasearch `exchangeSearch` #1 → save `elite1`
     - `0.82–0.90 TL`: `kickRoute(b2, min(12, max(4, N/30)))` + reheated `anneal` (`heat=0.28`)
     - `commonIntervalCrossover(cur, elite1, b2.p, lagMu)`: exact $O(N)$ prefix-cut 2-state DP + $O(N^2)$ aligned common-interval 1D DP (evaluated in both directions and at two cost prices `1.0` and `1.0 + max(0.5, lagMu)`)
     - `0.90–0.945 TL`: Enhanced Dynasearch `exchangeSearch` #2
     - `0.945–0.985 TL`: 4-operator DP rotation (`frontierSearch`, `mergeChains`, `assignFragments`, `reinsertK`) with alternating `costWeight = 1` / `1 + lagMu`
     - `0.985–1.00 TL`: `polish`
3. **Exact $k$-agent global reinsertion DP (`reinsertK`, $K \in \{4, 5\}$):**
   - Extracts $K$ high-regret/interacting agents and computes the globally optimal simultaneous reinsertion across all $N$ positions via bitmask DP ($O(N \cdot 2^K \cdot K^2)$) under exact transitive precedence (`isAnc`), windows `[lo, hi]`, directed arcs, and exact token context.

### Local synthetic validation of v4 (kept strictly separate from official judge scores)
- **Unseen `HoldoutA_N500`** (`24 fresh N=500 instances × 2 seeds`, `TL=1.1s`, 12 families):
  - `v3.1`: `774.7985` | `v3.3`: `783.9710` | **`v4`: `786.6212`**
  - `v4` vs `v3.3`: **`+2.6503`** (`+0.338%`, `16W/8L/0T`, SE `0.846`, $t=+3.13$; positive on both seeds: `+1.28` / `+4.02`)
  - `v4` vs `v3.1`: **`+11.8228`** (`+1.526%`, **`24W/0L/0T`**, SE `1.442`, $t=+8.20$; positive on all 12/12 families)
- **`tests3_25`** (`25 mixed-size cases`, `TL=1.1s`): `v3.1` `986.2271`, `v3.3` `985.8861`, **`v4` `987.0918`** (`+1.2057` vs `v3.3`, `+0.8648` vs `v3.1`).
- **`tests3_25_full`** (`TL=4.3s`): `v3.1` `988.8994`, `v3.3` `988.5409`, `v4` `988.8069` (noise-level tie; 14/25 exact ties).
- **Verification:** Zero warnings under `-O2 -Wall -Wextra -pedantic` on C++17, C++20, and C++23; ASan + UBSan clean across 80 randomized instances (`108,116` block moves, `12,934` swaps, `160` `reinsertK`, `80` crossovers + `exchangeSearch`/`polish`) plus `ex1`, `ex2`, `N=1 Q=0`, and `stress500` (`real 4.56s / user 4.21s`).

## Dead ends already tested and rejected (do NOT re-add)

1. **`research_930` `subsetSlots` / static soft budget penalty (`v3.2`):** Frozen-slot subset repair lost to `v3.1`'s 85-90% DP phase (`4/16` early, `6/13` late); static soft budget was neutral/noisy.
2. **Candidate-pruned `exchangePass` / greedy `fastSop3`:** Pruning long non-candidate blocks missed cost-driven block swaps (`-1.07` locally).
3. **$O(N^2)$ `remEdge` precomputation in `exchangePass`:** Slowed `exchangePass` rounds from `573 → 327` on early-exit instances (`-2.05` locally). Keep only $O(N+M)$ precomputations (`curArc`, `loSlack`, `firstSucc`, `lastPred`).
4. **AP reduced-cost duals / `candIn` in `makeCandidates`/`propose`:** Trailed raw `wEdge` once paired with Enhanced Dynasearch + Lagrangian pricing.
5. **`m42` (directed 4-opt block-swap + short 2-opt reversal in `propose`):** `-1.65` drag in ablation from stealing 11% of SA proposals.
6. **Strategic Oscillation (`USE_OSC`, soft budget penalty inside `anneal`):** Clean hard-rejection `no_osc` beat `osc` by `+0.72` (`+4.20` vs `+3.48`, `21W/3L` vs `18W/6L`) in precision 5-arm ablation.
7. ~~exchangePass speedup (v5 step 2)~~ **re-opened 2026-12-10:** saturated on easy sets (+0.074% for 1.5× time) but not on tests_hard (+0.509%). See "v5 work".
8. **Cost-regret `reinsertK` selection + smoother `lagMu` (v5 step 3):** screen +0.051%, confirmation −0.010% on fresh cost instances and seeds; inactive on tests_hard (the budget never binds there). Code in `research_v5/solver_v5_step3_arms.cpp`.

## What the official data says (`calib/README.md` has details)

1. **Which tests improve is persistent:** v0→v2 gain predicts v2→v3 gain (Pearson 0.75).
2. **Estimated sizes** (`calib/fit_sizes.py`): `#3, #6, #10, #13, #23` are ~494-500; `#20` is ~30 (scores `29.2808911263` identically across v3/v3.1/v3.3/v4, almost certainly optimal); no test has `N <= 10`.
3. **Note on `#3`:** Previously labeled "flat" through `v3.1_g20` (`32.8438`), `#3` jumped to `33.2258` in `v3.3` and **`33.4011` in `v4`** (`+0.5572` over `v3.1_g20`) — Enhanced Dynasearch + Lagrangian pricing + `reinsertK` unlocked it!
4. **Local generator caveat — HoldoutA overstates gains; tests3 tracks the judge.**

   | Comparison | HoldoutA_N500 (local, TL=1.1) | tests3_25 (local, TL=1.1) | Official |
   |---|---:|---:|---:|
   | `v3.3 − v3.1` | `+9.17` | `−0.34` | `+0.18` |
   | `v4 − v3.3` | `+2.65` | `+1.21` | `+1.34` |
   | `v4 − v3.1` | `+11.82` | `+0.86` | `+1.52` |

   HoldoutA is all N=500 and exaggerated both steps; the mixed-size `tests3_25` suite matched the official
   direction and size far better. **Use tests3 (or a new mixed-size holdout shaped like the `fit_sizes.py`
   estimates) as the primary local screen,** at the corrected `TL≈0.72`. Use HoldoutA only as a large-N check.
   Never extrapolate local `%` gains to official totals; confirm big changes on the judge.

## v5 work (2026-12-10; all local, Mac, not official)

Benchmarks used `research_v5/rb.py` with 5 workers (this Mac has 6 performance cores) at the corrected
judge-equivalent `TL=0.72`. Pools: `tests/`, `tests2/`, `tests3/` (75 instances, 5 families × N 10–500) plus
fresh `gen.py` cost-family instances (seeds 11–25, N 60–500). Totals are clustered by instance. All CSVs
are in `research_v5/`.

- **Step 0, source room: done.**
  - `solver_v5.cpp`: removed `ROUTE_MODE`, `ROUTE_SEED`, `ROUTE_BLOCK` (and `BLOCK_MOVES`), keeping
    defaults. The RNG call order is unchanged. Added `overs=` to the exchange log and `cost/B=` to the
    final log under `ROUTE_VERBOSE`.
  - Checks: zero warnings with `-Wall -Wextra -pedantic` on C++17/20/23. Byte-identical output to v4 on
    `ex1`, `ex2` and all 15 N=10 cases. v5 − v4 on 75 instances × 2 seeds = `−0.12` (SE `0.95`), i.e. noise.
    Submit-file assembly is identical to the dev file's. ASan+UBSan are clean on `ex1`, `ex2` and 4
    mid/large cases.
- **Step 2, exchangePass speedup: gate failed; not implemented.** Giving v4 1.5× time (`TL` 0.72 → 1.1)
  gains only `+0.074%` (+2.23 on 75 instances, SE 0.68, 27W/12L); `+0.108%` at N ≥ 150. From 0.48 → 0.72 it
  is `+0.061%`. A 1.5–2× speedup of the exchange phase (~22% of the run) is worth about 10% more search,
  so roughly `+0.01%`, far below noise. On the official scale, even 1.5× total time ≈ `+0.7` points.
- **Step 3, budget-aware pricing: gate passed for one family; implementation rejected.**
  - Gate: the budget binds only in the `cost` family. 19/30 final routes are within 1% of B, and 1.5% of
    exchange rounds overshoot B. Plant, prec, rand and risk never exceed ~0.84 B and have zero overshoots.
  - Arms (`research_v5/solver_v5_step3_arms.cpp`, `ROUTE_ARM`): (1) cost-regret agent selection in
    `reinsertK` when `cost > 0.9 B` (Smith-order-violating pairs), (2) smoother `lagMu` steps (×1.25+0.1 up,
    ×0.85 down), (3) both.
  - Screen (55 cost instances × 3 seeds): arm 3 `+0.051%` (t=+1.69, 34W/17L); arms 1 and 2 had no effect.
    The non-cost families, where no arm can fire, showed |t| up to 1.76, so that was not conclusive.
  - Confirmation (75 cost instances incl. 20 brand-new, seeds 4–6): arm 3 `−0.010%` (t=−0.41, 34W/37L);
    `−0.063%` on the 20 new ones. **Rejected.**
- **Judge-like hard instances (direction step 2): done; details in `research_v5/hard/README.md`.**
  - Why: on tests3/HoldoutA, v4 is converged (identical routes across seeds on a third to half of the
    instances, +0.074% from 1.5× time). The leader's 912.23 means ~22 points exist on official instances,
    so the local sets could not show where.
  - Sweeps of `calib/gen_param.py` (80 random + 60 focused settings, N=500): **loose structure is hard**
    (wide windows, few or long-range precedence edges, risk not tied to gain, large outputs); dense
    short-range constraints are easy.
  - **`tests_hard/`**: 24 instances (12 settings × N 500/400, fresh seeds; `research_v5/hard/hardset.manifest`).
    v4 gains ~2% from 4× time there and never repeats a route across seeds.
  - Version replay at judge-equivalent TL (v0/v2 0.65, later 0.72):

    | Step | tests_hard | tests3 | Official |
    |---|---:|---:|---:|
    | v0→v2 | +1.21% | +0.42% | +1.21% |
    | v2→v3 | +2.14% | +0.46% | +1.56% |
    | v3.1→v3.3 | **+1.17%** | −0.08% | +0.02% |
    | v3.3→v4 | +0.36% | +0.11% | +0.15% |
    | v0→v4 | +4.90% | +0.96% | +3.57% |

  - tests3 has the judge's pattern (corr 0.97) but compresses steps 3–4×. tests_hard has realistic size
    but over-rewards v3.3-style neighbourhood changes. **Rough screen: official % ≈ 0.20 × hard% + 2.35 × tests3%**
    (4 points for 2 parameters; a guide only).
  - **New evaluation protocol:** screen on tests_hard (2 seeds, TL 0.72; SE ≈ 0.11–0.26%), require no
    tests3 regression, estimate with the combined screen, confirm on fresh instances and seeds, then the judge.
- **Re-screen on tests_hard (2026-12-10; `research_v5/hard/hard_time.csv`, `hard_arms.csv`):**
  - **Time scaling, verdict changed:** on tests_hard, 1.5× time (0.72 → 1.1) = **+0.509%** (SE 0.111%,
    t=+4.58, 21W/3L); 0.48 → 0.72 = +0.269%. Combined screen with tests3's +0.074%: 1.5× total time ≈
    **+0.28% official (~+2.5 points)**. Time is worth something after all, but only on hard-like instances.
  - Implication for the speedup: speeding up `exchangePass` alone (~22% of the run) by 1.5–2× buys ~10%
    more search, ≈ +0.06% official (~+0.5 points); worth doing only if cheap. A **whole-run** speedup,
    mainly the `anneal` hot loop (64% of the run), is the better speed target. Profile on tests_hard first.
    The judge half-time rerun would show whether the official set is this time-hungry.
  - **Step 3 arms, verdict unchanged (dead end):** the budget never binds on tests_hard (final cost/B
    median 0.665, max < 0.9 in 72/72 runs; 0 overshoots in 28,052 exchange rounds), so the arms
    essentially never fire. They only matter on cost-family instances, where they were already rejected.
    Arm 1 still showed −0.277% (t=−2.14) here, a pure-noise comparison.
- **Profile on tests_hard (2026-12-10, Mac; `research_v5/profile/README.md`):** annealing loop ~71% of
  the run, exchange ~21% (the per-pass `limit` table rebuild is 31% of exchange). Inside annealing,
  `propose` itself is 58%: branch-misprediction and dependent-load bound (serial RNG draws, a
  `preferred` vector-of-vectors chase, coin-flip branches). Deltas are only 12%. 84% of proposals are
  evaluated and then Metropolis-rejected. No `exp`/`log`/64-bit division per iteration, so judge slow
  math should not distort this. Ranked candidates: `propose` restructure (~+0.5–1 point), incremental
  `limit` (~+0.2–0.3), cached route arcs (small). Together ≈ +1 point; unconfirmed on the judge.
- **Speedups implemented (2026-12-10; `research_v5/profile/`):**
  - `propose()`: `preferred` copied to a flat `PREF[N*24]` + `PREFN[N]`; side/direction/length chosen
    with branch-free selects. The same RNG draws happen in the same order.
  - `exchangePass`: the per-pass `(N+1)²` `limit` table is replaced by per-row tagged marks (`sc.mark`,
    `sc.tag`) and a forward pointer. "First successor position ≥ b among jobs in [a, b)" is updated as b
    grows. O(N + M) per row instead of rebuilding and writing 1 MB per pass.
  - **Equivalence proof:** `research_v5/profile/v5check.cpp` runs the old `propose` beside the new one on
    every call and checks the incremental limit against the old table wherever it is used. 101 instances
    (ex, tests, tests2, tests3, tests_hard) under ASan+UBSan: 0 mismatches over 102,192,320 proposals and
    33,948,825 limit entries.
  - **Speed** (`speed.csv`, interleaved runs, TL 0.72, 3 seeds): main annealing ×1.133, reheat ×1.10–1.14,
    exchange rounds ×1.377 (tests_hard) / ×1.542 (tests3).
  - **Score:** tests_hard +0.285% (SE 0.103%, t=+2.77, 18W/6L); confirmation on 24 fresh hard instances
    (same 12 settings, new seeds, N 500/450; seeds 4–6) +0.369% (SE 0.137%, t=+2.70, 17W/7L); tests3
    +0.001% (t=+0.04). Combined screen ≈ +0.07% official.
  - Release checks: submission assembly identical to the dev file; no warnings on C++17/20/23; N≤10 and
    `ex` outputs byte-identical to v4; ASan+UBSan clean on the submission build.
- **Headroom and local optimality (2026-12-10; toward the user's 910 goal = +21 points / +2.4%):**
  - v5 time scaling on tests_hard (`research_v5/hard/headroom.csv`): 4× = +1.03% (22W/2L), 16× = +1.76%
    (24W/0L), best of 7 runs = +1.97%. Returns shrink to ~0.4% per doubling. **No feasible speedup reaches
    +2.4%**, and official gains have so far been smaller than tests_hard gains.
  - Exact move probe (`research_v5/moves/probe_moves.cpp`, full rescoring that matches `local_scorer`) on
    v5's 1× routes for all 24 hard instances: ~1.5 M valid moves (swaps, Or-opt 1–3, every reversal,
    reversed Or-opt 2–3): **2 improving moves, best +0.023%** (`probe_1x_tests_hard.txt`). v5's routes are
    local optima for all simple neighbourhoods, reversals included. The remaining gap is between basins:
    it needs large multi-agent moves or population search, not new single moves.
- **Ruin-and-recreate prototype (2026-12-10; `research_v5/rr/README.md`): tie, not promoted.** SISR-style
  string removal + greedy exact reinsertion + annealing, with window-exact partial routes. Large ruins
  mostly fail under the position windows (72% failed at 3–25 agents); the best setting removes only
  2–6 agents. Fair test on 24 hard instances × 2 seeds: v5 1× + 0.72 s ruin-and-recreate +0.281% vs v5
  at 2× +0.322% (difference −0.041%, t=−0.31). It matches v5's own search but does not beat it.
- **#10/#23-like instances found (2026-12-10; `research_v5/hard/README.md`, `tests_fp/`).** A fingerprint
  search (120 random + 3×40 evolved settings) reproduced the big official v2→v3 step for the first time:
  best match v0→v2 +6.2%, v2→v3 +5.9%, v3→v5 +1.5% (official #10/#23 ≈ +5.6, +7, +1.9). The shared
  structure is a **planted high-gain path** with clustered gains, no precedence edges, full-width windows
  and large L0. Later steps agree within judge noise except v3.3 (+0.95% local vs −0.4% official).
  v5's headroom there is 16× → +2.84%, versus about +1.8% on tests_hard. This is the best dev set for
  #10/#23-type gains, but those are 2–5 of 25 tests.
- **Lesson for the noise floor:** a pure-noise arm comparison on 60 instances × 3 seeds reaches |t| ≈ 1.8
  locally. Require a confirmation on fresh instances and seeds before believing any local t below ~2.5. On tests_hard, a comparison whose arms could not fire reached t=−2.14.

## Proposed next steps (re-ranked 2026-12-10; steps 0, 2 and 3 done above)

**Direction after 2026-12-10:** the hard-instance test bed now exists (see "v5 work"). Next solver work
should target what tests_hard exposes: v4 is unconverged there (+2% from 4× time, seeds disagree), so
search efficiency and diversification are measurable again. Judge measurements (v4 seed-2 rerun and a
half-time `TL=2.3` rerun) remain the way to check how much of the official set looks like tests_hard.
Earlier "gated out" or "rejected" verdicts were measured on tests/tests2/tests3 only. Re-screening the
step 2 speedup and the step 3 arms on tests_hard is cheap and may change them.

0. **[DONE 2026-12-10] Make room in the source.** With 148 bytes of CRLF headroom, strip dead switches and
   verbose output in `solver_v5.cpp` first (or switch to file upload, see Contest rules) and re-verify that
   output is unchanged on `ex1`, `ex2` and a few tests3 cases at a fixed seed.

1. **[DONE via v5, 2026-12-10: per-run σ ≈ 0.127] Measure judge noise on v4 (was step 4; now first).**
   - Submit a `v4` seed-2 (`ROUTE_RNG=12346`) on G++20. It is cheap and the same quality as v4, so it is
     safe to leave as the final. Log it as `v4_seed2` in `official_results.csv`.
   - It measures per-test σ directly. If σ stays near 0.135, the decision bar for a single official
     comparison is ~±2 points; treat smaller official differences as ties and decide on local mixed-size
     evidence plus per-test consistency.
   - Optionally also run a **v4 judge speed probe** (`calib/make_probe.py` pattern) to get v4's own
     local/judge ratio and confirm the `TL≈0.72` calibration.

2. **[RE-OPENED 2026-12-10: 1.5× time = +0.074% easy, +0.509% hard ≈ +0.28% official; prefer a whole-run/`anneal` speedup over `exchangePass` alone] Speed up `exchangePass` — only if a time-scaling test says extra time pays.**
   - **Gate first:** run v4 locally at `TL=0.72` vs `TL=1.1` (1.5× time) on tests3 with ≥2 seeds. If 1.5×
     time gains under ~0.3%, a 1.5–2× `exchangePass` speedup (≈ +10% total search) will not pay; skip it.
     Current evidence leans that way: official time/score correlation 0.12, v4 won with 9 short-CPU
     tests, and `tests3_25_full` (TL=4.3) is a tie between versions.
   - If it does pay: `exchangeSearch` uses 22.5% of time (`64–82%` + `90–94.5%`).
   - **`float` `edge` matrix caveats:** edge magnitudes are ~1e-3, so float resolution is ~1e-10, far above
     the `1e-13` improvement thresholds. Raise those thresholds (e.g. `1e-9`) or the DP will take
     float-rounding "improvements". The judge's L2 is not Apple Silicon's; local cache wins may not carry.
   - **Profile before choosing a fix:** `exchangePass` rebuilds the `(N+1)²` int `limit` table (1 MB of
     writes) on every pass, in addition to the main `(a, b, c)` scan. Find which dominates. Tighter
     window/precedence early breaks in the `(a, b, c)` loops remain a candidate.
   - Verify the real G++20 speedup with a Custom Invocation probe (both `anneal` and `exchangePass` rounds).

3. **[REJECTED 2026-12-10: confirmation −0.010%] Budget-aware Lagrangian dual & `reinsertK` targeting (small, targeted).**
   - Gate first: count how often `exchangeSearch` sees `over=true` and how often final routes sit within
     ~1% of `B` on cost-family instances. If the budget rarely binds, skip this.
   - Then: `lagMu` only rises reactively after a batch exceeds `B`, and `reinsertK` picks agents only by
     local arc regret. Try a **cost-regret sampling mode** in `reinsertK` (when `s.cost > 0.90 * B`, pick
     high-`PIN*O` misordered pairs alongside bad-arc nodes) and smoother dual steps for `lagMu`.

4. **Multi-basin search + crossover (was step 2; now last, weakest case).**
   - Its motivation was the `+1.64` oracle gap, which is noise (see Status). The cited per-test losses
     are ordinary noise too.
   - The proposed schedule cuts the main SA from `0.64` to `0.46 TL`, and SA is where most gain comes from.
     Related attempts failed: the v3.2 repair phase lost to v3.1, and `research_940`'s three-period
     reheating schedule was negative.
   - If tried at all, keep the main SA length and apply diversification only where SA converges early and
     time would otherwise be idle (small and medium N). Iterated ruin-and-recreate via `reinsertK` /
     8–12-agent reinsertion is the variant to try first, as a kick, not a schedule rewrite.

**Final discipline (unchanged):** only the last positive-scoring submission goes to system testing (100
tests). Submit the chosen final last, confirm it is positive on all 25 tests, and stay under 65,536 bytes.

## Cautions

- **Keep official and local results strictly separate** in every report.
- **Do not edit verified baselines** (`solver_v3_1.cpp`, `solver_v3_3.cpp`, `solver_v4.cpp`); new work goes in `solver_v5.cpp` (or `solver_v6.cpp` once v5 is submitted), and the submission is always regenerated with `make_submit.py`.
- **Picking the best of many noisy runs overstates it** (the oracle figure is an example): validate multi-seed on `tests3` (primary) and `HoldoutA` (large-N check) at `TL≈0.72`, then confirm consistent per-test wins on the judge.
- **Retracted earlier claims (kept for continuity):**
  - The `+1.64` oracle gap as evidence of headroom (2026-12-10: consistent with pure noise).
  - Low v4 CPU times as the `elapsed()` wall guard firing (2026-12-10: `clock()` is wall time on the judge; the cause is judge load).
  - "Judge ~3–4× slower, local `TL=1.1` ≈ judge 4.4 s" (2026-12-10: ~5.4× and ~3.9 s CPU, so ≈ `TL=0.72`).
  - Test sizes do not form "five tiers of exactly five".
  - Earlier 10–16 M iteration / +15–25 point prediction for v3.1 was overstated (actual: +5.3).
- Codeforces statement page returns HTTP 403 to automated fetches.

## File map

| Path | What |
|---|---|
| **`solver_v4.cpp`** | **current best & last official submission (`889.6687`, 63,601 B LF / 65,388 B CRLF, SHA-256 `93f9c863abfc331b...`)** |
| `solver_v5.cpp` | readable v5 dev source (v4 move choices, faster `propose` and `exchangePass`, dead switches removed, extra verbose counters); edit this |
| **`solver_v5_submit.cpp`** | generated from `solver_v5.cpp` by `make_submit.py` (57,337 B LF / 59,003 B CRLF, SHA-256 `0a1ce015a9a6f21b...`); paste this |
| `handoff/tools/make_submit.py` | strips `//` comments and blank lines for submission; prints sizes |
| `tests_hard/`, `research_v5/hard/` | 24 judge-like hard instances (57 MB, regenerable from `hardset.manifest`); sweep harness, sweep CSVs, version replay, README |
| `research_v5/` | v5 step 2/3 benchmark CSVs, `rb.py` bench runner (`--bin name=path@ARM`), rejected step-3 arm source |
| `solver_v3_3.cpp` | previous submission (`888.3270`, 59,058 B, SHA-256 `b0120c9ed00ead0f...`) |
| `solver_v3_1.cpp` | v3.1 baseline (`888.1460`, 64,865 B, SHA-256 `ba40a8e9270ca02f...`) |
| `solver_v3_2.cpp`, `solver_v3_2_notes.md` | unpromoted budget-gated 930 candidate (SHA-256 `771ec8766a60b1fb...`) |
| `solver_v3_1_rerun.cpp`, `solver_v3_1_seed2.cpp` | unsubmitted v3.1 noise-run copies |
| `solver_v3.cpp`, `solver_v2.cpp`, `solver.cpp` | earlier versions |
| `official_results.csv` | all official per-test results through `v5` (`v0, v2, v3, v3.1_g23, v3.1_g20, v3.3, v4, v5`) |
| `HANDOFF.md`, `handoff/archive/` | this handoff and archived v3 / v3.1 / v3.2 / v4 (2026-12-09) handoffs |
| `research_930/` | 930 research report, audit, selector comparison |
| `research_940/` | relaxation-sensitivity research (assignment duals, adjacency-cost ranking, separated-block move, 3-period reheating — all not promoted; reheating was negative) with evidence archive |
| `solver_v3_1_notes.md`, `solver_v3_notes.md`, `solver_research.md` | per-version notes |
| `../local_scorer.cpp`, `local_scorer` | supplied scorer |
| `calib/README.md`, `calib/gen_param.py`, `calib/sweep.py`, `calib/fit_sizes.py`, `calib/make_probe.py` | local calibration, parametric generator, judge probe builder |
| `tests3/` | 25 mixed-size local benchmark cases (`.in`, `.hidden`, `.in.bound`); **primary local screen** |
| `tests/`, `tests2/` | earlier local benchmark sets (cost/plant/prec/rand/risk × N=10–500) with `bench_seed*.txt` results |
| HoldoutA_N500 | **inputs not saved in this folder.** Regenerate with `calib/gen_param.py` and record the families/seeds used next time |
| `handoff/tools/analyze_official.py`, `handoff/tools/verify.cpp`, `handoff/tools/generate_stress.py` | official stats, v3 randomized checker, stress-input generator |
| `handoff/tools/v32/` | v3.2 build/screen scripts |
| `handoff/evidence/` | v2/v3-era evidence logs (`long`, `paired`, `release`, `upper`, `v2`) |
| `solver_handoff.zip` | **stale** bundle from 2026-12-09 14:31 (v2/v3 era); does not contain v3.1+ |

Build command: `clang++ -std=c++20 -O2 -Wall -Wextra -pedantic solver_v5.cpp -o v5` (clean on C++17/20/23).
Submission: `python3 handoff/tools/make_submit.py solver_v5.cpp solver_v5_submit.cpp`.

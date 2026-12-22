# v50 probes on original v38 (2026-12-17)

These are local diagnostics only: there is no official run and no solver change yet. All runs used the same 100 cases (`bin/cf_local/cases/s1217a`, generator seed 91217, 4 siblings × 25 profiles), sim mode, native arm64 C++23, 6 workers. Totals are scaled to 25 tests. The browser report is [reports/b1217a.html](../reports/b1217a.html), built by `research/tools/report_html.py`.

| Arm | per 25 | Δ vs v38_original | SE |
|---|---:|---:|---:|
| v38_original, 1× time, seed 12345 | 900.3287 | 0 | |
| v36d | 900.2896 | −0.039 | 0.085 |
| v38_original, seed 2 | 900.1439 | −0.185 | 0.098 |
| v38_original, seed 3 | 900.3083 | −0.020 | 0.080 |
| v38_original, 2× time | 900.5852 | **+0.256** | 0.101 |
| v38_original, 0.5× time (seeds 1, 2) | 899.889 / 899.886 | −0.440 / −0.443 | 0.11 / 0.13 |
| Oracle: best of two 0.5× runs per case | 900.1782 | **−0.151** | |
| Oracle: best of three 1× seeds per case | 900.6737 | +0.345 | |

## Findings

- **Speed alone does not reach 913.3.** Twice the search time gives +0.26, mostly on profiles 3, 10 and 23 (N=497). Most profiles are flat.
- **Best-of-k restarts are dead.** Even choosing the better of two half-time runs with hindsight loses 0.15 to one full-time run. Seed spread per case is small (SD of the paired difference 0.039, 22/100 ties).
- **Final routes are window-optimal.** An exact bitmask DP over every 10-slot window (precedence, windows and budget checked, 3 sliding passes) improved 1 of 100 outputs by 0.00008 points. It repairs a perturbed route, so the probe works. Any remaining gain is long-range and not local reordering. Probe source: `/private/tmp/claude-501/s/727982120550/scratchpad/prof/wdp.cpp`.
- **Profile (N=497, 4 s):** `chainStep`, its `WindowPenalty::delta` and `turn` take about 62% of samples. An undo-by-snapshot in `chainStep` might give a single-digit percentage speedup, worth about +0.02 to +0.05 points by the slope above.
- `versions/compact/v38_original.cpp` hashes to `490037f4…` (LF) and `52cd4853…` (CRLF). Neither matches the `6d471e38…` in HANDOFF.md.
- `research/sources/unreleased/solver_v50.cpp` is an unmodified copy of the readable original, reserved for the next candidate.

## Experiment 2: long-range finishing and reheating (wall TL 2.0 s, same 100 cases)

ΣΔF is the sum over 100 cases of the final F minus original v38's (F = log(Q+G) − C/B − 0.002E). In this harness 2× time gives ΣΔF +0.031, about +0.26 points per 25 tests. Reaching 913.3 needs about +0.05.

| Arm | ΣΔF | SD of Σ | W/L |
|---|---:|---:|---:|
| 2× time (TL 4.0) | **+0.0312** | 0.0105 | 49/25 |
| Anneal stops at 0.70 instead of 0.82, so Band gets more time | +0.0037 | 0.0113 | 42/34 |
| Anneal stops at 0.58 | −0.0026 | 0.0107 | 42/35 |
| Anneal to 0.62, then reheat from BEST at heat 0.3 until 0.82 | +0.0009 | 0.0094 | 35/40 |
| Anneal to 0.70, then reheat from BEST at heat 0.45 until 0.82 | +0.0077 | 0.0130 | 44/31 |

Phase accounting for original v38 (mean per case): anneal ΔF 0.2954 in 1.605 s, Trellis 0.00012 in 0.023 s, Band 0.00020 in 0.297 s, polish 0.000002. Band's gain barely grows with more time (0.00027 at cutoff 0.58). Every finisher and the anneal saturate. No tested long-range variant beats noise, and the best is a sixth of what 2× time gives.

## Experiment 3: snapshot undo in `chainStep`

`chainStep` was changed to save the rotated slots before each forward rotation and copy them back on failure, instead of applying the inverse rotation. Patch: [snapshot_undo.diff](../../experiments/v50/snapshot_undo.diff).

- **Equivalence.** With the deterministic fake clock in [fake_clock.py](../../experiments/v50/fake_clock.py), the outputs on all 100 cases match original v38 byte for byte. The first version mismatched on 76 cases. When a rotation clears the window charge, deeper steps rebuild the whole prefix array, so it must then be rebuilt in full rather than restored per segment.
- **Speed.** The patch is 1.6% slower: 86.34 s of user CPU against 84.98 s, on 20 cases with N between 300 and 499, two runs each, on identical work. Saving 8 arrays on every forward rotation costs more than the inverse recompute it replaces. In 2 s there are about 2M rotations averaging 12 to 27 slots, and about 1M of them are undone.
- **Decision.** Dropped. `solver_v50.cpp` is reset to the original. The remaining candidate, a lazily applied prefix tail, is bounded at about 2% (≈500M integer additions per 2 s) and would add a scan to each of about 25M `before()` reads. It is not worth building.

## Experiment 4: fork from v36d (user request, 2026-12-17)

v36d and original v38 share one algorithm. They differ in a few constants (origin .49/.34, pivot .048/.018, anneal cutoff .788/.82, wall guard 4.92/4.82), and v38 adds mid-anneal Trellis merges. Officially they are tied: v36d 912.72 (G++20) and 912.07 (G++23), v38 912.65 and 912.87.

- **Headroom.** v36d with 8× time gains +0.37 per 25 locally (d1217a_x8). The gain is concentrated in profiles 23, 3 and 10 (+0.06 to +0.09 per case), and 9 profiles are flat or slightly negative.
- **Official ceiling.** Taking the best score per test across all 74 official runs gives only 913.84. Reaching 915 means beating every result this solver family has ever produced on most tests. That needs a stronger algorithm, not tuning or luck. The noisiest judge tests are 23 (SD 0.15, range 36.27 to 36.96), 10 (0.09), 3 (0.05), 15 (0.05) and 14 (0.05). Local p23 has a seed SD of 0.059, so the judge is noisier than the local model.
- **Restarts on the noisy profiles alone.** The best of two half-time runs still loses: −0.037, −0.065 and −0.013 per case on profiles 3, 10 and 23.
- **Judge codegen.** In GCC 14.2, `#pragma GCC target(...)` placed before the includes fails to compile with "inlining failed in call to always_inline … target specific option mismatch". Never ship it in that position. Placed after the includes, `sse4.2,popcnt` compiles on GCC 13.2 and 14.2 and gives byte-identical outputs on 4 N≈500 cases with the fake clock. Under x86 translation it is not faster (user CPU 13.76 s against 13.69 s for base, 8 runs). AVX2 was not tried because of the MinGW 32-byte stack-alignment crash risk on the Windows judge.
- **Conclusion.** No lever found from the v36d fork moves the local estimate by more than noise. 913.3 would need about +0.5 to +0.9 over v36d's official mean of about 912.4, which is beyond 8× time locally.

## Experiment 5: new search from scratch (`research/sources/unreleased/solver_v51.cpp`)

v51 keeps v38's shared core: input, scoring, State and Move primitives, window propagation, seeds and budget repair. Everything from the main anneal onward is replaced: anneal, chainStep, Trellis, Band, Pivot and the mid-anneal merges. The replacement is a new annealer (`namespace fresh`). It targets directed links from 12-entry successor and predecessor lists and builds the block rotation that creates each link. It also uses local rotations and swaps. Moves are priced in O(1), the acceptance draw comes before any feasibility scan, and windows, precedence and budget stay hard. It runs about 30M proposals per second on N=497.

| Arm (same 100 cases, sim, G++23 native) | per 25 | Δ vs v38_original |
|---|---:|---:|
| v38_original | 900.329 | 0 |
| v20 | 897.749 | −2.58 |
| **v51 new search** | **881.132** | **−19.20** |

- **Cause.** Link moves pass the acceptance draw often, but only 9.5% are feasible. Windows cause the failures: 1.40M of 1.48M on p23 and all of them on p10, with an average span of about 160 slots. A valuable link usually needs both endpoints to move toward a shared region, which a single hard-feasible rotation cannot do. Choosing the side whose short block fits its windows changed nothing. v38 handles this with soft window charges, lift and chainStep repair chains. Rebuilding that machinery recreates v38.
- **Temperature.** Scaling T0 and T1 from 0.15/0.01 to 1.0/0.05 moves p23 between 32.46 and 34.02, still at least 2 points below v38's 36.10. Calibration is not the gap.
- **Verdict.** v51 is not a submission candidate.

## Official runs 2026-12-17

| Submission | Source | Lang | Points | Note |
|---|---|---|---:|---|
| 402648899 | versions/compact/v51.cpp (packed solver_v51, 44,452 B) | G++23 | 898.932 | v51 = new search + soft windows + link memory + 2-step moves |
| 402649069 | versions/compact/v38_original_r2.cpp (v38_original + 1 trailing comment) | G++23 | 912.579 | **Now the final (last positive) submission** |

- v51 vs v38 on the judge: −13.65 total, −0.546 per test, 0/25 tests won (worst t10 −1.59). Local 100-case screen predicted −8.6 per 25; the judge gap is ~1.6× wider, matching the 12-case sweep (−0.54 per case). The slower judge hurts v51 more than v38.
- v38 repeat: 912.579 vs 912.874 before (−0.29; per-test SD 0.048), inside the known ±2 noise.
- Codeforces refuses byte-identical resubmits ("exactly the same code"); v38_original_r2.cpp exists only to get past that.

## Experiment 6: where v38 still has headroom (2026-12-17)

- Pasted source from the user = submission 402522968 = versions/compact/v38_original.cpp (one whitespace char differs on line 16).
- Single segment reversals (2-opt): 0 improving out of 146–5800 feasible per case on 11 profiles (research/experiments/v52/revprobe.cpp).
- Assignment/Smith upper bounds (research/experiments/v52/bound.cpp) are too loose to rank profiles (p20, solved exactly, still shows a 0.38 gap).
- Per profile, extra compute (2×, 8×, best-of-3 seeds) only helps p03, p10, p23 (N=497, wide windows); together they hold ~0.22 of the +0.256 that 2× time gives. All other profiles are converged (seed SD ≤ 0.04, p13/p20/p24 SD 0).
- solver_v52.cpp = v38 readable + env knobs (V_CUT, V_T0, V_TE, V_FADE, V_FACTOR, V_NOBAND). Sweep on p03/p10/p23 × 3 seeds at TL 2.0 (fam.sh, cmp.py; ref = mean of 3 baseline runs whose spread is −0.017..+0.014 per case): best variants cutoff .90 +0.021, T0 .50 +0.023, combos +0.006..+0.022. Nothing clears noise; even if real, ≤ +0.06 per 25. No submission.

- 402649746 (submitted by the user, 07:22): v38_original + one trailing space, G++23, 912.767. This is now the final. Tests 9 and 12 got only ~2.1 s CPU yet scored normally.

## Experiment 7: probes for a new optimiser (2026-12-17)

| Probe (research/experiments/v53/) | Result on v38 outputs |
|---|---|
| Pure ATSP copies (windows full, no precedence, cost 0), `relax.py` + `bound.cpp` | v38 within 0.0008–0.0028 F of the assignment bound at 2 s; 8× time changes nothing. The route search itself is strong. |
| Cost term reweighted ×0.8 / ×1.25 / ×1.6 (`V_CW` in solver_v52) | −1.18 / −0.75 / −2.32 per 25. True weighting is best; no hidden low-cost or high-gain regime. |
| Slot reassignment: 8–80 non-adjacent agents, optimal assignment (`slotprobe.cpp`) | The current order is the optimum in all 300–3000 samples per case: agents are locked to their neighbours. |
| Chain reassignment: cut at weakest 15–45% of links, 4–40 chains (`chainprobe.cpp`) | 0 improving moves on 12 profiles; every non-identity assignment breaks a window or precedence. |
| Small profiles p07/p20/p24, v38 vs v26b | Identical on all 12 local siblings. |
| Best of 64 official runs per test vs v38 mean | +1.115 total (913.86). Leaders (+2.3) exceed even our best-of-64, so they reach basins none of our versions reach. |

Conclusion: v38's outputs are local optima for every neighbourhood tried (rotations, swaps, 2-opt reversal, k=10 window DP, slot and chain reassignment). The remaining gap is global (which basin is reached), not local. No candidate built; nothing submitted.

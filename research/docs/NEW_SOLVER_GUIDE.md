# Building a different, better solver

Use this guide when you start a new search strategy rather than another round of tuning. It was written on 2026-12-17, after v38 through v53. Details and raw numbers are in [v50_probes.md](../results/analyses/v50_probes.md).

## Goal and finish line

- **Baseline:** `versions/compact/v38_original.cpp`, readable copy `research/sources/solver_v50.cpp`. On the judge it scored 912.874, 912.579 and 912.767 (mean 912.74). The leaders are at 915.15 (#1), 914.87 (#10) and 914.66 (#20). The targets are 913.3, then 915.
- **What counts:** the system test uses 100 fresh instances, four siblings per preliminary test, with the same N and family. Only the last submission with a positive score is system-tested.
- **Done** means all of the following:
  - A candidate beats v38_original by at least **+0.3 per 25** on the 100-case screen, with SE ≤ 0.1 and at matched judge-equivalent time.
  - No profile's mean drops by more than 0.05 points per case.
  - It is packed under the size limit, produces the same outputs as the readable source, and compiles on GCC 13.2 and 14.2.
  - It is handed to the user to submit.
  - If the judge score lands below v38's mean, v38 is resubmitted last.

## Where the gap is

**The gap is global.** v38 reaches a good **basin**, then polishes the route until no neighbourhood anyone has built can improve it. The leaders reach better basins. Design for *which basin the search reaches*, not for squeezing more out of the basin it is already in.

| Finding | Evidence |
|---|---|
| No local move improves v38's final routes | Zero improvements from rotations, swaps, 2-opt reversals, a k=10 window DP, reassigning 8–80 separated agents optimally, and reassigning 4–40 chains optimally (`research/experiments/v52/revprobe.cpp`, `v53/slotprobe.cpp`, `v53/chainprobe.cpp`) |
| Route search alone is strong | With windows, precedence and cost removed, v38 is within 0.0008–0.0028 F of the assignment upper bound (`v53/relax.py`, `v52/bound.cpp`) |
| The score weighting is right | Scaling the cost term ×0.8, ×1.25 or ×1.6 loses 0.75–2.3 per 25 (`V_CW` in `solver_v52.cpp`) |
| Our best runs still fall short | Best per-test score over 64 official runs is only +1.1 above v38's mean. The leaders are +2.3. |
| More compute saturates | 2× time gives +0.256 per 25, 8× gives +0.37, best of 3 seeds gives +0.345. Best of 2 at half time gives −0.15. |
| Headroom sits in one family | Nearly all gain from extra compute is on p03, p10 and p23 (N=497, wide windows). Every other profile ends at the same answer regardless of seed or time. |
| Tuning v38 is exhausted | Cutoff, T0, Tend and fade sweeps on that family stay within run-to-run noise (`v52/fam.sh`, `v52/cmp.py`) |
| A from-scratch search lost badly | v51 (link moves, soft windows) scored 898.93 on the judge (−13.65 vs v38) after −8.6 per 25 locally |

**Profiles map to tests:** local profile pk mirrors judge test k, except p15 (local 36.7 vs judge 44.5) and p20 (26.4 vs 29.3). The local generator for those two does not match the judge, so give them less weight.

## Steps

1. **Read** [AGENTS.md](../../AGENTS.md) for limits and commands, then the scorer. In [instructions.md](../../instructions.md), lines 7–11 list the **excluded techniques**; they are a hard guardrail. Check every design against them before writing code. The research method later in that file applies here too.
2. **Choose** a hypothesis below, or your own, that changes which basin the search reaches. Before building anything, write its **falsification test**: one cheap measurement whose red or green result decides whether to build.
3. **Run** the falsification test on the p03/p10/p23 family with `fam.sh`, using `cmp.py` against the three-baseline reference. The step is done when the result is clearly red or green relative to the baseline spread (−0.017 to +0.014 per case).
4. **Build** in a new file copied from `solver_v38_original.cpp`. Keep its IO, `State`, scoring and `polish`, and replace or extend the search. A route-producing stage can hand its result to v38's anneal or polish for the finish.
5. **Screen** on 100 cases with `research/tools/cf_local.py` (case set `bin/cf_local/cases/s1217a`, seed 91217), running v38_original and v36d arms alongside. Repeat v38 to see its spread.
6. **Pack and verify** as described under Submission, then hand the candidate to the user.

## Hypotheses, ranked

1. **Start dependence (decides 2 vs 3).** From one start, run v38's anneal with k RNG seeds; then run it from k different constructions with one seed. v38's constructions are `edf`, `sidney`, `nn`, `cc` and the joint seeds in `main`. *Green:* final F varies across starts much more than across seeds, so basins are chosen early; go to 2. *Red:* starts don't matter; go to 3.
2. **Multilevel search.** Contract strong links into chains, for example with a cycle cover or matching on link value minus Smith-order cost. Solve the contracted problem of about N/3 super-agents, where a move carries whole chains with their summed tokens and prices, then expand and refine with v38. *Falsify:* on the family, measure the edge overlap with v38's route (a different basin?) and the final F at equal time.
3. **Basin-level search dynamics.** Use strong, targeted perturbations between full v38 descents, with acceptance at the basin level (late-acceptance or threshold acceptance, or long-term memory of links). Population search with recombination sits next to an excluded technique (splicing two annealing trajectories), so clear any such design with the user before building it.
4. **Exact solve for narrow windows.** p13 has at most 19 agents per position window and p07 at most 26. A DP over window states can certify optimality or find better routes. On the judge, v47 scored 25.440 on test 13 against v38's 25.417, so v38 is not optimal there. The gain is small but certain.
5. **Judge speed.** Codeforces is believed to compile with `-O2` and no `-march` (unverified). `#pragma GCC target` placed after the includes compiles on GCC 14. Measure with a fixed-work build so the judge's reported time shows the speed, and get the user's OK before submitting it. Worth at most about +0.25 per 25.

## Measurement facts

- **Judge-equivalent time:** `ROUTE_TL=2.0`, or `cf_local.py` sim mode, which scales CPU by about 1.96. The judge runs about 2.2× slower than this Mac.
- **Noise:**
  - 100-case screen: SE 0.085 per 25.
  - Judge: about ±0.3 on the 25-test total. Per-test SD reaches 0.16 on tests 23, 15, 10, 18 and 14.
  - Family sweep (36 runs): SE about 0.012 per case.
- **Judge timing:** some tests get only 2.0–3.7 s of CPU, because the run stops at 4.82 s wall. This barely matters: tests 9 and 12 ran at about 2.1 s and scored normally.
- **Memory:** v38 uses about 45 MB on the judge. The limit is 256 MB.

## Submission

- **Size:** at most 65,536 bytes including CRLF. `research/experiments/v51/pack51.py` is a template: it drops v38's unused search range and minifies, keeping `#` lines and the `extern "C"` line on their own lines.
- **Equivalence:** `research/experiments/v50/fake_clock.py SRC OUT` replaces `elapsed()` with a step counter (`FAKE_STEP`), so the packed and readable builds must give byte-identical outputs. It matches the readable layout only. For a packed file, insert the same counter body after `#else\nstatic double elapsed(){`.
- **Compilers:** Docker `--platform linux/amd64`, `gcc@sha256:82549aa8f90ada3236a8be70c74543132a76662ef33f0c3271ed802b81584a82` (14.2) and `gcc@sha256:1a329d91cbe1d4b38053041a5f5606b428f3d9ff851592eaf968e0286df32c4b` (13.2), both with `-std=c++20` and `-std=c++23`.
- **Resubmits:** Codeforces rejects byte-identical source, so add a trailing comment line.
- **Who submits:** only the user, unless the user says otherwise in chat. Append every official run to `research/results/official_results.csv` (columns version,test,time_ms,mem_mb,points; labels like `v38_original_g23_r3`).

## Tools

| Tool | Use |
|---|---|
| `research/tools/cf_local.py run v38_original v36d research/sources/solver_vX.cpp --inputs bin/cf_local/cases/s1217a --std 23 --tag T --baseline v38_original -j 6` | 100-case screen, one arm per listed solver. Results go to `bin/cf_local/runs/T/scores.csv`. `--no-control` skips the v20/v27b arms. `--rate` changes simulated time (0.9789 = 2×). |
| `research/experiments/v52/fam.sh TAG BIN "ENV=.."` and `cmp.py` | p03/p10/p23 × seeds 1–3 at TL 2.0, compared against the base/base2/base3 reference |
| `research/experiments/v52/all25.sh` | One s00 case per profile × 2 seeds. Hardwired to `bin/v52_dev`. |
| `research/sources/unreleased/solver_v52.cpp` | v38 with env knobs `V_CUT`, `V_T0`, `V_TE`, `V_FADE`, `V_FACTOR`, `V_NOBAND`, `V_CW` |
| `v52/bound.cpp`, `v52/revprobe.cpp`, `v53/slotprobe.cpp`, `v53/chainprobe.cpp` | Upper bound, 2-opt, slot and chain reassignment probes. Each takes an instance and a route. |
| `v52/stats.py`, `v53/overlap.py`, `v53/relax.py` | Matrix symmetry and constraints, window coverage per position, relaxed instance copies |
| `bin/cf_local/runs/b1217a`, `_s2`, `_s3`, `_x2`; `d1217a_x8` | Saved v38 runs: default seed, seeds 2 and 3, 2× time, and v36d at 8× |

## v38 code map (`solver_v38_original.cpp`)

| Line | Part |
|---|---|
| 673 | `State`: order, positions, token/price prefix sums, cost, G, E |
| 1084 | `BEST` / `offerBest`, the global incumbent |
| 1115 | `WindowPenalty`: soft position windows during the anneal |
| 1286–1520 | Move generators: `quick`, `braid`, `fan`, `lift`, `heatBath` |
| 1552–1690 | `turn` and `chainStep`: LK-style ejection chains (about 62% of the profile, with `WindowPenalty::delta`) |
| 1704 | `Trellis`: path DP over saved snapshots (contributes about 0) |
| 1845 | `Pivot` |
| 1936 | `anneal`: the main search, adaptive temperature, cost price decaying to 1 |
| 2185 | `Band`: beam search over block orders (contributes about 0) |
| 2445 | `polish` |
| 2825 | `main`: seeds, budget repair, anneal to 0.82·TL, Trellis, Band, polish |

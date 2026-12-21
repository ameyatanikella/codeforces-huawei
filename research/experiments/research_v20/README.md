# V20 Solver: Paper-Derived Multi-Agent Algorithmic Upgrades

Built on top of the current official leader (`v17_densegate`, **908.5497** on 25 judge tests), `solver_v20.cpp` / `solver_v20_submit.cpp` translates concrete combinatorial mechanisms from five multi-agent optimization papers into zero-overhead C++20 and validates them across five instance families (`hard`, `fp`, `tf`, `dr`, and fresh 25-test shadow suites).

## 1. Mapping the 5 Papers to V20

| Paper | Core Mechanism | Applied in V20? | Empirical Result |
|---|---|---|---|
| **GeoPAR** (`arXiv:2609.00577v1`) | Sparse constraint/geometry candidate cache (`PWin`) + cache-guided cost-aware conflict scoring | **Yes** (`canBeAdj` exact DAG filtering + O(1) cost-aware `rerank` + bit-packed preferred move direction in `PREF`) | Removes 5.6–15.4% precedence-impossible candidates on dense DAGs (`tf`/`dr`); bit-packed direction bias (75% cheaper/feasible side vs 50/50 coin flip) adds `+0.108%` to `+0.129%` on `hard` and lifts both 25-test shadow holdouts. Multi-view Smith-rank candidate dilution (`V20_POOL`) hurt (`-0.055%`) and was dropped. |
| **CHO** (`arXiv:2305.12860`) | Two-layer dynamic coalition formation + Nash-stable switching | **Yes (inline dynamic coalitions)** (`updateCoalitions` -> `coalFwd`/`coalBwd` in `propose`) | Detecting edge-strength coalitions (above 58th percentile of live route edges, length ≤ 16) and relocating intact coalitions along the GeoPAR direction won `+0.043%` (41W/20L/3T) standalone and synergized strongly with GeoPAR. Standalone macro-SA coalition phase (`V20_CHO_MACRO`) was neutral (`-0.010%`) and dropped. |
| **IFAC 2017** (`S2405896317310777`, Yoon & Kim) | Virtual-task Hungarian assignment + path stretching | **Yes** (regret-targeted fragment selection + local boundary path stretching in `assignFragments`) | `+0.045%` standalone in Round 1; in Round 4–5 rescued `fp` while reducing holdout variance (`SE 0.0136%`, `z=+2.08` on 73 unseen holdouts). |
| **MAOM-COP** (`tel-01427171`, Ines Sghir 2017) | Cooperative multi-agent metaheuristic with RL Decision-Maker selecting intensification/diversification agents | **Yes** (UCB1 online RL Decision-Maker over all 6 post-anneal agents in `0.945..0.985 TL`) | `+0.056%` (R1) and `+0.043%` (R2) standalone; unified with `targetedPass` (Hungarian B&B) and `diagram` (chain beam search). Churn-adaptive cooling (`-0.051%`), in-anneal bandit (`-0.016%`), and cutting main SA from `0.865` to `0.850` (`-0.027%`) all hurt and were dropped. |
| **PARCO** (NeurIPS 2025, `arXiv:2409.03811`) | Parallel AR decoding + priority-based conflict handlers | **Tested & ablated out** (`USE_PARCO_RECONN` top-2 conflict-free join opening in `targetedPass`) | Opening 2 joins simultaneously starved weak-edge cuts (`-0.013%` vs `+0.043%`); removed. Existing incoming-conflict penalty in `rerank` retained. |

## 2. Experimental Progression (all paired against `v17dg` = 908.5497 baseline)

### Round 1 (Runtime-knob screen, 40 instances × 1 seed, TL=1.5s, 520 runs)
Top 4 positive arms (despite ~4.5% iteration slowdown from runtime branches in `v20_lab`):
- `maom_a1` (MAOM-COP UCB1): **+0.0559 ± 0.0317%** (24W/13L/3T, positive on all 5 families)
- `ifac` (IFAC regret-targeted Hungarian + stretch): **+0.0454 ± 0.0370%** (21W/15L/4T)
- `cho_ch1` (CHO edge-strength coalitions): **+0.0306 ± 0.0388%** (20W/17L/3T)
- `geopar2` (GeoPAR cost-aware rerank + direction bit): **+0.0153 ± 0.0313%** (20W/16L/4T; +0.048% vs same-binary `ctrl2`)
- Dropped: `eqblk` (−0.045%), `maom_c1` (−0.051%), `pool` (−0.055%), `maom_a2` (−0.016%), `cho_mac` (−0.010%).

### Round 2 (Compile-time specialized zero-overhead arms, 40 instances × 2 seeds, TL=2.0s, 720 runs)
- `r2_maom`: **+0.0425 ± 0.0226%** (21W/16L/3T)
- `r2_cho_geo`: **+0.0334 ± 0.0261%** (24W/13L/3T; `hard` +0.126 ± 0.054%)
- `r2_ifac_parco` (−0.0126%) and `r2_maom_wide` (−0.0267%) identified `USE_PARCO_RECONN` and cutting main SA below `0.865` as harmful.

### Round 3 (Clean ablation & combination, 64 instances × 2 seeds, TL=2.0s, 1,024 runs)
- `r3_v20a` (`DAG + GEOPAR + CHO + MAOM`): **+0.0769 ± 0.0242%** (`z = +3.18`, 37W/24L/3T; `bench_shadow` **+0.189 ± 0.039%**, 14W/2L; `hard` +0.125%)
- `r3_cho` (`DAG + CHO`): **+0.0430 ± 0.0242%** (41W/20L/3T)

### Round 4 & Round 5 (Strict Unseen Holdout Validation, TL=2.0s, fresh seeds)
Tested on completely unseen instances (held-out halves of `hard`, `fp`, `tf`, `dr` + two independent 25-test fresh-seed shadow suites `bench_shadow_holdout` and `bench_shadow_r5`):

| Suite | Instances × seeds | `V20` vs `v17dg` | W / L / T | `hard` | `shadow-25` (pts) |
|---|---:|---:|---:|---:|---:|
| Round 4 Holdout | 73 × 2 | **+0.0283 ± 0.0136%** (`z = +2.08`) | 39 / 25 / 9 | +0.108 ± 0.046% | **+0.2682 pts** (910.11 → 910.37) |
| Round 5 Face-Off | 50 × 2 | **+0.0519 ± 0.0276%** (`z = +1.88`) | 27 / 17 / 6 | +0.129 ± 0.046% | **+0.4511 pts** (908.70 → 909.15) |
| **Pooled Unseen (R4+R5)** | **123 × 2** | **+0.0379 ± 0.0138%** (**`z = +2.75`**) | **66 / 42 / 15** | **+0.118%** | **+0.36 pts avg** |

## 3. Submission File & Verification

- Readable source: `../solver_v20.cpp` (2,585 lines)
- Submission file: `../solver_v20_submit.cpp` — **63,465 B LF, 43 lines, 63,508 B CRLF (2,028 B headroom below 65,536 B)**
- **Assembly equivalence**: `clang++ -std=c++20 -O2 -S` on `solver_v20.cpp` vs `solver_v20_submit.cpp` is bit-for-bit identical on both POSIX and `-DMOCK_WIN`.
- **Windows `_WIN32` check**: Passes `clang++ -std=c++20 -fsyntax-only -DMOCK_WIN -fms-extensions -fdeclspec` with `#ifdef _WIN32` forced on.
- **C++17 / C++20 / C++23**: Zero errors.
- **ASan + UBSan**: 11/11 valid across `N=1`, `N=2`, `ex1`, `ex2`, `cost_010`, `prec_060`, `hard`, `fp`, `tf`, `dr`, `shadow`.
- **Mock-judge release timer (`-DMOCK_WIN`, no `ROUTE_TL`)**: 8/8 valid, stopping cleanly at `4.54 s` CPU on all large instances and `0.00 s` on small instances.

## 4. Official Judge Result (2026-12-13)

`solver_v20_submit.cpp` scored **909.648971** across all 25 judge tests (appended to `../official_results.csv` as `v20`), beating every previous submission:

- **vs `v17_densegate` (908.5497):** **+1.0993 points (+0.1210%)**, 15W / 9L / 1T
- **vs `v17` (907.4861):** **+2.1629 points (+0.2383%)**
- **vs V15–V17 mean (907.144):** **+2.505 points** (beats `research_time`'s 4× CPU projection of ~909.4!)
- **New all-time per-test records on 10 / 25 tests:** tests 1 (`48.0330`), 2 (`43.6831`), 3 (`34.9426`), 5 (`29.9697`), 8 (`39.7693`), 10 (`37.4890`), 12 (`27.5121`), 15 (`44.2705`), 18 (`30.0816`), 22 (`29.8421`).
- **Sum of per-test all-time bests:** lifted to **910.3948**.
- **Runtime:** 4,500–4,578 ms CPU across all 25 tests, 0–6 MB RAM, zero timeouts.


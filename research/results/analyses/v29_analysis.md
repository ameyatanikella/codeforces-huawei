# Routing v29: Statistical Analysis, Structural Changes, and Verification

> **STATUS: IGNORE FOR FUTURE SUBMISSIONS.** Official judge total = **911.1508036794** (`-0.5768` vs `v27b`, SE `0.3357`, `t = -1.72`, `9W/14L/2T`, max time `4750 ms`, max mem `18 MB`). Biggest losses vs `v27b`: T10 (`-0.2910`), T3 (`-0.1010`), T23 (`-0.0946`), T5 (`-0.0776`), T21 (`-0.0345`). Biggest wins: T15 (`+0.0627`), T19 (`+0.0291`), T9 (`+0.0263`).
>
> **Current standard:** `v27b` (**911.7276417861**). Do not use `v29` as a base for future submissions; note that `v29`'s extra `chainStep` trials (`40`/`50` vs `30`) hurt on large `N ~ 497` instances (T10, T3, T23, matching local `shh_10_N497.in` `-0.1759`).

## 1. Statistical Analysis of Official Results (v0–v27b)
- Best verified official score: **v27b = 911.727642** (v26b = 911.537596, v25 G++20 = 911.260729, v24 = 911.080941, v20 = 909.648971).
- Gap to 914: **2.272358** (~0.0909 pts/test, ~0.249% uniform log improvement).
- Oracle across all recorded runs ≤ v27b: **912.486663** (+0.7590 above v27b).
- Statistically significant historical transitions:
  - `v20 -> v24`: **+1.4320** (SE = 0.3760, t = +3.81, 19W/5L/1T)
  - `v24 -> v27b`: **+0.6467** (SE = 0.2407, t = +2.69, 15W/8L/2T)
  - `v20 -> v27b`: **+2.0787** (SE = 0.4550, t = +4.57, 20W/4L/1T)
- High-volatility tests (std across v24..v27b): T15 (0.086), T6 (0.082), T23 (0.078), T10 (0.069), T3 (0.061), T5 (0.050), T14 (0.049), T17 (0.047).

## 2. Diagnostic & Neighborhood Audit of v27
Started strictly from `versions/compact/v27.cpp` (`research/sources/solver_v27.cpp`), avoiding all v28* sources and techniques.
- **Phase telemetry (25 `shh` @ 2.0s)**: Seed = 697.10 → SA25 = 889.15 → SA50 = 907.28 → SA75 = 912.06 → SAend = 912.19 (+0.129 in last 25% of SA) → Splice = 912.25 (+0.0655 in 50ms) → Chart = 912.26 (+0.0092) → MAOM = 912.26 (+0.0007 across 5,101 calls) → Polish = 912.27 (+0.0092).
- **Exact offline neighborhood audits on 25 converged v27 routes**:
  - Segment reversals (len 2..40): **+0.000000** (0/25 cases).
  - Exact contiguous Window Bitmask DP (`W = 10`, all 10! permutations): **+0.000000** (0/25 cases).
  - Extended `assignFragments` (0.4s): **+0.000000** (0/25); `chart32` (0.4s): **+0.00560** (2/25); `reinsertK` (0.4s): **+0.02118** (3/25); `diagram128` (0.4s): **+0.04051** (6/25).
- **5-seed basin diversity (25 `shh` @ 1.5s)**: Mean-of-5 = 911.8992, Best-of-5 = 912.5473 (**+0.6482**, spread 1.4444). Best vs worst seeds share 47–68% of edges with 100–184 agents displaced >10 positions and 25–50 agents displaced >50 positions.

## 3. Structural Changes in v29 (vs v27)
1. **Coalition-Block Lengths in `chainStep()`**: `v27` hardcoded `len = 1` (and partial `len = 2`), ripping strong sub-chains apart during Lin-Kernighan repair. `v29` runs pass 0 with `len = 1` and pass 1 with intact coalition lengths `min(8, side ? coalFwd[s.p[j]] : coalBwd[s.p[i-1]])` across all 10 outgoing/incoming repair neighbors (`40` trials at `depth > 0`).
2. **Depth-Adaptive Closed-Loop 2-Link Closing Cuts in `chainStep()`**: At the final closing step (`depth == 0`, `50` trials), `v29` probes a third round of cuts that directly link `y = p[j-1]` to its #1 preferred successor (`pos[PREF[y*24]]`) or `x = p[i]` to its #1 preferred predecessor (`pos[invQ[x][0]] + 1`), forming two top-preferred directed edges simultaneously to close long-range LK cycles without slowing intermediate recursion levels.
3. **Focused Post-SA**: `splice` scans all stashed snapshots (`j++` instead of `j += 2`) up to `0.952*TL`, and `MAOM` focuses exclusively on the two productive operators (`diagram` with beam width `W = 128` and `reinsertK`), dropping the zero-gain calls (`frontierSearch`, `mergeChains`, `assignFragments`).
4. **Fast Core**: Shorter-block scratch buffer in `applyBlock`, `M_ARCS == 0` fast path in `precedenceBlock`, incremental `WindowPenalty` prefix updates + `freeAll` skip when all windows are `[0, N-1]`, and packed `junction` reads in `chainStep`.

## 4. Experimental Results
### Rejected / Discarded Hypotheses (44 `dev` cases @ 2.0s vs `v27`)
- Dynamic `edgePrices` refresh (`m1`): +0.020 ± 0.323 (Gain +0.52, Risk -0.56).
- Raw opportunity-loss cut selection in `chainStep` (`m2`): +0.071 ± 0.251.
- Earlier `price->1.0` + stagnation reheating (`m3`): -0.025 ± 0.272.
- `twoLink` inside main SA loop (`s2`): +0.018 ± 0.256.
- Reducing SA cutoff to 0.875 for post-SA (`s3`): -0.009 ± 0.282.
- $O(N)$ `swapBath` 4-cut Gibbs sampler (`s4`): -0.159 ± 0.319.
- Multi-start SA for `N < 50` (15 small cases @ 1.0s): -0.114 ± 0.082 (0W/2L/13T).

### Confirmation & Release Benchmarks
| Benchmark | Cases | TL | v29 vs v27 (/25) | SE (/25) | W/L/T | v29 vs v27b (/25) |
|---|---:|---:|---:|---:|---:|---:|
| Untouched `conf` (seed 12345) | 44 | 2.0s | **+0.3981** | 0.2527 | 21/15/8 | **+0.2249** |
| Untouched `fresh50` (seed 54321) | 35 | 2.0s | **+0.3338** | 0.2828 | 15/8/12 | **+0.2587** |
| **Pooled Untouched** | **79** | **2.0s** | **+0.3696** | **0.188** | **36/23/20** | **+0.240** |
| Default-time `shh` (no overrides) | 25 | 4.75s | -0.2127 | 0.2258 | 9/10/6 | -0.1725 |

- Default-time `shh` totals: `v20` = 911.1947, `v29` = 912.5168 (`+1.3221` vs v20), `v27b` = 912.6893, `v27` = 912.7295.
- On `shh`, `v29` gained `+0.3251` in collaboration and `+0.2076` in risk while losing `-0.7455` in cost (83% of the net gap came from a single high-variance outlier `shh_10_N497.in` at `-0.1759`).

## 5. Build & Verification
- Readable source: `research/sources/solver_v33.cpp`
- Compact source: `versions/compact/v29.cpp` — **64,737 bytes, 131 lines, 64,868 CRLF bytes** (≤ 65,536 limit).
- Compiles with **0 warnings** under `-O3 -march=native -std=c++20 -Wall`, plus `-std=c++17` and `-std=c++23`.
- Passed ASan + UBSan on 6 instances (`ex1`, `cost/prec/rand/risk_060`, `shh_01_N335`).
- Default-time max wall: **4.761s** (< 5.0s); peak memory on `shh_10_N497.in`: **25.56 MB** (< 256 MB).
- Valid outputs: **100%** across all development, confirmation, and default-time runs.

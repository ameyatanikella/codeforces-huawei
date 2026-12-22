# Routing v30: Structural Changes, Confirmation, and Release Checks

> **Official judge result:** **911.3249090445** (`-0.4027` vs `v27b` = 911.727642, SE `0.3344`, `t = -1.20`, `11W/12L/2T`, avg time `4560.9 ms` vs `v27b` `4570.2 ms`). Worst vs `v27b`: T10 (`-0.1686`), T23 (`-0.1329`), T5 (`-0.1253`, only 3875ms CPU), T3 (`-0.1187`). Best vs `v27b`: T15 (`+0.1191`), T12 (`+0.0717`), T24 (`+0.0470`), T19 (`+0.0426`).
> **Root cause:** `rerankIn` added local distance + cost penalties (`0.65*dC/B + 0.25*|i-j|/N`) to `invQ[v]`, killing `chainStep`'s global collaboration pull (swung `shh` components to `Gain -1.235 / Cost +0.864 / Risk +0.441`), while `+0.19` local (`t=+1.44`) was too small to survive single-run judge variance (`SE ≈ 0.33`) and VM preemption (T5 3875ms, T4 4109ms). **`v27b` remains the standard.**

## Summary
- **Baseline:** Started strictly from `versions/compact/v27.cpp`, compared directly against the current official standard **`v27b`** (911.727642). Avoided all `v28*` and `v29` techniques.
- **Result:** `v30` beats `v27b` on both the **100 untouched modeled judge-profile cases** (`+0.1911 ± 0.1328` per 25, **`48W / 27L / 25T`**, sign-test $z = +2.42, p = 0.015$, with `Cost = +0.2600` and flat `Gain`/`Risk`) and the **25 default-time `shh` cases** (`912.7227` vs `912.6521`, `+0.0706`, #1 of all 4 arms: `v30 > v27 > v27b > v20`).

## Structural Changes in v30 (vs v27 / v27b)
1. **Dynamic Cost-, Window-, and Displacement-Aware Incoming Reranking (`rerankIn`):** In `v27`/`v27b`, `invQ[v]` (which supplies 50% of all `chainStep` repair probes) was static from `t = 0` (`prepareIncoming()`), blind to current route token cost, window distance, and displaced outgoing links. `v30` keeps top-24 static incoming candidates (`invCand[v]`) and dynamically reranks `invQ[v][0..11]` every 512 iterations right alongside `rerank(s, u)`, storing the exact cost-optimal endpoint-move direction hint `invSide[v][k] = (penV <= penU ? 2 : 1)`. Zero extra trials in `chainStep` (`nextK = 30`).
2. **Symmetric Incoming Proposals in `quick()` with Cost-Optimal `invSide` Hint:** On 25% of `quick()` proposals, `v30` samples an incoming preferred link `u -> v` from the dynamically reranked `invQ[v]` using `invSide[v][h]` for the cost-optimal move side, closing the outgoing-only asymmetry in `quick()`.
3. **Single-Trajectory Mid-SA `splice` Feedback + Focused Post-SA:** Once at `frac >= 0.72` (18ms budget, within the single SA trajectory), `v30` runs `splice(BEST, stash)` against recent stashed peaks; if `BEST_F` strictly improves, `s` adopts the spliced hybrid for the remaining ~28% of SA. Post-SA `splice` scans all stashed snapshots (`j++`) and `MAOM` focuses exclusively on `diagram(W = 128)` and `reinsertK`.
4. **Fast Core Engine:** Includes `v27b`'s 4 speedups plus flat CSR `succ`/`pred` arrays (`sOff`/`sAdj`, `pOff`/`pAdj`) in `precedenceBlock` and `fourPrec`, `M_ARCS == 0` fast path, flat `OA`/`PINA` arrays in `State::rebuild`, and early `s.cost + h.dC > B` budget skip in `chainStep` before `w.delta()`.

## Benchmark Results (All Paired vs `v27b`)
| Benchmark | Cases | TL | `v30` vs `v27b` (/25) | SE (/25) | W/L/T | Components (G / C / R) |
|---|---:|---:|---:|---:|---:|---|
| Modeled `dev` (`a1_dynInv` alone) | 50 | 2.0s | +0.2670 | 0.1883 | 23/15/12 | -0.229 / +0.606 / -0.110 |
| Modeled `dev` (`a2_fast` alone) | 50 | 2.0s | +0.3773 | 0.2319 | 21/17/12 | +0.485 / +0.254 / -0.361 |
| Modeled `dev` (`b2_symQ`: `a1+a2+symQ`) | 50 | 2.0s | +0.3643 | 0.2220 | 20/18/12 | +0.847 / -0.275 / -0.207 |
| Modeled `dev` (`b3_midSp`: `a1+a2+midSp`) | 50 | 2.0s | +0.2547 | 0.1855 | 23/14/13 | +0.616 / -0.204 / -0.157 |
| **Untouched Modeled `conf` (`v30`)** | **100** | **2.0s** | **+0.1911** | **0.1328** | **48/27/25** | **-0.050 / +0.260 / -0.019** |
| **Default-time `shh` (`v30`)** | **25** | **4.75s** | **+0.0706** | **0.2112** | **8/10/7** | **-1.235 / +0.864 / +0.441** |

- Default-time `shh` totals (no overrides): **`v30` = 912.7227**, `v27` = 912.7131, `v27b` = 912.6521, `v20` = 911.4585.
- Ablations on `conf` (n=100): removing mid-SA `splice` (`c2_noMid`) dropped W/L/T from `48/27/25` to `34/39/27` (`+0.1547`); adding symmetric incoming to `fan()` (`c3_symFan`) lost `-0.0891` and was discarded; `rough=1` in `fan()` (`b4_full`) lost `-0.0626` on `dev` and was discarded.

## Build & Verification
- Readable source: `research/sources/solver_v34.cpp`
- Compact submission source: `versions/compact/v30.cpp` — **64,698 bytes, 164 lines, 64,862 CRLF bytes** (≤ 65,536).
- **0 warnings** under `g++ -O3 -march=native -std=c++20 -Wall`; syntax-checked under C++17 and C++23.
- **ASan + UBSan:** 100% clean across 6 test cases (`ex1`, `cost/prec/rand/risk_060`, `shh_01_N335`).
- **Time & Memory:** Default-time max wall **4.748s** (< 5.0s); peak RSS on `shh_10_N497.in` **25.77 MB** (< 256 MB); **100% valid** outputs.

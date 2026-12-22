# Routing v31: Experiments, Confirmation, and Gate Decision

> **RECOMMENDATION: DO NOT SUBMIT `v31`. Keep `v27b` (911.727642) as the standing submission.**
> `v31` passed all correctness, sanitizer, size, time, and memory checks, and was slightly positive on 100 untouched modeled profiles (`+0.1265 ± 0.1232`, `40W/34L/26T`, balanced components), but did not clear the promotion gate (`≥ +0.40/25`, `t ≥ +2.5`) and scored `-0.0925 ± 0.1000` (`7W/11L/7T`) on default-time `shh`.

## What Was Tested on Top of `v27b` (50 Modeled Dev + 100 Untouched Modeled Conf)
| Variant | Mechanism | Suite (n) | Δ vs `v27b` (/25) | SE (/25) | W/L/T | Components (G / C / R) |
|---|---|---|---:|---:|---:|---|
| `g1_fast` | CSR `succ`/`pred` + flat arrays + unified `junction` + early budget skip | `dev` (50) | -0.1842 | 0.1968 | 16/21/13 | +0.870 / -0.859 / -0.195 |
| `g2_midSp` | `g1_fast` + mid-SA `splice` + focused post-SA | `dev` (50) | -0.1678 | 0.1753 | 17/19/14 | -0.159 / +0.111 / -0.120 |
| `g3_consDiag` | `g2_midSp` + `consensusDiagram` | `dev` (50) | -0.0030 | 0.1324 | 17/21/12 | -0.100 / -0.239 / +0.335 |
| `h1_progD` | Progressive LK depth ramp `0→2→4→7` + keep `chainStep` when `freeAll` | `dev` (50) | +0.1343 | 0.2107 | 22/16/12 | +0.723 / -0.229 / -0.359 |
| `h2_root2` | Root-only 2nd-best fallback branch in `chainStep` | `dev` (50) | +0.2043 | 0.2621 | 15/23/12 | +0.723 / +0.156 / -0.674 |
| `h3_gls` | Stagnation trust unlock (`prior=0` on stall) | `dev` (50) | +0.1206 | 0.2476 | 17/20/13 | +0.487 / -0.503 / +0.137 |
| `h4_consD` | Exact `v27b` SA + `consensusDiagram` + full-stash `splice` + focused `MAOM` | `dev` (50) | +0.1286 | 0.2025 | 19/19/12 | +0.661 / -0.079 / -0.453 |
| `k1_progCons` | `h1_progD` + `h4_consD` + regret-targeted `reinsertK` | `conf` (100) | +0.1244 | 0.1128 | 39/35/26 | +0.758 / -0.330 / -0.304 |
| `k2_plusFast` | `k1_progCons` + CSR/flat engine + early budget skip | `conf` (100) | +0.0811 | 0.1347 | 42/33/25 | +0.545 / -0.184 / -0.280 |
| **`v31` (`k3_postOnly`)** | **Exact `v27b` SA + `consensusDiagram` + full-stash `splice` + regret-targeted `reinsertK` + `diagram(W=128)`** | **`conf` (100)** | **+0.1265** | **0.1232** | **40/34/26** | **+0.009 / -0.114 / +0.232** |
| **`v31` (`bin/v31`)** | **Compact submission build (default 4.75s, no overrides)** | **`shh` (25)** | **-0.0925** | **0.1000** | **7/11/7** | **-0.839 / +0.117 / +0.629** |

## Build & Verification
- Readable: `research/sources/solver_v35.cpp`; Compact: `versions/compact/v31.cpp` (**64,735 bytes, 162 lines, 64,897 CRLF bytes** ≤ 65,536).
- **0 warnings** under `-O3 -march=native -std=c++20 -Wall`, C++17 & C++23 clean, ASan/UBSan clean, max wall **4.741s**, peak RSS **25.54 MB**, 100% valid outputs.

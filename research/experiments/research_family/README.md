# A local family for official tests 5/12/18/25, and the dense-precedence gate

The quarter-time judge probe (`../research_time`) found four tests that lose about 0.95% at quarter time but gained only +0.4–1.3% from V4 to V17. This folder searches `calib/gen_param.py` for a family with that signature, checks it against the official version history, and tests what it revealed.

## Finding

**V17 sends every instance with at least 3N precedence arcs down the V6-era path** (`shortlist = N<100 || arcs>=3*N ? 0 : …`, added in V7). That path has no shortlist, no soft windows and none of V10's link-history proposals. No dev instance has that many arcs: dev hard has 0 or 1 edge per agent and dev planted has none. So every change from V7 to V18 was screened only on the other path.

Removing the arc condition (`solver_v17_densegate_submit.cpp`, one expression) gains:

| Set | Instances × seeds | Mean change vs V17 | SE | Better / tied / worse |
|---|---:|---:|---:|---|
| `bench/tf` (matched family, 4N arcs) | 24 × 3 | **+0.371%** | 0.037 | 24 / 0 / 0 |
| 60 random dense families (3–16N arcs, N 150–500) | 60 × 2 | **+0.210%** | 0.059 | 32 / 22 / 6 (worst −0.033%) |

Instances with fewer than 3N arcs take exactly the same path as before, so dev hard and planted results don't change. On dense instances the gain is largest with wide windows (`win` 0.5–1.0: +0.6–0.8%), no planted path and uncorrelated risk. With very narrow windows it is close to zero.

## The matched family

1. **Random screen** (`search.py`, `rank.py`): 200 configurations × 2 instances at N 450. Each instance ran V4 at 1.8 s, V17 at 2.0 s and V17 at 0.5 s, the local equivalents of the official V4, V17 and probe runs. Ranked by distance to the target: progress 0.7%, drop 0.85%, level 28.5 points.
2. **Mutation round**: 200 two-knob mutations of the 20 closest.
3. **Confirmation** (`confirm.py`): the 10 closest on 10 fresh seeds each, N 430–475. Two configurations held: `2_121` (progress +0.49%, drop 0.85%, level 28.9) and `2_18` (+0.42%, 0.99%, 29.6). They differ only in `gexp` (3 vs 1).
4. **Fixed bench** `bench/tf` (manifest `bench/tf.manifest`): 12 instances of each, regenerable from the manifest:
   `edges=4 span=100 win=0.2 hnoise=2 rcorr=0 gscale=0.3 clus=0.5 plant=0.5 slack=1.35 bmode=1 otail=1.2 omu=6.5 omax=50000 pin=200 L0=2000 qmax=100`, `gexp` 3 or 1.

### Version history (`traj.py`, each version at its judge-equivalent local time)

Progress over V4, %:

| | V5 | V6 | V7 | V8 | V10 | V13 | V17 |
|---|---:|---:|---:|---:|---:|---:|---:|
| local tf | −0.04 | +0.39 | +0.35 | +0.37 | +0.40 | +0.32 | +0.34 |
| official tests 5/12/18/25 | −0.25 | +0.41 | +0.62 | +0.76 | +0.76 | +0.94 | +0.70 |
| local hard | +0.23 | +1.13 | +2.38 | +3.08 | +3.62 | +3.47 | +4.18 |
| official tests 10/14/17/23 | −0.29 | +0.73 | +1.44 | +2.64 | +4.12 | +4.53 | +4.68 |
| local planted | +0.62 | +2.16 | +6.95 | +6.89 | +7.53 | +7.34 | +7.75 |

The shape correlation is high for every family (+0.86 to +0.97), because they all rise. What tells them apart is **size and timing**. The target tests and tf both get most of their gain by V6 and almost nothing after, the point where the gate appeared. The leader tests and local hard keep gaining through V10.

### V17's response to time (seed 1)

| Family | Level | Quarter-time drop | 4× gain | Gain / drop |
|---|---:|---:|---:|---:|
| tf | 29.0 | 0.45% | 0.37% | 0.82 |
| hard | 40.1 | 0.62% | 0.35% | 0.56 |
| planted | 41.5 | 0.40% | 0.09% | 0.23 |

### Caveats

- **The drop is half the official value.** On the fixed bench tf drops 0.45%, against about 0.9% for the official targets and 0.85–0.99% in screening, which was likely inflated by picking the best of 10. The official leader tests also drop about twice as much as local hard (1.34% vs 0.62%). So relative to hard, the match holds: 0.73 locally, 0.67 officially.
- **Arc counts of the hidden tests are unknown.** That tests 5/12/18/25 are dense is an inference from the signature, not a measurement. If they are, the gate removal is worth about +0.24 to +0.42 points on those four tests (0.21–0.37% of 114.3). Any other dense hidden test gains too, and sparse tests are unchanged.

## Submission file

`solver_v17_densegate_submit.cpp`: V17 submit with `N<100||arcs>=3*N?0u` → `N<100?0u` (line 952, the only change).

| Check | Result |
|---|---|
| Size | 62,098 LF bytes, 2,236 lines, 64,334 with CRLF, headroom 1,202 |
| Windows code path | Compiles with `-fsyntax-only -DMOCK_WIN -fms-extensions -fdeclspec` |
| Release-timed smoke (`densegate_mockwin`) | 10 runs (tf, tests, dev hard and planted, examples): 0 invalid, CPU max 4.538 s, like V17 |

## Next

- **Tune the dense path.** Every constant on the shortlist path (shortlist size 12 vs 5, soft-window multiplier, temperature target) was fitted on sparse instances only. V18's chain-length operator is also gated to fewer than 3N arcs.
- **Add a dense family to the screening benches,** for example `bench/tf` plus a few of the strongest random dense configurations from `dense_nogate.csv`.

## Files

`search.py` (random and mutation screens), `rank.py` (distance to signature), `confirm.py` (fresh-seed re-measure), `traj.py` (version histories), `dense.py` (paired V17 vs variant on random dense families). Results: `round1.csv`, `round2.csv`, `confirm1.csv`, `traj/`, `gate_v17.csv`, `gate_nogate.csv`, `dense_nogate.csv`.

## Judge result (2026-12-13)

`solver_v17_densegate_submit.cpp` scored **908.5497**, the best official total so far. Its rows are in `official_results.csv` as `v17_densegate`.

- **Against V17's official 907.4861:** +1.06 points. Against the V15–V17 mean of 907.144: +1.41 (SE 0.44, z ≈ 3.2). Earlier repeat pairs differed by −0.68 to +0.34.
- **Targets 5/12/18/25:** all four rose: 5 +0.87%, 18 +0.68%, 25 +0.48%, 12 +0.46% (z +3.6, +2.9, +2.0, +1.9). That's +0.72 points, more than the +0.24–0.42 predicted from local +0.21–0.37%. Test 18 scored its best ever on only 1,875 ms of CPU.
- **The other 21 tests:** +0.68 points, mean z +0.37 (SE 0.22), so not significant as a group. Tests 17, 19 and 21 are above z = 2, and 21 is algorithm-flat and barely time-sensitive. Some of these may also be dense, but noise alone would give one or two such tests.
- **What's left:** 914 now needs +5.45 points.

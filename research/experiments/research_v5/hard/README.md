# Judge-like hard instances (2026-12-10, local Mac, not official)

Goal: local instances where v4 is still far from converged, so solver changes produce measurable
differences. tests3 and HoldoutA could not show this: on tests3 v4 gains only +0.074% from 1.5x time,
and two seeds often return the identical route.

## Files

| File | What |
|---|---|
| `hard_sweep.py` | Generates `calib/gen_param.py` instances from random or listed settings. Runs v0 at TL 0.65, v4 at TL 0.72 (seeds 1, 2) and v4 at TL 2.88 (4x). Records score level, v0->v4 gain, 4x gain, seed spread and identical routes |
| `sweep_r1.csv` | Round 1: 80 random settings over the full knob space, N=500, 1 instance each |
| `round2.cfg`, `sweep_r2.csv` | Round 2: 60 settings in the loose-structure region, N=500, 2 instances each |
| `hardset.manifest` | The 24 instances in `../../tests_hard/` (name, N, seed, knobs); regenerate with `gen_param.py` |
| `prog_old.csv`, `prog_new.csv` | v0, v2 (TL 0.65) and v3, v3.1, v3.3, v4 (TL 0.72), seeds 1-2, on tests_hard and tests3 |

## What makes instances hard (round 1, marginal means of the 4x gain)

- **Loose structure is hard; constraints make instances easy.** Mean 4x gain: `win` 0.02 → 0.06% vs
  `win` >= 0.15 → ~0.7%; `edges` 10 → 0.14% vs `edges` <= 0.5 → ~0.5%; `span` 25 → 0.14% vs
  `span` 0/100 → ~0.5%; `rcorr` 0.9 → 0.28% vs 0 → 0.51%; `omax` 50000 > 3000.
- **Clustered, sparse gains** (`clus` 0.5–0.8, `gexp` 3–8) and planted paths appear in the largest
  v0->v4 gaps.
- **Budget slack** mainly sets the score level. Round 2 used 1.05–2.2 to cover the official 25–47 band.
- Across round 1, 4x gain and v0->v4 gain correlate 0.61: instances that reward time also separate
  solver versions.

## The hard set (`tests_hard/`)

The 12 round-2 settings with the largest 4x gain (each instance >= +1.0%, level 25–47), each at N=500
and N=400 with fresh seeds (2001+i, 3001+i). 24 instances, 57 MB. Common traits: `edges` 0–1,
`win` 0.3–1.0, `rcorr` 0, `omax` 50000.

## Does it predict the judge? (TL 0.72-equivalent, 2 seeds, totals clustered by instance)

| Step | tests_hard | tests3 | Official |
|---|---:|---:|---:|
| v0 → v2 | +1.208% (23W/1L) | +0.416% | +1.208% |
| v2 → v3 | +2.135% (24/0) | +0.463% | +1.555% |
| v3 → v3.1 | −0.063% (12/12) | +0.052% | +0.597% |
| v3.1 → v3.3 | **+1.173%** (22/2) | −0.082% | +0.020% |
| v3.3 → v4 | +0.364% (20/4) | +0.107% | +0.151% |
| v0 → v4 | +4.90% | +0.96% | +3.57% |

- v3 → v3.1 was a speed-only change for the judge's slow `exp` and 64-bit division. The Mac does not
  have those slow paths, so neither local set can show it. It is excluded below.
- **tests3** has the right pattern (correlation 0.97 with official over the other four steps) but
  compresses every step about 3–4×.
- **tests_hard** has realistic magnitudes for the early steps but over-rewards v3.3's neighbourhood
  changes about 60× (correlation 0.77). So official instances are not mostly this loose structure.
- **Rough combined screen:** predicted official % ≈ `0.20 × hard% + 2.35 × tests3%`. Fitted: +1.22,
  +1.51, +0.04, +0.32 vs actual +1.21, +1.56, +0.02, +0.15. That is 4 points for 2 parameters, so treat
  it as a guide.

## How to use it

1. Screen ideas on **tests_hard** (2 seeds, TL 0.72). It is sensitive: SE ≈ 0.11–0.26% of total, with
   clear W/L counts, and v4 still gains ~2% from 4x time.
2. Require **no regression on tests3**. Its pattern matches the judge; a hard-only gain may be the
   v3.3-style over-reward.
3. Estimate the official effect with the combined screen. Then confirm on fresh instances and seeds,
   then on the judge.

## Fingerprint search for official #10 / #23 (2026-12-10)

Target (official, % change per step): #10 v0→v2 +5.2, v2→v3 +8.3, v3→v5 +2.4, level 35.1;
#23 +6.0, +5.4, +1.3, level 33.8. Budgets are judge-equivalent per version (v0/v2 0.65 s, v3 0.72 s,
v5 1.2 s; see HANDOFF "Second correction").

- `fp_sweep.py`: random/listed settings → v0/v2/v3/v5 fingerprint CSV. `fp_evolve.py`: mutate the closest.
- `fp_r1.csv`: 120 random settings. v2→v3 90th percentile only +2.2%, max +4.5%; closest distance 7.1.
- `fp_g1..g3.csv`: 3 generations × 40 settings × 2 seeds. Generation 3 reached distance 3.4.
- **Best match `g3_003`**: v0→v2 +6.2, v2→v3 +5.9 (seeds 6.3 / 5.4), v3→v5 +1.5, level 37.9.
  Knobs: `edges=0 win=1.0 L0=200000 plant=0.9 clus=0.9 ncl=20 gexp=1 rcorr=0 rmax=1 pin=10000
  pout=200 pinlog=1 omu=5 omax=3000 chain=8 slack=1.213`. Common to all top matches: no or few
  precedence edges, full-width windows, large L0, **a planted high-gain path (`plant=0.9`)**, rcorr 0.
- `fpset.manifest` → `tests_fp/` (24 instances: families fa..fd = g3_003, g3_028, g3_009, g3_021, 6 seeds each).
- Out-of-sample check (`fp_val.csv`, steps not used in the fit): tests_fp v3.1→v3.3 +0.95%, v3.3→v4 +0.61%,
  v4→v5 +0.61%; official #10 −0.63 / +0.29 / +0.49, #23 −0.21 / +0.44 / −0.88. Within ~0.5% (two-test
  judge noise) except the v3.3 step. Partial validation.
- **v5 headroom on tests_fp from 1.2 s** (`fp_head.csv`): 4× +1.41%, 16× +2.84% (per instance +0.7..+5.5%).
  Larger than tests_hard's, but only a few official tests are this kind.

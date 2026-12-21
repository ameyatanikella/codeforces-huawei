---
name: routing-time-probe
description: Quarter-time V17 judge probe (2026-12-13) — drop 5.11±0.44 pts → 4× search worth only ≈ +1.9; tests 5/12/18/25 time-sensitive but algorithm-insensitive; superseded as final by the dense-gate submission (908.5497)
metadata:
  node_type: memory
  type: project
  originSessionId: 0bbbda1e-6dcb-4c22-bef1-d9ead64aa04f
  modified: 2026-12-13T08:26:01.306Z
---

routing/research_time/: solver_v17_quarter_submit.cpp = V17 with TL default "4.55" → "1.1375". The user submitted it on 2026-12-13. Its rows are in routing/official_results.csv as v17_quarter. The user then submitted the dense-gate fix (see [[routing-dense-gate]]), which replaced the probe as the final submission; the restore file is no longer needed unless a later submission regresses.

Result: 902.037 vs full-time mean 907.144 (V15–V17) → drop 5.11 ± 0.44 points (0.56%), inside the local prediction 3.1–5.9. Normalized for five judge-starved tests (4, 12, 13, 14, 24 got 546–953 ms) it is 4.80. Local gain(4×)/drop(¼) = 0.38, so 4× more search ≈ +1.8–1.95 points (≈ 909.4). 914 would have needed a drop of ≈ 17, so search speed or length cannot reach it.

Per test: the drop correlates +0.63 with the v4→v17 gain. Saturated: 7, 13, 20, 21, 22, 24 (16 is noise). Exceptions: tests 5, 18, 25 (and 12), N ≈ 434–478, scores 27–30, are highly time-sensitive (≈ 0.95% per 2 halvings) but moved only +0.4–1.3% over 13 versions. This suggests a family the local hard/fp benches miss. The per-input drop–gain link is weak locally (corr −0.03/+0.14), so treat per-test reads as screens.

**Why:** first judge-side measurement of search headroom. **How to apply:** don't pitch speedups for 914; tests 5/12/18/25 are reproduced by research_family bench/tf; see [[routing-dense-gate]]. Related: [[routing-914-ceiling]], [[routing-lagrangian-bound]], [[routing-judge-budget]].

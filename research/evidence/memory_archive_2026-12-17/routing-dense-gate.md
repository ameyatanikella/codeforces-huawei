---
name: routing-dense-gate
description: "V17 sent ≥3N-arc instances down the V6-era path; gate removal gave official 908.5497 (new best, +1.06); dev benches have no dense instances; dense-path retuning flat (2026-12-13)"
metadata:
  node_type: memory
  type: project
  originSessionId: 0bbbda1e-6dcb-4c22-bef1-d9ead64aa04f
  modified: 2026-12-13T08:58:36.206Z
---

Found 2026-12-13 (routing/research_family) while reproducing official tests 5/12/18/25 (time-sensitive, algorithm-flat). The matching family `bench/tf` has 4N precedence arcs. V17's `shortlist = N<100||arcs>=3*N ? 0 : …` (added in V7) sends such instances down the V6 path. Dev hard has 0–1 edges per agent and planted has 0, so every change from V7 to V18 (incl. V10 link history, V18 operator) was screened only on sparse instances.

Removing the arc condition: +0.371% on tf (24/24, SE 0.037) and +0.210% on 60 random dense families (worst −0.03%). Sparse instances are unchanged by construction. Submit file research_family/solver_v17_densegate_submit.cpp is verified (size, Windows syntax, release timer 4.538 s). Submitted 2026-12-13 (official_results.csv version v17_densegate): **908.5497, new best**, +1.06 over V17's 907.4861 and +1.41 over the V15–17 mean (SE 0.44, z ≈ 3.2). Targets 5/12/18/25 all rose 0.46–0.87% (+0.72 points, mean z +2.6; prediction was +0.24–0.42). The other 21 tests: +0.68 points, mean z +0.37 (not significant); z > 2 on 17, 19, 21. 914 now needs +5.45.

Follow-up tuning (research_dense, 2026-12-13): every dense-path setting is flat within ±0.04% (shortlist size, window strength, price, history, temperature, decay, soft-window schedule, V18 operator −0.027%). Soft windows carry the whole gain (off: −0.52%). Best is 65% directed draws (≈ +0.02%, too small to submit alone). N<100 instances are saturated (4× time changes nothing).

**Why:** first structural blind spot in the dev benches; its tuning is exhausted. **How to apply:** don't re-screen dense-path constants; include a dense family in future screens; next lever is the shadow set (one matched family per hidden test). Related: [[routing-time-probe]], [[routing-914-ceiling]], [[routing-noise-discipline]].

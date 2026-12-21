---
name: routing-judge-budget
description: Judge-equivalent local time limit for the Codeforces 2291A routing solver is TL≈2.0 s (not 1.2) since V12's CPU timer
metadata:
  type: project
---
Measured 2026-12-12 with Custom Invocation probes (G++20): the judge runs V11's main anneal at 10.0M iterations per CPU second vs 22M on the local M5 Mac (2.2×). Judge "Used" time = process CPU; the process gets ~82% of wall time. V12 stops at 4.55 s process CPU (GetProcessTimes), so local TL ≈ 2.0 s matches the judge; V10/V11 (4.55 s wall stop, ~3.9-4.2 s CPU) ≈ 1.8 s. Earlier screens used 1.2 s (from an old 3.2× estimate).

**Why:** schedule-dependent arms tuned at the wrong budget may not transfer. **How to apply:** run screens at ROUTE_TL=2.0 and confirm on a holdout set; see [[routing-noise-discipline]] and [[routing-v9-dead-ends]].

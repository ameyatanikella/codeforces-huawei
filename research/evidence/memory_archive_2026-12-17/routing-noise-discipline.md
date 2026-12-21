---
name: routing-noise-discipline
description: Routing solver local screens - never run other CPU jobs during a bench; identical-behaviour controls swing up to ±0.06%
metadata:
  node_type: memory
  type: feedback
  originSessionId: ec59826e-109f-4729-8db0-b3a74b422b0a
  modified: 2026-12-12T09:27:50.603Z
---

When benchmarking the routing solver locally (5 workers, TL 1.2 s), do not run ad-hoc solver tests or builds at the same time. In V9 screen s1 that starved runs and produced single scores 7-50% below median. At TL 2.0 s on 48 instances x 2-3 seeds, an identical binary vs V11 still reached +0.07% (t=+2.07): score arms against the per-instance mean of 2-3 identical controls (research_v11/pooled.py) and replicate on fresh instances (gen_sets.py with a new offset) before believing anything under ~0.1%.

**Why:** wall-clock time limits make scores depend on CPU availability; contention fakes regressions. **How to apply:** wait for the bench to finish before any other run; always include an identical-behaviour control arm to read the noise floor. Related: [[routing-v9-dead-ends]].

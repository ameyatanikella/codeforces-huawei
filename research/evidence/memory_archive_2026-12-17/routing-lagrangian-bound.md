---
name: routing-lagrangian-bound
description: "Window-aware Lagrangian upper bound (routing/research_bound, 2026-12-13) — hard 5.4% / planted 1.9% above V17; can't settle 914; Hall intervals, subtour cuts and Volume algorithm don't help"
metadata:
  node_type: memory
  type: project
  originSessionId: 0bbbda1e-6dcb-4c22-bef1-d9ead64aa04f
  modified: 2026-12-13T08:03:11.841Z
---

Built 2026-12-13 at the user's request (routing/research_bound/README.md, lbound.cpp). Layered position-path relaxation with per-agent multipliers, 2-cycle exclusion, a new position-dependent cost lower bound (inversion counting, 50/50 split), tangent for log(Q+G), budget multiplier. Exhaustively verified on 600 tiny instances.

Bound above V17's best route (median, range): hard 5.4% (2.3–10.0%), planted 1.9% (0.75–3.2%); the old V15 separate bound was 17.1% / 4.8%. V17 32 s vs normal time: +0.24% / +0.20%. So true headroom lies in [0.2%, bound]; 0.72% (914) is not ruled out. Only fd_2, fb_0, fb_5 are certified within ~1%.

Dead ends: more iterations, loop-based subtour cuts (plain subgradient or Volume algorithm), other cost splits (theta/eta) — all within ±0.1% or worse. Hall-interval window tightening removes only 0.023% of window width on hard → don't add to the solver (this was idea 5 of the math-subfields list).

**Why:** saves rebuilding these relaxations. **How to apply:** a tighter bound needs an offline LP with ordering variables (y_ab + 3-cycle cuts); on hard, about half the gap is the cost bound. Related: [[routing-914-ceiling]], [[routing-v16-screens]].

---
name: routing-state-2026-12-16
description: User chose v36d on GNU G++20 as the final submission (2026-12-16); it is the reference and control arm
metadata:
  node_type: memory
  type: project
  originSessionId: ecd0b574-5988-4b28-ac34-00e41f3fd7aa
  modified: 2026-12-16T22:09:23.407Z
---

On 2026-12-16 the user chose **v36d on GNU G++20** as the final submission (judge 912.7236; its G++23 run 912.0719). AGENTS.md now records this. `instructions.md` (v27/v27b standard) and the lower half of `stats.md` (v27b baseline) are still stale.

- v37/v37b/v37c average +0.06..+0.11 vs v36d across both compilers, every interval spans zero; not chosen.
- A local wall-time timeout for v37 (5.007 s) happened while several benchmark pipelines ran at once; judge maximum is about 4.77 s.

**Why:** a session reading old docs would target v20/v27b and compare against the wrong control.
**How to apply:** use v36d as the control arm and base for v38. Never remind the user what to submit ([[no-submission-reminders]]). See [[routing-noise-discipline]], [[routing-judge-budget]].

---
name: routing-914-ceiling
description: V15 with 16x/64x judge-equivalent time gains only +0.35%/+0.41% locally; 914 (+0.76% over 907.14) is out of reach by more search
metadata:
  node_type: memory
  type: project
  originSessionId: ddcff1c7-c88b-42f8-827c-bccb5d5eed23
  modified: 2026-12-13T02:37:36.745Z
---

Measured 2026-12-12 (routing/research_v16/README.md): V15 (official 907.14, best with V13 repeat 907.12) at TL 2 s vs 32 s vs 128 s on 8 dev instances (4 hard, 4 fp): +0.35% at 16x, +0.41% at 64x. Via official ≈ 0.7-1.0 × mean(hard, fp) that projects to ≈ 910-911 even with 64x compute; 914 needs +0.76%. V15 beats the planted path in fp instances by 2-5%. Dev set generator offset is 7770001 (`gen_sets.py dev 7770001`); research_v16/genx.py exposes the hidden planted order.

The user then chose a from-scratch rewrite; an EAX-style genetic search (research_v16/ga/) failed its gate the same day: 93-98% of children broke windows/precedence, only ~2% of valid children beat their parent, and splitting time across the population cost 0.4-3.7% vs V15. Population/crossover rewrites are a dead end here.

**Why:** the user keeps asking for 914; prior sessions (V9-V15) and this one found no mechanism near that size. **How to apply:** don't promise 914; any proposal must plausibly beat 64x V15 time. The judge probe (2026-12-13) confirms it on the hidden tests: 4x search ≈ +1.9 points. Best official is now 908.5497 (dense gate, [[routing-dense-gate]]); 914 needs +5.45. Related: [[routing-v9-dead-ends]], [[routing-judge-budget]], [[routing-noise-discipline]], [[routing-lagrangian-bound]], [[routing-time-probe]].

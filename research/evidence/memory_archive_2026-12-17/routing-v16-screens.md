---
name: routing-v16-screens
description: V16 annealer-constant screens (cooling, targets, regret, early cost weight) are dead or family-split; V16 = V15 + exact window speedup; minifier UDL hazard
metadata:
  type: project
---

2026-12-12, routing/research_v16/README.md "V16" section. Pooled vs identical v15+v16c controls at TL 2.0 over hard/fp/mixed/varied (up to 194 instances): no constant change wins on all four families. Slower main cooling (K_DECS 0.06-0.08, with or without a late quench) gives hard +0.11-0.15% but fp −0.05%, mixed −0.05-0.12%; post-hoc gates (window width, gain sparsity, snapshot agreement) recover ≤ +0.05%. K_TGT, K_GLIM, K_INQ (incoming regret), K_SL12, K_EXTRA are dead. Shipped solver_v16 = V15 + exact WindowPenalty speedup (+1-9% iterations, routes identical under FAKE_CLOCK), expected ≈ +0.01%.

Minifier hazard: removing the space in `extern "C" __declspec` makes `"C"__declspec` a user-defined literal — compile error only on Windows; the local asm diff can't see it. research_v16/minify.py treats quotes as word chars; syntax-check the `_WIN32` block (`#ifdef _WIN32`→`#if 1`, `clang++ -fsyntax-only -DMOCK_WIN -fms-extensions -fdeclspec`).

**Why:** saves re-screening these knobs and catches a Windows-only build break. **How to apply:** a family-split arm needs a gate validated on fresh data before shipping. Related: [[routing-914-ceiling]], [[routing-noise-discipline]], [[routing-judge-budget]].

Judge cache probe (calib/probe_mem.cpp, run by the user 2026-12-12): judge is 1.87× slower than M5 on in-cache tables and ≈2.4× on V15's 977 KB SR table; cache edge between 256 and 512 KB. A u16 SR would save only ~3-5% solver time (≈ +0.01% score) and can't hold gain+risk exactly — don't build it.

Official V16 (2026-12-12): 906.81 vs V15 907.14 — noise (V13-V16 totals sd 0.19). Rows are in routing/official_results.csv as v16. Short CPU times (~2.7-2.9 s) on single tests are the judge-load wall cap, seen before in V13/V14 — not a bug.

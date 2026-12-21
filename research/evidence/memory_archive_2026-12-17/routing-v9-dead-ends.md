---
name: routing-v9-dead-ends
description: "Routing solver V9 (2026-12-12) - ejection chains, ALNS segment rebuild, beam seeds all neutral vs V8; post-anneal phases add ~nothing"
metadata:
  node_type: memory
  type: project
  originSessionId: ec59826e-109f-4729-8db0-b3a74b422b0a
  modified: 2026-12-12T09:51:21.648Z
---

For the Codeforces 2291A routing solver (routing/), V9 experiments on 2026-12-12 found no gain over V8 (official 900.14). Details and data in routing/research_v9/README.md.

- Ejection chains, adaptive LNS (segment destroy + beam repair) and cost-aware beam-search seeds were each within ±0.06% of V8 (97 instances × 2 seeds, SE ≈0.03%), whether run after annealing or inside it with Metropolis acceptance.
- Post-anneal phases (exchange, reheat, crossover, DP operators) add ≤0.0006 in F; improve-only operators never win after V8's anneal.
- V8 with 4× time gains only +0.33% locally (hard +0.54%); 16× time: hard +0.97%, fp +0.69%, varied +0.48%. Pure search-efficiency changes cannot reach +1.54% (914).
- V10 (same day, user chose 'annealing moves'): wall-hop rotation, soft windows for all N, reachability-filtered targets, directed swap, window cap 16/32, longer relaxed phase - all within ±0.05% of V8. Diagnosis: ~99% of improving rotations are infeasible (windows/precedence), but repairing them did not help.

- V9 release (my speed-only version): official 900.6424 (+0.50 vs V8), as the time-scaling curve predicted (+13% iterations ≈ 0.18 doublings × 0.25%/doubling).
- The official V10 was built elsewhere (routing/solver_v10.cpp, routing_v10_evidence.zip) and scored 906.1707 (+5.53 vs V9). It keeps a rolling history of 16 snapshots of each agent's directed successor and spends a quarter of directed proposals on remembered links, on shortlist instances only. Directed share rises 73%→85% and the acceptance target 0.8→1.2. Locally +0.28% all, +0.55% hard, +0.52% fp; the history accounted for nearly all of it. Lesson: change where proposals point using the search's own history (edge-frequency candidates, LKH-style), not their feasibility or the loop's speed. The time-scaling curve caps speedups of the same search, not changes to the proposal distribution.
- V11 (built elsewhere) official 906.0370 (−0.13 vs V10). My V11 screens (routing/research_v11/README.md): history knobs, link-frequency rerank, weighted agents, IPT, longer anneal all within ±0.07%; freezing agreed links −0.33%; best-of-placements −0.3 to −0.96% (iterations matter more than choice). Independent runs share 40-65% links but common-interval crossover finds 1-3 segments: recombination has no power. Calibration: official ≈ 0.7-1.0 × mean(local hard, fp).
- Judge probe (G++20): Used time = process CPU; process gets ~82% of wall; O3 pragma no gain. V12 (routing/solver_v12_submit.cpp) = V11 + GetProcessTimes CPU budget (4.55 CPU / 5.8 wall cap) on _WIN32 only; timer probes passed on the judge (4.47 s Used unloaded; 5.76 s wall with 3.78 s Used not killed). V12 official 905.8267 (−0.21 vs V11, noise); avg Used 4470 ms, no TLE; test 20 dropped to 29.2612, mock with 15.6 ms counter shows no small-instance bug.

- V13 (routing/solver_v13_submit.cpp) official 906.7276 = best (+0.90 vs V12, +0.56 vs V10). Afterwards rejected with data: multilevel chain merging (cost/global-order share of the 16x gap ≈ 0), restricted-DD segment rebuild (V9 beam repair neutral; long-run moves span 100-350 positions), per-family regret share/fraction (all within control noise). Candidate lists are not the bottleneck. Built 2026-12-12: V12 + regret-targeted proposals. A quarter of directed draws start at one of the 10% of agents whose outgoing link value (S/(Q+G) - 0.002R) falls furthest below their best candidate; list refreshed every 16384 iterations. Found by decomposing the 16x-time gap: risk E was 60% of it, and the worst 10% of links held half. Vs pooled controls at 2.0 s: fp +0.07/+0.11/+0.14/+0.13/+0.14% on 5 independent sets (t 2.9-4.2), hard about 0 (+0.09/-0.04/-0.07/+0.02/+0.01), mixed/varied about 0; costs ~6% iterations. User-linked LLM-routing and matrix papers had nothing applicable; the LOP fast-delta trick was already in the solver.

**Why:** prevents re-running these screens. **How to apply:** don't re-propose these as the next version's idea; anything new must be worth more than 16× V8's time to reach 914; check [[routing-noise-discipline]] before screening.

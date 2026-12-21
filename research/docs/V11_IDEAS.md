# V11 ideas from arXiv (2026-12-12)

Base: `solver_v10.cpp` (official 906.1707). Gap to 914: +0.86%.
V10's gain came from a rolling history of directed successor links (16 snapshots, 25% of directed draws, shortlist instances only).
Already tried, skip: ejection chains, ALNS, beam seeds, wall-hop and other feasibility repairs, faster loop (V9);
thermal cycling, staged acceptance targets, circle chord penalty, IPT copying (+0.18% alone), Hungarian dual prices, touched-vertex stack (V10 screens).

Ranked by expected value for effort.

## 1. Rank the greedy candidates by link frequency, with a bandit choosing the weight
Source: MABB-LKH, arXiv 2501.04072 (Eq. 2-7).
- Paper: b_ij = (times edge seen in local optima) / trials; candidate score = w·α' + (1−w)·(1−b_ij)·d', both min-max normalised.
  The weight decays (γ = 0.998 per trial). A 5-arm UCB bandit (c = 20, step 0.06) picks w; reward is the trial's gain relative to the bound.
- V10 keeps two separate sources: 25% of draws sample a snapshot, 75% use the static greedy list. Instead, re-sort each agent's greedy
  list every snapshot by cost·(1 − b), with b = count/16 from `recent`. The 75% of draws then use the history too.
- A bandit over {history share, w} per instance replaces V10's fixed 25%/85%/1.2. Reward: F gain per 131,072-proposal block.
- Results: pr1002 went from 8/10 to 10/10 optimal runs at a third of the time; u1060 from 5/10 to 9/10. Two regressions (gr666, rl5915).

## 2. Freeze the backbone, anneal the bubbles
Source: interacting replicas / replica inference, arXiv 1406.7282 (R = 20-24); pseudo-backbone contraction is cited in arXiv 2504.19608.
- Paper: nodes whose links agree across all replicas form a fixed backbone; only the differing "bubbles" are re-optimised.
- In V10: after about 0.5 TL, treat links present in all 16 snapshots as glued. Proposals then cut only at unglued boundaries,
  and a glued run moves as a block. The effective N shrinks, so iterations go to the uncertain parts of the route.
- Risk: the 16 snapshots come from one chain, so "agreement" partly means "never moved". Unfreeze when a bubble stalls,
  or require the link to survive the reheat as well.

## 3. Best-of-2^q recombination of two parents (GAPX / perfect edge-transmitting crossover)
Sources: arXiv 2005.01113 (cycle crossover on adjacency = first steps of asymmetric EAX); GAPX (Tinós, Whitley, Ochoa 2014).
- Take the union of the two parents' directed links and drop the links they share; the connected components can each be taken from either
  parent independently. Evaluate each component once and pick the best side per component: the best of 2^q children in linear time.
- Parents: the best route vs the history snapshot most different from it (free), or two half-length anneals (costs about
  0.25% per halving on hard, so it must win more than that).
- Precedence and windows couple components; check each choice with the existing feasibility code and fall back to the parent if it fails.
- This generalises V8's commonIntervalCrossover, which copies intervals but does not choose per component.

## 4. Adaptive proposal mix (bandit over operators)
Source: Balans, arXiv 2412.14382 (Thompson/softmax over destroy-repair arms, SA acceptance beat hill climbing).
- Per instance, learn the shares of history / greedy / random / rotation / swap proposals from accepted-improvement rates per block.
  V10's mix is fixed and its own screen found the last three variants indistinguishable, so per-instance adaptation may pick up the difference.

## 5. Path relinking among elite snapshots
Source: I-PRP, arXiv 2611.33766 (top-K elites, relink best → each, polish every intermediate state; never worse than polishing the best).
- In V10: relink the best route toward the top few history snapshots, with one-move descent at each step.
- Our earlier logs show post-anneal phases add ≤0.0006 in F, so expect little unless the snapshots sit in different basins. Low priority.

## 6. Balas-Simonetti DP with precedence
Source: arXiv 2107.05189 (BS(k): no node moves more than k positions; precedence rules forbid transitions in the DP; O(k²2^(k−2)n)).
- Position windows fit naturally, because displacement is bounded. But in HGS removing BS cost only 0.395% → 0.416% (p = 0.05), and V8 already
  has DP operators (frontierSearch etc.). Lowest priority.

## Screening rules
Same bench as V10's README (122 instances × 2 seeds, TL 1.2), plus a control arm; nothing else running during screens.
Weight hard + fp: on the judge V10 gained about twice its local all-instance figure, so the hidden tests look like those suites.

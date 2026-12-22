# Published Winners Mostly Confirm V15's Design

The contests most like Codeforces 2291A and the best academic methods for its nearest textbook problems converge on one recipe. That recipe is simulated annealing or iterated local search over block moves that keep each block's direction, with O(1) segment-concatenation scoring, proposals steered by memory or regret, moves that keep hard constraints feasible plus a variable penalty on soft ones, and small exact DP neighbourhoods. The contests include AtCoder's King's Tour, Food Delivery and Lucky Words, TopCoder's CrossStitch, Codeforces' VeeRoute Marathon, the Kaggle Santa TSPs, ROADEF 2005 car sequencing and DIMACS 2021 VRPTW. The textbook problems are the sequential ordering problem (SOP), the TSP with time windows (TSPTW), the minimum latency problem (MLP) and single-machine scheduling with sequence-dependent setups. **V15 already contains every piece of that recipe.** Its main loop is the published SOP state of the art, SOP-3-exchange with simulated-annealing acceptance and pheromone-like link memory, under another name. The large published jumps each come from a change of search paradigm that only pays in a particular regime. Examples are tree search with (visited set, last node) dominance on dense-precedence SOP, exact labelling on tight-window TSPTW, a structured DP in AHC062, and GA-EAX run for days in Santa 2022. Our own measurements place the instances with headroom outside those regimes: in this problem, loose structure is what is hard. The notes identify twenty technique families. Every one is already in V15 or has been measured at or below noise. Five narrow untested variants remain. **None has an expected value above the +0.1% detection threshold.** The best of them is gating the slower-cooling arm by a convergence signal, worth about +0.02–0.04% by my estimate. One other, wide beam search with dominance, has a plausible but improbable tail above the threshold, and an hour-long diagnostic can confirm or kill it. Neither literature nor contest practice offers a route to the +0.76% that 914 needs.

A note on sources: the research deliberately avoided 2291A's own discussions. Codeforces blog threads returned HTTP 403, so details from them are search-snippet level and marked as such. Solver-history claims cite the project's own research logs.

## Fourteen look-alike contests, and annealing won nearly all of them

No surveyed contest combines all of 2291A's features: asymmetric consecutive-pair gains, a rank-one ordering cost, a precedence DAG, per-agent position windows and a budget. Each one shares one or two of them. The closest are below.

| Contest | Structure shared with 2291A | What the top entries did |
|---|---|---|
| AtCoder AHC062 King's Tour (2026) | Hamiltonian path maximising Σk·A, which is exactly a rank-one ordering cost under a hard adjacency rule ([statement](https://atcoder.jp/contests/ahc062/tasks/ahc062_a)) | A 4-row strip DP construction reached about 47.8B, 3rd at the time. Swap and 2-opt SA pipelines stalled near 40–41B, and SA on top of the DP added little ([dokukuma](https://dokukuma.hatenablog.com/entry/2026/04/02/123616); [kaede2020](https://kaede2020.hatenablog.com/entry/2026/03/15/221001)) |
| AHC006 Food Delivery (2021) | Pickup-before-delivery precedence on a route | "SA plus greedy" at 2nd ([noimi](https://twitter.com/noimi_kyopro/status/1459838753967513610)). Insertion SA that keeps precedence by construction at 13th ([threecourse](https://threecourse.hatenablog.com/entry/2021/11/17/234223)) |
| AHC028 Lucky Words (2024) | Asymmetric pairwise transition costs over an order | SA over word order with swaps, block cut-and-swap and affinity-guided insertion; DP for the key path given the order ([Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku); [terry_u16](https://speakerdeck.com/terryu16/ahc028jie-shuo)) |
| AHC059 Stack to Match Pairs (2026) | Sequencing with precedence-like feasibility | Feasible ruin-and-recreate of about 15 operations with exact best insertion. Record-to-record travel (RRT) lifted the score from 2,300,629 to 2,301,784, from 2nd- to 1st-place equivalent ([editorial](https://atcoder.jp/contests/ahc059/editorial/15052)) |
| AHC055 Weakpoint (2025) | Asymmetric pairwise effects plus availability precedence | About 40M SA iterations with feasible-only moves plus score-neutral order swaps ([editorial](https://atcoder.jp/contests/ahc055/editorial/14266)) |
| HTTF 2022 qual, Project Leader | Precedence DAG | Soft critical path via logsumexp, hill climbing in deterministic sweeps, incremental re-evaluation in topological order ([contramundum](https://qiita.com/contramundum/items/52609b5a4c943bc6a275)) |
| TopCoder MM93 CrossStitch | TSP path | "All the solutions from the Top-10 use" SA, with neighbour-list 2-opt, an exact DP on a fixed order, and plain path length annealed as a surrogate ([TopCoder](https://www.topcoder.com/blog/final-results-marathon-match-93)) |
| Codeforces VeeRoute Marathon (2016) | Routing with time feasibility | Psyho (1st): SA-style search with seven move types and time-slot tables. mugurelionut: a time-expanded network (snippet-level, [CF 43797](https://codeforces.com/blog/entry/43797)) |
| 45th ICPC WF Huawei Challenge (2022) | DAG task scheduling | Greedy list scheduling; hill climbing over (order, machine, disk) decoded by a scheduler (snippet-level, [CF 107590](https://codeforces.com/blog/entry/107590)) |
| Hash Code 2019 slideshow | Order maximising consecutive-pair scores | Greedy next-best transition with an inverted index ([write-up](https://medium.com/@danieleratti/how-we-placed-1st-in-italy-and-22nd-in-the-world-google-hashcode-2019-e59e52232b4e)) |
| Kaggle Santa 2018 Prime Paths | TSP plus a position-dependent penalty | LKH tour, then custom penalty-aware k-opt (K = 8), merging of good tours, and a penalty lowered first and then raised ([Akiba](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution); [Boža, snippet](https://www.kaggle.com/c/traveling-santa-2018-prime-paths/discussion/77250)) |
| Kaggle Santa 2022 | TSP with path-dependent feasibility | GA-EAX with penalised violations over hours to days; GPX2 children "mostly" broke the constraints ([write-ups](https://huggingface.co/datasets/Abirate/min_write_ups)) |
| ROADEF 2005 car sequencing | Permutation with window-local constraints | Very fast first-improvement search that accepts equal-cost moves, up to 20M moves per minute. It beat the same authors' ILP large-neighbourhood search ([Estellon et al.](https://pageperso.lis-lab.fr/karim.nouioua/download/ejor2008.pdf)) |
| DIMACS 2021 VRPTW | Time windows | HGS "Router": time-warp penalties steered to 15–25% feasible, O(1) concatenation, granular neighbourhoods ([Kool et al.](https://wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf)) |

The pattern is lopsided. ALE-Bench labels every AtCoder routing problem as won by SA, sometimes plus DP, and none by beam search ([ALE-Bench](https://arxiv.org/html/2506.09050)). Shun_PI counts **SA as the top method in 9 of 16** short AtCoder contests up to May 2024. He also gives a test: if more than 99% of a solution stays optimal after a move, SA is nearly certainly right ([Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)). One of our rotations rewires three of roughly 500 links, so 2291A passes that test easily. Psyho's widely cited advice is that plain SA with fast incremental evaluation almost always beats GA, tabu and ACO ([thread](https://threadreaderapp.com/thread/1605570944537280512.html)). Hard precedence was handled in feasible space in every AtCoder write-up found (AHC006, AHC055, AHC059, HTTF 2022). Penalties appear only for soft constraints and for time windows in the Kaggle and DIMACS entries.

The exceptions do not transfer, for specific reasons.

**AHC062.** Its DP construction beat SA by about 17–19% because swap and 2-opt could not restructure a king-adjacency path. In 2291A the ordering-cost share of the 16×-time gap is about zero on hard instances ([V11–V13 log](/Users/ameya/Downloads/files/routing/research_v11/README.md)). Beam-search seeds that started far better were forgotten by the anneal ([V9 log](/Users/ameya/Downloads/files/routing/research_v9/README.md)).

**AHC059.** Its ruin-and-recreate was the closest analogue to something we already ran. Our version (v5) tied with plain search given the same extra time, because **72% of 3–25-agent ruins failed to fit back into the position windows** ([prototype](/Users/ameya/Downloads/files/routing/research_v5/rr/README.md)).

**Santa 2022.** GA-EAX paid off only after days of compute on 66k nodes. nagiss attributes GA's Kaggle wins to runtimes of months and judges SA or beam search dominant at AtCoder time scales ([nagiss](https://speakerdeck.com/nagiss/santatoahctoyi-chuan-de-arugorizumu)).

**ROADEF 2005.** An exact ILP neighbourhood lost to raw local-search speed.

The effect sizes in these contests also calibrate expectations. **Santa 2018's 1st and 2nd places differed by about 0.013%.** Their scores were 1,513,747 and about 1,513,952 ([competitor repo](https://github.com/miwu24/-Kaggle-Traveling-Santa-2018---Prime-Paths); [Boža, snippet](https://www.kaggle.com/c/traveling-santa-2018-prime-paths/discussion/77250)). RRT's 1st-place swing in AHC059 was 0.05%. Optuna tuning of LKH in Santa 2018 moved the plain tour by about 0.005% ([Akiba](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)). Even in a winning AtCoder solution, 8× the time limit bought only +0.59% ([Psyho AHC017](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/ahc017/approach.md)). A +0.76% gain over a mature solver is large by these standards. Where contests produced gaps that big, they came from problem-specific structure, such as AHC062's strips and Santa 2023's commutator macros, not from generic upgrades.

## The academic leaders run the engine V15 already runs

| Problem | Leading methods | Mechanism | Headline evidence |
|---|---|---|---|
| SOP (asymmetric path plus precedence) | EACS with SOP-3-exchange-SA; LKH-3; iterative beam search (IBS) with prefix equivalence; parallel branch-and-bound plus LKH | Path-preserving 3-exchange with O(1) precedence labels and SA acceptance; tree search with dominance on dense precedence | EACS-SA was significantly better on 33/48 SOPLIB instances at 600 s and found 10 new best-knowns ([Skinderowicz](https://arxiv.org/pdf/1705.01076v1)). IBS found new best-knowns on 6/7 open instances ([Libralesso et al.](https://arxiv.org/pdf/1911.12427)) |
| TSPTW | Two-phase GVNS; compressed annealing; Beam-ACO; HGS-style time warp; exact labelling | Infeasibility-minimising phase, then feasible-only VND over 1-opt, Or-opt and 2-opt with slack arrays; variable penalty pressure | GVNS beat its predecessor by about 0.06% on n = 200–400 and reached best-knowns in ≤ 20 s on average ([Mladenović et al.](http://elib.mi.sanu.ac.rs/files/journals/yjor/45/yujorn45p19-31.pdf)) |
| Minimum latency | GILS-RVND; MDM-GILS-RVND | O(1) concatenation of (duration, cost, delay weight); five classic neighbourhoods; double-bridge; mined elite arc patterns | MDM seeding: 0.15% vs 0.57% gap at equal time on 1000-customer instances ([Santana et al.](https://ar5iv.labs.arxiv.org/html/1908.10705)) |
| 1\|s_ij\|ΣwjTj | ILS-RVND, Xu et al.'s l-block ILS, HEA; dynasearch with GPI | l-block insertion up to l = 18; DP over independent moves | A learned move filter cut run time from 41.74 s to 10.12 s at 0.74% vs 0.75% gap ([Subramanian & Farias](https://arxiv.org/abs/1501.05882)) |
| Position-bounded reordering | Balas–Simonetti DP | Exact best reordering where no pair k or more apart swaps, in O(k²2^(k−2)n) | New CVRP best-knowns inside HGS with k ≤ 3 ([Toffolo et al.](https://arxiv.org/pdf/1803.06062)) |

Mapped onto V15, the table reads like a parts list.

**SOP.** SOP-3-exchange removes three arcs and swaps two adjacent subpaths without reversing either ([Skinderowicz](https://arxiv.org/pdf/1705.01076v1)). That is V15's block rotation. Skinderowicz's improvement over the previous state of the art was to put **Metropolis acceptance inside that move**, which is V15's anneal. EACS's construction reuses the best-so-far solution under pheromone guidance, and V10's link-history proposals do the same job. They were worth +5.5 official points.

**MLP.** GILS-RVND's concatenation rule C(σ⊕σ′) = C(σ) + W(σ′)·(T(σ) + t) + C(σ′) is our rank-one Cost with node durations and no travel term ([Silva et al.](https://luizsatoru.github.io/conteudo/artigos/EJOR2012-Marcos.pdf)). V15 prices it with prefix sums.

**Setup scheduling.** The key neighbourhood, l-block insertion for every l, is a subset of our rotations. Grosso et al.'s dynasearch with pairwise interchanges ([dblp](https://dblp.uni-trier.de/rec/journals/orl/GrossoCT04.html)) is V15's exchange search.

**TSPTW.** Compressed annealing's variable penalty pressure ([Ohlmann & Thomas](https://pubsonline.informs.org/doi/10.1287/ijoc.1050.0145)) is V15's soft-window phase.

**Position windows.** The Balas–Simonetti DP, the published operator closest to our [L, R] windows, is V15's `frontierSearch`. It is a width-7 DP over units of 1–5 agents, linearised with slope 1/(Q+G) and rescored exactly ([solver_v15.cpp](/Users/ameya/Downloads/files/routing/solver_v15.cpp)).

Two caveats bound how far this literature can be pushed onto 2291A. First, **no source benchmarks anything near a 5-second budget on 200–500 nodes.** The shortest budgets were 60 s on TSPLIB-SOP and 600 s on SOPLIB ([Skinderowicz](https://arxiv.org/pdf/1705.01076v1)). GILS-RVND took about 1,793 s per run on att532 ([Silva et al.](https://luizsatoru.github.io/conteudo/artigos/EJOR2012-Marcos.pdf)). The SOPLIB best-knowns came from LKH-3 runs of 100,000 s per instance ([Libralesso et al.](https://arxiv.org/pdf/1911.12427)). Second, **mature metaheuristics on the same problem differ by small margins**: 0.06% between the two GVNS variants on TSPTW, and "small but systematic" between EACS-SA and EACS on SOP. No source compares a tuned SA with any of them at equal short time. The one study of late-acceptance budgets warns that LAHC "can be poor if the time budget is too short" ([Namazi et al.](https://ar5iv.labs.arxiv.org/html/1806.09328)).

## Step changes in the literature need regimes our hard instances lack

The literature does document large jumps, and they come from changing paradigm.

**Iterative beam search on SOP.** Libralesso et al.'s IBS keeps only the cheaper of two prefixes with the same visited set and last node. It proves optimality on all 30% and 60% precedence instances "about 10 to 100 times faster" than depth-first branch-and-bound. It **"fails to provide good solutions for 1% precedence"**, and the authors conclude that low-density instances need ATSP-type machinery ([Libralesso et al.](https://arxiv.org/pdf/1911.12427)).

**Branch-and-bound plus LKH.** Shobaki et al.'s hybrid beats LKH-3 by a **33.14% geometric mean on 14 hard SOPLIB instances**. That result used 31 threads for an hour, against LKH-3, a penalty-first method that struggles with dense precedence. On hard TSPLIB-SOP instances the margin shrinks to 0.16% ([Shobaki et al.](https://par.nsf.gov/servlets/purl/10463085)).

**Exact labelling on TSPTW.** Soulignac's labelling solves 585 of 592 classic TSPTW instances, those with 50 or more customers in under ten seconds each. The reason is that their windows sit tightly around a reference route and almost fix the order ([Soulignac](https://arxiv.org/html/2512.01064v2)).

All three gains belong to dense or tight constraint structure. Our measurements say 2291A's headroom lives elsewhere.

**The explicit DAG is sparse.** Removing it changes the score by only about 1%.

**Hard instances are the loose ones.** Parameter sweeps found that "loose structure is hard (wide windows, few or long-range precedence edges…); dense short-range constraints are easy." By v4 the easier mixed sets had already converged to **identical routes across seeds on a third to half of instances** ([handoff](/Users/ameya/Downloads/files/routing/HANDOFF.md)).

**Improvements on hard instances travel far.** Improving rotations move blocks 85–150 positions ([V9/V10 log](/Users/ameya/Downloads/files/routing/research_v9/README.md)). The changes that 16× time finds need displacements of 100–350 positions ([V11–V13 log](/Users/ameya/Downloads/files/routing/research_v11/README.md)).

So the regime where tree search beats local search coincides with the instances our sweeps found easy. The regime where V15 has headroom is the 1%-density, ATSP-like one where Libralesso's method fails and where all SOP methods "struggled most" ([Skinderowicz](https://arxiv.org/pdf/1705.01076v1)).

The shape of the remaining gap confirms this reading.

**Routes are already local optima.** An exact probe of about 1.5M valid moves (swaps, Or-opt 1–3 and every reversal) on v5's routes found **2 improving moves, the best worth +0.023%** ([handoff](/Users/ameya/Downloads/files/routing/HANDOFF.md)).

**The basins differ but score alike.** On hard instances, a median 24.83% of the links in a 2-second solution are absent from all four 1-second parents. Yet the best feasible child over all link-inheritance families of strong parents is only **+0.012%**, and over position inheritance **+0.006%** ([V15 log](/Users/ameya/Downloads/files/routing/research_v15/routing_v15_research.md)).

**Risk dominates.** Risk E accounts for 60–73% of the 16×-time gap ([V11–V13 log](/Users/ameya/Downloads/files/routing/research_v11/README.md)).

The landscape has many distinct basins of near-equal quality, separated by window barriers, with the residual in which links carry risk. That is the profile of an unconverged anneal on a rugged, loosely constrained ATSP, and for that profile the literature's answer is the SA-plus-memory engine V15 already runs.

## Twenty borrowed technique families are already inside V15 or already measured

| Technique (where it won) | Status in V15 or measured result | What a re-test would change |
|---|---|---|
| SOP-3-exchange move with SA acceptance (Gambardella & Dorigo; [Skinderowicz](https://arxiv.org/pdf/1705.01076v1)) | V15's main loop: rotations without reversal at any block length, with acceptance-rate-controlled temperature | Nothing; this is the published SOP state of the art |
| Pheromone or mined elite-arc memory ([EACS](https://arxiv.org/pdf/1705.01076v1); [MDM-GILS-RVND](https://ar5iv.labs.arxiv.org/html/1908.10705)) | Link-history proposals, +5.5 official. The stronger "contract the pattern" forms: freezing agreed links −0.33%, chain merging about 0 | None identified |
| Candidate lists, bad-edge-first moves, alpha-nearness ([MM93](https://www.topcoder.com/blog/final-results-marathon-match-93)) | Regret-targeted proposals (V13). Assignment-dual ranking −0.013% vs control ([940 log](/Users/ameya/Downloads/files/routing/research_940/routing_alternative_direction.md)). Links found only by 16× runs rank like ordinary links | Candidate lists are not the bottleneck |
| O(1) segment concatenation ([GILS-RVND](https://luizsatoru.github.io/conteudo/artigos/EJOR2012-Marcos.pdf); [time warp](https://arxiv.org/pdf/1803.01930)) | Prefix sums for Cost, G and E. The exact window speedup gave +1–9% iterations, about +0.01% | — |
| Pre-drawn threshold with early exit; cheap or learned pre-filters ([AHC049](https://atcoder.jp/contests/ahc049/editorial/13384); [Farias](https://arxiv.org/abs/1501.05882)) | V15 early rejection. Generating a proposal takes about 22 ns of a 32 ns iteration, and adding scoring cost only about 1 ns more ([V9 log](/Users/ameya/Downloads/files/routing/research_v9/README.md)) | Filters have almost nothing left to skip |
| Variable-pressure soft windows, low then full ([compressed annealing](https://pubsonline.informs.org/doi/10.1287/ijoc.1050.0145); [Santa 2022](https://huggingface.co/datasets/Abirate/min_write_ups)) | Relaxed phase to 85% of the anneal with a fixed pressure ramp. V10 variants (soft for all N, cap 16/32, closing at 0.95) all within ±0.05% | Closed-loop control, rank 3 below |
| Soft or Lagrangian budget; strategic oscillation ([HGS](https://ar5iv.labs.arxiv.org/html/2012.10384)) | Adaptive Lagrangian price in exchange search. Oscillation inside the anneal lost 0.72 points; the budget rarely binds on hard | — |
| Dynasearch with pairwise interchanges ([Grosso et al.](https://dblp.uni-trier.de/rec/journals/orl/GrossoCT04.html)) | Enhanced dynasearch with guided-local-search penalties. Post-anneal phases add 0.004–0.02% | — |
| Balas–Simonetti DP and a tangent for log ([Toffolo](https://arxiv.org/pdf/1803.06062); [Dinkelbach](https://www.keisu.t.u-tokyo.ac.jp/data/1992/METR92-14.pdf)) | `frontierSearch` (width 7, units of 1–5 agents) and `reinsertK` (exact 4–5-agent reinsertion), both linearised and rescored exactly | A Dinkelbach refresh changes only second-order terms |
| Ruin-and-recreate with exact insertion ([AHC059](https://atcoder.jp/contests/ahc059/editorial/15052); [SISR](https://lirias.kuleuven.be/retrieve/512754)) | v5 prototype −0.041% vs equal time; windows limit useful ruins to 2–6 agents. V9 adaptive LNS within ±0.06% | — |
| Ejection chains and LK-style variable depth ([Akiba](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)) | V9 chains within ±0.03%. V15's moving discounted link: +0.063% on holdout, −0.004% on an independent check | — |
| Narrow beam seeds, segment beam rebuild, restricted DDs ([Libralesso](https://arxiv.org/pdf/1911.12427)) | V9 width 16–24 seeds started better but were forgotten; segment rebuild neutral; restricted-DD rebuild not built | Full-route wide beam with dominance, rank 2 below |
| Crossover: EAX, IPT, GPX, position-aligned merges ([Santa 2018/2022](https://huggingface.co/datasets/Abirate/min_write_ups)) | EAX gate failed (93–98% of children infeasible); IPT neutral; exact ceilings +0.012% (links) and +0.006% (positions) | A constraint-safe merge cannot beat its own ceiling |
| Multi-start, short restarts, populations ([Minaiev](https://bminaiev.github.io/simulated-annealing)) | Two half-length runs −0.024%; GA with 4–8 members below V15 | — |
| Kicks, reheats, soft restarts ([GILS-RVND](https://luizsatoru.github.io/conteudo/artigos/EJOR2012-Marcos.pdf); [Psyho](https://threadreaderapp.com/thread/1605570944537280512.html)) | Kick plus reheated anneal already in the schedule; three cooling periods −0.50% (v3.1 era) | — |
| Annealing a smoother surrogate ([MM93](https://www.topcoder.com/blog/final-results-marathon-match-93)) | Charge-matrix surrogates −0.05% to −0.09% | — |
| Feasible-set enumeration with labels ([SOP-3-exchange](https://arxiv.org/pdf/1705.01076v1)) | Reachability-filtered targets neutral; best-of-placements −0.3% to −0.96%; candidate-pruned "fastSop3" −1.07 points | Iterations beat choice |
| Structural DP construction or decoder search ([AHC062](https://dokukuma.hatenablog.com/entry/2026/04/02/123616); [Hash Code](https://arxiv.org/html/2411.19744)) | Beam seeds forgotten; the ordering-cost share of the 16× gap is about 0 on hard | It targets the term with no headroom |
| Raw speed ([TCO18](https://www.topcoder-dev.com/blog/tco18-marathon-round-2-an-analysis/); [VFLS](https://pageperso.lis-lab.fr/karim.nouioua/download/ejor2008.pdf)) | V9 speed release gained +0.50 official; 16× time = +0.35%, about 0.09% per doubling | — |
| Non-adjacent block exchange / double-bridge in the anneal ([Akiba](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)) | "m42" cost 1.65 points at an 11% proposal share; unequal separated blocks +0.134% on 20 development runs, never validated | Equal-length variant, rank 4 below |

Measured results without links come from the project logs: [V9/V10](/Users/ameya/Downloads/files/routing/research_v9/README.md), [V11–V13](/Users/ameya/Downloads/files/routing/research_v11/README.md), [V15](/Users/ameya/Downloads/files/routing/research_v15/routing_v15_research.md), [V16](/Users/ameya/Downloads/files/routing/research_v16/README.md) and the [handoff](/Users/ameya/Downloads/files/routing/HANDOFF.md).

## Five untested variants remain, none worth +0.1% in expectation

The expected values below are my own estimates of probability times size. They are calibrated by the official ≈ 0.7–1.0 × mean(local hard, fp) rule and by the time-scaling curve. Each would have to beat 64× V15's time to matter for 914, and none plausibly does.

| Rank | Variant | My expected value (official) | Build cost | Cheapest decisive gate |
|---|---|---:|---|---|
| 1 | Convergence-gated slower cooling | +0.02–0.04% | ~30 lines | Fix the threshold on old CSVs, validate on two fresh offsets |
| 2 | Wide beam search with (set, last) dominance | about +0.01%, with a small tail to +0.1–0.3% | 1-hour diagnostic, then ~400 lines | Induced precedence density per family |
| 3 | Closed-loop window pressure | about +0.01% | ~30 lines | One arm vs pooled controls at TL 2.0 |
| 4 | Equal-length non-adjacent block exchange | +0.005–0.01% | ~80 lines | Feasible-improving proposal rate under a fixed clock |
| 5 | RRT or per-move-type acceptance | about 0 | ~15 lines | One arm vs pooled controls |

### 1. Gate the slower cooling by convergence, then validate on fresh data

**Evidence.** This lever has the most consistent measured positive effect on the family that holds the headroom. In the V16 screen, slower cooling (K_DECS 0.06–0.08) gained **+0.11% to +0.15% on hard** and +0.07–0.10% on varied. It lost 0.04–0.06% on fp and 0.05–0.12% on mixed. Post-hoc gates by window width, gain sparsity and link-snapshot agreement recovered at most about +0.05% ([V16 log](/Users/ameya/Downloads/files/routing/research_v16/README.md)). The literature precedent is configuration by instance class. The DIMACS-winning HGS grew its granularity and population size on instance-class schedules ([Kool et al.](https://wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf)). Santa 2018's 4th-place team tuned its whole pipeline with Optuna, which shows how small such gains usually are ([Akiba](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)).

**What differs from what was tried.** V16 found its gates on the same data it scored and shipped nothing. V16's own explanation is that slower cooling helps runs that are still far from converged. The re-test commits in advance to one convergence signal and one threshold, then measures on data that played no part in choosing them. The signal would be the agreement of the existing 16-snapshot link history at about 40% of the anneal, the threshold chosen from the existing V16 CSVs.

**Implementation.** About 30 lines: compute the agreement once from the history the solver already keeps, then switch the decay constant.

**Cheap test.** Pick the threshold on the existing CSVs. Run one arm against pooled identical controls at TL 2.0 on two fresh generator offsets, covering all four families with 3 seeds.

**Main risk.** The perfect-gate ceiling is about +0.07%, which is below official noise. Even a clean local win cannot be confirmed on the judge. The gate also learns the local generator's family mix rather than the judge's.

### 2. Measure induced precedence density before building wide beam search with dominance

**Evidence.** This is the only literature technique with documented step-change gains that V15 has never run in its real form. The evidence is IBS's 6/7 new SOPLIB best-knowns and its 10–100× faster optimality proofs at 30–60% density ([Libralesso et al.](https://arxiv.org/pdf/1911.12427)), plus the 33% margin of exact search over LKH-3 on dense SOPLIB ([Shobaki et al.](https://par.nsf.gov/servlets/purl/10463085)). Our objective suits the method. The rank-one Cost added by appending an agent depends only on the set already placed, and G and E depend only on the last agent. That makes (set, last) dominance exact for everything except log(Q+G), which the existing tangent-plus-rescoring handles.

**What differs from what was tried.** V9's beams had width 16–24 and served as starting points the anneal then forgot. The segment rebuilds covered 10–40 agents. Libralesso's method runs over the full route, merges states by (set, last) through a hash table, and doubles its width on every restart. It is judged by its own final output.

**Implementation, in two steps.** Step one takes about an hour. For each instance, compute the transitive closure of the DAG together with every window-implied order (R_a < L_b implies a ≺ b). Report the fraction of ordered pairs and the peak number of agents whose windows overlap at one position. Then correlate both with V15's seed spread and 16× headroom per instance. Step two, about 400 lines, is an offline IBS. It would reuse V9's Hall-capacity window cut and Smith-order remaining-cost bound, hash sets with Zobrist keys, and widen from 1 to about 10⁴.

**Gate.** Stop unless some family exceeds about 15% induced density, Libralesso's lowest density where dominance helped, while still showing seed spread. Port the method to the 5-second budget only if offline IBS beats 128-second V15 routes on that family.

**Main risk.** The evidence already argues against it. Dense short-range instances are the converged ones. Hard instances need 100–350-position displacements, which inflates the state space. Libralesso's method fails in the 1%-density regime that holds our headroom.

### 3. Close the loop on window pressure

**Evidence.** The DIMACS VRPTW winner adjusts its time-warp weight every 100 iterations. It raises the weight 20% when fewer than 15% of local-search results are feasible and lowers it 15% above 25%. It adds a booster while no feasible solution exists, and found that a large initial penalty "lets the algorithm converge too quickly" ([Kool et al.](https://wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf)). HGS targets about 20% feasible ([Vidal](https://ar5iv.labs.arxiv.org/html/2012.10384)). Penna et al. call accepting infeasible solutions "crucial" under time windows ([Penna et al.](https://arxiv.org/pdf/1803.01930)).

**What differs from what was tried.** V15's pressure follows a fixed open-loop curve, scale·0.075·(2/0.075)^(u²) with u = frac/0.85, on an L1 distance capped at 8 positions per agent ([solver_v15.cpp](/Users/ameya/Downloads/files/routing/solver_v15.cpp)). V10 varied that curve's shape and cap and stayed within ±0.05%. A feedback rule makes the feasible fraction the controlled variable, so narrow-window instances automatically get more pressure early and wide-window ones less. No fixed curve can do that.

**Implementation.** About 30 lines inside the existing 8192-iteration acceptance controller.

**Cheap test.** One arm against pooled controls at TL 2.0 on all four families.

**Main risk.** V10's flat response suggests the anneal does not care how windows are relaxed. The target fraction adds a knob that can split by family the way cooling did.

### 4. Exchange equal-length blocks so the middle never shifts

**Evidence.** Double-bridge, "a permutation of two disjoint segments," is the standard kick in the latency and setup-scheduling leaders ([Silva et al.](https://luizsatoru.github.io/conteudo/artigos/EJOR2012-Marcos.pdf)). Akiba evaluated non-sequential 4- and 5-opt with a segment tree in Santa 2018 ([Akiba](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)), and concatenation prices such moves in O(1). The new argument comes from our own diagnosis. In improving rotations, **the 60–150 shifted agents break their windows 79–98% of the time** ([V9/V10 log](/Users/ameya/Downloads/files/routing/research_v9/README.md)). Exchanging two blocks of equal length shifts nobody between them.

**What differs from what was tried.** V15's anneal has only two move types, adjacent-block rotation and single-agent swap. Equal-length exchanges exist only after the anneal, in `assignFragments`, where improve-only operators never win. The "m42" test (a directed 4-opt plus a reversal) cost 1.65 points at an 11% share, and unequal separated blocks were never validated. The variant here uses equal lengths of 2–4, a 2–5% proposal share, Metropolis acceptance, and regret or link-history targeting.

**Implementation.** About 80 lines. The O(1) deltas cover four boundary links and the block-against-middle Cost terms. The precedence checks confirm that no agent in the middle must follow the forward-moving block or precede the backward-moving one, using the existing firstSucc/lastPred ranges.

**Cheap test.** First count feasible improving proposals per million under a fixed clock, then run a TL 2.0 screen.

**Main risk.** The moved blocks themselves leave their windows 80–95% of the time in long jumps. Feasible exchanges then shrink to short ranges that single swaps already cover, and diverting proposals from rotations costs iterations.

### 5. Treat RRT or per-move-type acceptance as a free side arm only

**Evidence.** RRT with θ = 2 turned AHC059's hill climber into a 1st-place-equivalent entry, +0.05% ([editorial](https://atcoder.jp/contests/ahc059/editorial/15052)). Psyho recommends a separate acceptance function per move type when simple and complex moves mix ([thread](https://threadreaderapp.com/thread/1605570944537280512.html)). The project logs record no test of RRT, late acceptance or per-move temperatures. **Against these:** AHC059 compared RRT with hill climbing, not with tuned SA. The SOP evidence shows SA acceptance improving on descent inside 3-exchange ([Skinderowicz](https://arxiv.org/pdf/1705.01076v1)). The V16 screen of acceptance-target constants was dead.

**Implementation.** About 15 lines. The RRT threshold is known before evaluation, so the existing early-rejection path still applies.

**Expected value.** About zero. Run it only alongside another screen that is happening anyway.

### Dropped from the ranking

**Learned or multi-fidelity move filters.** Scoring is already nearly free next to generating a proposal.

**Position-aligned segment transcription and every other crossover.** The exact position-inheritance ceiling is +0.006%.

**Decoder or key-space search.** It splits time, as populations did, and its seeds are forgotten.

**LAHC, threshold accepting and great deluge.** The only evidence for them comes from TSP and QAP runs with long cutoffs.

**SOP-3 lexicographic enumeration.** V10's reachability filter tested the same lever, and best-of-placements showed that iterations beat choice.

**A Dinkelbach refresh inside the DP operators.** Post-anneal phases add at most 0.02%.

## Conclusion

The literature changes the 914 question rather than answering it. V15 independently converged on the best published metaheuristic for the nearest textbook problem: SOP-3-exchange with SA acceptance and arc memory, plus MLP/HGS-style concatenation and a Balas–Simonetti DP. The documented margins separating mature methods, 0.01–0.06% in Santa 2018, AHC059 and the TSPTW GVNS papers, are an order of magnitude below the 0.76% sought. The published step changes come from paradigms that pay only on dense or tight constraints, which our sweeps found to be the easy, converged instances. What remains on hard instances is an unconverged anneal on a loose, rugged landscape of near-equal basins. No technique in the surveyed contests or papers offers more than incremental gains there at a 5-second budget.

The practical implication is to spend at most two small, decisive efforts. One is the hour-long induced-density diagnostic, which either reveals a dense family with headroom or retires tree search for good. The other is a fresh-data validation of a convergence-gated cooling switch. If both come back flat, the evidence supports treating about 907 as the practical ceiling of this design family. Any remaining large gain would have to come from a structural property of the official instance families, as AHC062's strips and the planted-path fingerprint did. Such a property is found by studying instances, not by importing published techniques.

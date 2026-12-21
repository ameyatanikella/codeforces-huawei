# Similar contests and winning algorithms: Kaggle Santa series, ROADEF/EURO car sequencing, DIMACS 2021 VRP

Scope reminder: only past contests and published write-ups or papers were used. Nothing about Codeforces 2291A was searched or read.

Source-access caveat: Kaggle discussion pages render with JavaScript, so WebFetch returned only page titles. Kaggle write-up text below comes from three places: (a) the Hugging Face dataset `Abirate/min_write_ups`, which mirrors the full text of Kaggle solution posts; (b) search-engine snippets of the Kaggle pages, flagged as such; (c) GitHub, blog and slide mirrors. Where a fact comes only from a search snippet, it is marked "(snippet)".

---

## Q1. Santa 2018 "Prime Paths": how did top teams combine LKH with the position-dependent penalty, and what gave the final gains?

### Takeaway
No top team handled the mod-10 prime penalty inside stock LKH. The pattern was a two-stage pipeline. First, LKH (or Concorde) produced a near-optimal plain-TSP tour. Second, a custom solver written from scratch ran penalty-aware Lin–Kernighan-style k-opt (K up to 8), with O(k) move evaluation from per-segment mod-10 penalty bookkeeping (a segment tree or cumulative sums), plus kicks. The last gains came from three things: merging several good tours (penalty-aware IPT, merge-based kicks), a penalty schedule that started below 10% and rose to full, and parameter tuning. MIP on sub-paths was tried and judged not worth it.

### Cited Findings
- **Rule.** Every 10th step is 10% longer unless it starts from a prime CityId ([8th-place repo / Kaggle snippet](https://github.com/voanhkha/Traveling-Santa-2018-Kaggle); [opensourc.es](https://opensourc.es/blog/kaggle-santa-2018/)).
- **Scale of the penalty.** The 8th-place team's starting LKH tour was 1502605 raw and 1516256 with penalty, so the penalty was about 13.6k, roughly 0.9% of the score ([voanhkha repo](https://github.com/voanhkha/Traveling-Santa-2018-Kaggle)).
- **1st place.** Score 1513747.36, as quoted in a competitor's repo ([miwu24 repo](https://github.com/miwu24/-Kaggle-Traveling-Santa-2018---Prime-Paths)). I could not retrieve the winner's write-up. A snippet of [discussion/76912](https://www.kaggle.com/c/traveling-santa-2018-prime-paths/discussion/76912) has a heading "1st - Prime Mover", but its content is unclear.
- **2nd place: Vladimir Boža, team "Farmár" (snippet of [discussion/77250](https://www.kaggle.com/c/traveling-santa-2018-prime-paths/discussion/77250)).**
  - Final score about 1513951.88: tour length about 1503784.74 plus prime penalty about 10167.13.
  - Solver: a C++ Lin–Kernighan implementation written from scratch that "tak[es] into account the prime penalty (in fact all mod 10 penalty to make computation faster)".
  - Moves are evaluated in O(k), where k is the number of exchanged edges, and executed in O(n).
  - Combined with a custom penalty-aware IPT (Iterative Partial Transcription) for merging tours. Their IPT first compresses paths by replacing vertices that have the same neighbours in both tours with edges.
  - Penalty schedule: optimizing at the full 10% penalty from the start "is not the best thing". They lowered the penalty first, optimized, then returned to full penalty.
  - A slower merge took about 2 min per merge but in about 20–30% of cases found "something quite a bit better than IPT".
- **3rd place: "NighTurs".** A comment says it ran on a ~2 GHz Xeon Phi. The method was not retrieved (snippet, [discussion/77250 neighbourhood](https://www.kaggle.com/c/traveling-santa-2018-prime-paths/discussion/77250)).
- **4th place: Takuya Akiba and Yoichi Iwata, 4th of 1874 ([slides](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)).**
  - Pipeline: (1) LKH-2 on the plain TSP, ignoring the penalty; (2) a custom "Prime TSP" solver in Rust optimizing distance plus penalty, using penalty-aware K-opt, α-nearness candidates, solution merging and kicks; (3) tuning of the whole process with Optuna (ASHA).
  - K = 8, restricted to sequential exchanges.
  - LKH-style pruning "doesn't carry over to the penalty setting". Instead they used bidirectional search for K-opt, a **segment tree for non-sequential 4-opt and 5-opt**, and a **kick built from merging good solutions**.
  - Starting from a random tour was impractically slow. Good start tours gave good Prime tours, and merging several good solutions gave better ones.
  - Initial tours were selected by penalty-inclusive quality, not by distance alone.
  - Optuna/ASHA over 301 trials tuned KICK_TYPE, KICKS and SEED. Plain-TSP length went from 1503092.15 (best public kernel) to 1502661.47 (hand-tuned) to 1502582.97 (Optuna).
- **8th place: Zidmie, Kha, Marc, Simon; final 1514438 ([repo](https://github.com/voanhkha/Traveling-Santa-2018-Kaggle)).**
  - Pipeline: LKH tour → step 1 penalty optimization (README: tunable "by inserting more penalty steps") → step 2 kick-and-fix loop that restarts from the best saved tour → step 3 Kotlin "shuffle" over saved tours (parameters `stride`, `maxfringe`) → optional EAX crossover of two tours.
  - Snippet of their write-up: a "cumsum trick" scores the prime penalty quickly; moves range from 5-opt down to 2.5-opt; kicks took them to about 15147xx.
- **MIP attempt (opensourc.es; not a top team).**
  - Position-indexed MIP with x[i,j,s] binaries (N³ variables) on sub-paths with fixed endpoints.
  - Solve times: N=20 took 12 s with Cbc and 0.5 s with Gurobi; N=30 took 180 s and 10 s; N=40 took 50 s with Gurobi (Cbc abandoned).
  - About 30 points gained in 3 h.
  - After reading the winners' posts, the author concluded that MIP-style local optimization "didn't work out" for this contest ([opensourc.es](https://opensourc.es/blog/kaggle-santa-2018/)).

### Inferences
- The 2nd-place final tour is about 1180 longer than the best plain tours (about 1502600) but carries about 3500 less penalty than an untreated LKH tour. The best combined solution is therefore not a lightly patched TSP optimum: the search traded about 0.08% of length for penalty. By analogy, our best F may sit structurally away from both the Smith-ratio order (best for Cost alone) and the best ATSP-like G/E path. Seeding the elite pool from both extremes and merging is worth trying.
- **"All mod 10 penalty" bookkeeping maps directly to our windows.** For each segment, store 10 phase-dependent penalty sums (plus reversed variants), so a block move's penalty change is O(1) per touched segment. Our equivalent per segment:
  - Shift-feasibility interval: [max(L_i − pos_i), min(R_i − pos_i)], via sparse table or segment tree. A block shifted by δ is window-feasible iff δ falls in that interval.
  - Aggregates ΣO and ΣPIN for the rank-one Cost. Reordering blocks X and Y changes Cost by O_Y·PIN_X − O_X·PIN_Y, computable with prefix sums.

  Our solver probably already has much of this. The new idea is the non-sequential (double-bridge-type) 4-opt and 5-opt block exchanges that Akiba evaluated with a segment tree. These are orientation-preserving, so they suit an asymmetric path.
- The final gains in Santa 2018 came from merging diverse good tours and from penalty scheduling, not from longer descents. That matches our finding that 16× time gives only +0.35%.
- Gaps between top teams were tiny: 1st vs 2nd is about 0.013%. Even a 0.1% gain on our problem would be large by Kaggle standards.

### Gaps
- The 1st- and 3rd-place algorithms could not be retrieved; Kaggle pages need JavaScript and are not in the HF mirror.
- The 2nd-place write-up was seen only through search snippets. Some details (Rust vs C++ for the team's IPT part) conflict between snippets. One snippet says "built in Rust", but Boža's own text says C++ for the LK part.
- No source states exactly how teams handled the reverse-direction penalty when a k-opt move reverses a segment.

---

## Q2. Other Santa and Kaggle permutation contests: which methods won?

### Takeaway
- **Santa 2019** (assignment with a penalty on consecutive days) was won by exact MIP. The key was a linearization over pairs of consecutive days, plus bound-based variable elimination and MIP-based LNS. Local search and LNS stalled in a deep local optimum that only the exact model escaped.
- **Santa 2021** (superpermutations) was won by structural insight. ATSP subproblems of about 1.8k nodes were solved optimally with LKH or Concorde.
- **Santa 2022** (TSP with path-dependent feasibility) was won by GA-EAX with violations penalised rather than rejected. 2nd place used a penalty-aware LKH3-hybrid with a slowly rising penalty, then IPT merging.
- **Santa 2023** (permutation puzzles) was won by commutator macros and insertion anywhere in the sequence with O(1) conjugate evaluation.
- **Santa 2024** (word order by LLM perplexity) top teams used SA, GA or ILS with kicks. Write-ups were not retrieved.

### Cited Findings

**Santa 2019: Workshop Tour (families to days; accounting cost depends on occupancy of day d and d+1)**
- **"How to win Santa's Workshop Tour"** ([HF mirror of Kaggle write-ups](https://huggingface.co/datasets/Abirate/min_write_ups)):
  - Linearized the non-linear cost with binaries y_{d,i,j} = 1 iff day d has i people and day d+1 has j, plus "flow conservation" linking consecutive y's.
  - Bounding: the preference-cost lower bound was raised from 43622 to 54412. Every y_{d,i,j} with penalty above UB − LB_pref was deleted.
  - A **MIP large-neighbourhood search** kept each day's load within a threshold TR (20 ≤ TR ≤ 120) of the incumbent.
  - Gurobi, tuned to work on the bound, proved optimality in about a day.
- **CPMP team, "John does California Odyssey"** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups); code at [jfpuget/Kaggle_Santa_2019](https://github.com/jfpuget/Kaggle_Santa_2019)):
  - Moved from random swaps to an **ejection-chain search**: chains or cycles of family reassignments that keep occupancy nearly unchanged. This was "way more effective" than brute-force swaps.
  - MIP-LNS that constrained occupancy near the incumbent reached a deep local optimum at 68910.94 but "could not lead us to an optimal solution". The optimum had one extra dip to 125 occupancy that neither local search nor LNS could reach.
  - The exact model (x family–day, y day–occupancy, z day–occupancy–next-occupancy, with the z-to-y summing constraint) found the optimum overnight from a 68914.28 start, using restrictions to the top 6 choices and 4 days fixed at 125. It proved optimality in under 3 h on 20 cores with a MIP start.
- **"Our trick"** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)): redundant constraints that "push LP higher", and separate variables for the day sums so the solver can branch on them.

**Santa 2021: Merry Movie Montage (superpermutations with wildcards)**
- 3rd place ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)): once permutations are assigned to the three strings, each string is an ATSP of about 1760 vertices that "can be optimally solved in a realistic time using LKH and Concorde". The difficulty was the assignment, handled through 2-cycle structure (score 2480, then 2428 with structural insight and wildcards).
- Several other gold write-ups reached 2428 by hand or structural construction. Others used LKH3 CTSP with a MinMax modification or MILP with MTZ constraints, typically stalling at 2430–2440 ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).

**Santa 2022: Christmas Card Conundrum (TSP on 66049 pixels with arm-configuration feasibility)**
- **1st place, kibuna and cnumber** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups); [Kaggle 379167](https://www.kaggle.com/competitions/santa-2022/discussion/379167); [github chettub/santa2022](https://github.com/chettub/santa2022)):
  - Solved a "TSP with path-dependent constraints" using **GA-EAX** (from GA-EAX-restart), adding a penalty cost whenever one of four path-dependent conditions was violated. They "didn't exclude all the paths that violate the constraints, but instead imposed a penalty cost … so that the number of violating paths in the population gradually reduce[s]".
  - Why GA: checking path-dependent constraints on every local-search candidate is slow, and GA computes the cost relatively few times.
  - Engineering: parallelized; populations could be saved and merged; restarts.
  - What failed:
    - LKH with the constraints reached only about 74077, against 74075.7 for the winner.
    - A day of LKH started from the best GA solution gave no improvement.
    - **GPX2 children "mostly … were violating the constraints"**.
    - A TSPTW reformulation was abandoned because LKH's TSPTW was slow.
  - Feasibility of each tour was checked by a DP over arm states, then beam search (width 500) built the configurations.
- **2nd place** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)):
  - Liftability conditions went in as a **penalty** inside a custom TSP solver, described as "a crossover between LKH3 and a pure C++ TSP solver that I wrote from scratch for the Santa … 2018 challenge". It ran "while slowly increasing the penalty", reaching about 74076.
  - Final push: "merging with IPT and some limited genetic algorithm" over all the (mostly unconstrained) tours gathered earlier. It took "less than 30 minutes to go from 76 to 75.706541".
- **4th place** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups); [Kaggle 379080](https://www.kaggle.com/competitions/santa-2022/discussion/379080)):
  - Own EAX implementation with **hard rejection**: each child was checked with `is_valid_tour()` and eliminated if invalid.
  - The initial population of about 100 tours was built by repeatedly re-solving up to about 2400-vertex sub-segments with Concorde, keeping a replacement only if it stayed valid.
  - This team also reached 74075.7065.
- **8th place** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)): LKH for a few days (74077, best about 74075.3), then GA-EAX ("secret sauce", also used by 1st and 4th) to 74074.95 unconstrained. CPLEX integer programming in 200-point windows converted the tour to configurations.

**Santa 2023: Polytope Permutation Puzzle**
- **1st place** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)): macros that rotate only 3 pieces ("3-rot", found by bidirectional search, at most 14 moves). Instead of appending, a 3-rot is inserted at the best time t in the sequence, chosen for shortness and cancellations.
- **2nd place, PreferredSantaClaus** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)): inserting move f between p and q equals appending the conjugate q·f·q⁻¹. Precomputing the suffix compositions lets insertion at any position be simulated "very efficiently". Greedy or beam search over such insertions.
- **3rd place** ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)): beam search over precomputed short move sequences, with incremental score evaluation and 180 threads.

**Santa 2024: Perplexity Permutation Puzzle (word order scored by Gemma-2-9B perplexity)**
- Search summaries of Kaggle posts ([discussion 561091](https://www.kaggle.com/c/santa-2024/discussion/561091), [560683](https://www.kaggle.com/c/santa-2024/discussion/560683); snippet only):
  - A 7th-place "SA SA SA" multi-round simulated annealing.
  - A team combining SA, GA and local search with kicks.
  - A third-party summary says nearly all top teams used local search around the current permutation, and that plain SA without operation weighting or smart restarts performed poorly.
- A public repo used SA with swap and shift moves ([mbayraktar12/santa-2024](https://awesome.ecosyste.ms/projects/github.com%2Fmbayraktar12%2Fsanta-2024)).

**Santa 2015: Stolen Sleigh (cost = weight carried × distance, order-dependent like weighted completion time)**
- deepsense.ai, 3rd place ([blog](https://deepsense.ai/santas-stolen-sleigh-kaggles-optimization-competition/)):
  - SA with seven moves: within-route swap or reposition, inter-route move or swap, bidirectional exchange, route-suffix swap and a 3-route variant.
  - Multithreaded, with trip buckets reshuffled each second. Exponential cooling with an empirically set starting temperature.
  - MIP solved single trips optimally but was intractable for two or more trips.
  - Lesson: their non-greedy moves may have caused premature convergence; "more greedy moves might have actually been better", and the top two teams used them.
- Winning score 12384507107 ([R-bloggers](https://www.r-bloggers.com/2016/01/kaggle-santas-stolen-sleigh/)).

### Inferences
- **Santa 2022 is the closest precedent to our EAX failure.** GPX2 children "mostly" broke path-dependent constraints, mirroring our 93–98% broken children.
  - The two approaches that worked were: (a) keep infeasible children but penalise them, letting the population drift to feasibility (1st place), or (b) reject invalid children but build the initial population from constrained local re-solves (4th place).
  - Both ran for hours to days on about 66k nodes. With 5 s and N ≤ 500, a full GA is unlikely to pay off. A cheap constraint-preserving merge (Q5) is the transferable part.
- **The Santa 2019 lesson** is that LNS around an incumbent cannot reach optima that differ in a global structural feature (the extra occupancy dip). If our ceiling is a deep funnel, more SA time cannot fix it; only diversified starts or an exact bound will reveal whether better basins exist.
- **Santa 2023's "insert anywhere via precomputed suffix compositions"** is the same idea as HGS's prefix/postfix data (Q4). Any move that cuts the sequence at a few points should be evaluated from cached prefix and suffix aggregates.

### Gaps
- Santa 2018 and Santa 2024 1st-place write-ups were not retrieved.
- The Santa 2019 optimal score value was not confirmed by a retrieved source.
- Santa 2015 1st- and 2nd-place methods were not retrieved beyond "more greedy moves".

---

## Q3. ROADEF/EURO challenges with sequencing: what did winners use?

### Takeaway
ROADEF 2005 (Renault car sequencing: ratio constraints in sliding windows, paint batches, lexicographic objectives) was won by a deliberately simple, extremely fast local search (VFLS) built on four things:
- swap, forward/backward insertion, reflection and rare random-shuffle moves;
- first-improvement acceptance that also accepts **equal-cost** moves;
- targeted position-selection rules;
- invariant-based incremental evaluation with early rejection, running several million to 20 million moves per minute.

The authors' own ILP-based very-large-neighbourhood search lost. Their conclusion was that "sophisticated metaheuristics are useless" here and that algorithmic engineering was the key. 2nd place was a VNS/ILS hybrid.

### Cited Findings
- **Final ranking, 18 finalist teams** ([ROADEF'2005 results](https://roadef.org/challenge/2005/en/procedure_eval.php)):
  1. Estellon, Gardi, Nouioua (Marseille)
  2. Aloise, Noronha, Rocha, Urrutia, Ribeiro (UFF/PUC-Rio)
  3. Briant, Mounié, Naddef
  4. Bloemen
  5. Kuipers
  6. Gavranović
  7. Cordeau, Laporte, Pasin
  8. Risler, Paquete, Schiavinotto, Chiarandini, Stützle

  Scoring was 10⁶·obj1 + 10³·obj2 + obj3 averaged over 5 runs, normalized per instance, then a "musical chair" elimination.
- **Winner (VFLS)** ([Estellon, Gardi, Nouioua, EJOR 2008 preprint](https://pageperso.lis-lab.fr/karim.nouioua/download/ejor2008.pdf)):
  - Moves: swap, forward insertion, backward insertion, reflection and random shuffle.
  - Acceptance: "the first neighbor lowering or even equaling the cost of the current solution is retained". "The acceptance of transformations which do not improve the cost is crucial."
  - Targeted position choice:
    - Generic: random k, l.
    - Similar: vehicles sharing options.
    - Consecutive: l = k+1.
    - Violation: k at a violated window.
    - Denominator: l = k + Q_i, the window length of a ratio constraint.
    - Colour-block border rules.
  - Proportions were tuned per phase: about 66% generic swaps in OptA; random shuffles about 1%.
  - Evaluation exploits invariants: only windows containing changed positions are re-evaluated; swap and insertion cost O(Q_i) per option. Ratio constraints are evaluated in decreasing order of violations so a move can be rejected early once new violations exceed what remains.
  - Speed: "several millions of iterations per minute (… until 20 millions …)".
  - The accepted-move percentage stays roughly constant (about 1% to 10%) while the cost falls, so "no local optimum is met during the descent in practice".
  - The ILP-based VLNS used CPLEX 9.0: K started near 70 movable vehicles and grew to one half to two thirds of all vehicles, with T-MAX about 10 s and about 3 s per ILP, giving about 20 iterations per minute. It lost to VFLS. The authors suggest hybridizing VFLS and VLNS "seems to be promising".
- **2nd place:** a hybrid heuristic "based on the paradigms of the VNS and ILS metaheuristics", with intensification and diversification strategies; won second prize ([GERAD G-2006-02](https://www.gerad.ca/en/papers/G-2006-02)).
- **Field overview:** competing approaches included simulated annealing, iterated tabu search, ant colony optimization and a GA. Not all teams' work was published (snippet of [Solnon et al., EJOR 2008](https://ideas.repec.org/a/eee/ejores/v191y2008i3p912-927.html)).
- **Prandtstetter and Raidl:** VNS combined with ILP-based large neighbourhoods was "competitive to the leading algorithms" of the challenge, after the challenge (snippet of [TU Wien report](https://www.ac.tuwien.ac.at/files/pub/prandtstetter-05.pdf)).

### Inferences
- Car sequencing is the closest ROADEF analogue to our problem: a permutation with window-local hard or soft constraints and order-dependent costs. The winning recipe is close to what our solver already does (SA or late acceptance over swap, insert and reflection with targeted proposals).
- Since 16× more time gives only +0.35%, VFLS-style speed-ups are unlikely to move us much. The ingredient most likely missing is cross-solution recombination or exact large neighbourhoods. ILP-VLNS lost in 2005 under 10-minute limits, so any exact neighbourhood must be very cheap (DP on small windows).
- The **"Denominator" rule** (pair positions exactly one constraint-window length apart) suggests a cheap targeting rule for us: propose moves that shift an agent to its window boundary L_i or R_i, or exactly past its nearest precedence neighbour. Those are the moves most likely to unlock a blocked improvement.
- **Equal-cost acceptance** mattered because car-sequencing objectives have large plateaus. Our F is continuous, so plateau drift is not available. Our SA temperature plays that role.

### Gaps
- Methods of the 3rd-place team (Briant, Mounié, Naddef) and of teams 4–7 were not retrieved; the Solnon et al. overview PDF was blocked by bot protection.
- Later ROADEF editions with scheduling and precedence (2007 technician scheduling; 2020 maintenance planning) were not researched for time reasons.

---

## Q4. DIMACS 2021 VRP challenge (VRPTW; no TSPTW track) and related: which solvers won, and why were they strong on time windows?

### Takeaway
There was no TSPTW track. The VRPTW track was won in both phases by ORTEC's HGS-based solver "Router", later released as PyVRP, which also won the static EURO-meets-NeurIPS 2022 competition. Its strength on time windows came from four parts:
- soft time windows via **time-warp penalties** whose weight adapts to keep about 15–25% of local-search outputs feasible;
- O(1) move evaluation from cached prefix and suffix time-window data;
- granular neighbourhoods using spatial-plus-temporal proximity, with cheap pre-checks;
- two crossovers (OX and route-preserving SREX), keeping the better child.

LKH-3 is the other reference engine: it handles SOP (precedence) and TSPTW by making constraint violation the primary objective and cost the secondary.

### Cited Findings
- **Tracks and winners** ([DIMACS results](https://dimacs.rutgers.edu/programs/implementation-challenges/vehicle-routing/implementation-challenge-vehicle-routing/results)):
  - CVRP: Alkaid-X "FHCSolver"; runners-up UFF-IC "MDM-HGS" and AILS-II.
  - VRPTW: "Wouter & Co" "Router", 2542 points in phase 2 and 3219 in phase 1; runners-up HustSmart "DLLSMA" and Alkaid-X "FHDSolver".
  - SDVRP: Alkaid-X.
  - IRP: NTNU AXIOM.
  - Dynamic ride hailing: BWOR.
  - No TSPTW track appears ([track list](https://dimacs.rutgers.edu/programs/implementation-challenges/vehicle-routing); [ORTEC](https://ortec.com/en/news/ortec-wins-dimacs-2022)).
- **Router = HGS-CVRP (Vidal) extended to VRPTW** ([Kool et al. 2022](https://wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf)):
  - Time-warp penalty weight starts at 1 and is adjusted every 100 iterations: **+20% if fewer than 15%** of local-search results are time-window feasible, **−15% if more than 25%**.
  - A "penalty booster" adds +100% while no feasible solution exists. Starting with a large penalty instead "lets the algorithm converge too quickly to suboptimal solutions, hurting final performance".
  - Separate pools of feasible and infeasible solutions; µ=25, λ=40; fitness combines quality and diversity.
  - Prefix and postfix time-window data are cached per customer, giving O(1) time-warp updates for a single insertion or removal. A two-level structure (a seed every 4 customers) composes data for inner segments.
  - Granular neighbourhood: Γ nearest by a symmetric spatial-plus-temporal measure γ̂(u,v) = min(γ(u,v), γ(v,u)).
  - Pre-check: if the routes have zero time warp and the move does not reduce distance, discard it without computing time-window data.
  - Crossovers: OX plus SREX. SREX "preserves depot visits … and is thus more suitable for time windows". Both children are generated and the better one (penalized cost) is kept.
  - Intensification with SWAP*/RELOCATE* at probability θ.
  - Instance-class schedules for growing Γ and µ; restart after 10,000 iterations without improvement.
  - Integer arithmetic (distances ×10) and a flat distance matrix gave "a large speed-up".
  - Results: mean gap to reference 0.004%, primal integral 0.093%.
- **PyVRP** is the polished open-source version: it "ranked first in the 2021 DIMACS VRPTW challenge and, after improvements, ranked first on the static variant of the EURO meets NeurIPS 2022 vehicle routing competition" ([Wouda, Lan, Kool, arXiv 2403.13795](https://arxiv.org/abs/2403.13795)).
- **LKH-3** turns constrained variants into a constrained TSP: "minimizing the violation value is the primary objective … minimizing cost is secondary" ([VSR-LKH-3 paper, arXiv 2207.03876](https://arxiv.org/abs/2207.03876)).
  - LKH is among the best heuristics for the sequential ordering problem (precedence-constrained ATSP) and obtained best solutions on large SOPLIB instances ([Libralesso et al., tree search for SOP](https://ar5iv.arxiv.org/html/1911.12427)).
  - A parallel branch-and-bound paper notes LKH "perform[s] very well on both the TSP and the SOP", but it is beaten on larger, heavily constrained instances ([arXiv 2303.05333](https://arxiv.org/abs/2303.05333)).
  - Santa 2022's winners abandoned an LKH TSPTW reformulation because it was slow ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).

### Inferences
- **Adaptive penalty control is the most directly portable HGS idea.** Our soft-window penalty phase could replace a fixed schedule with a feedback rule: every M proposals or restarts, raise the window and precedence penalty weight by 20% if fewer than about 15% of recent local optima are feasible, and lower it by 15% if more than about 25% are. Add a booster while no feasible solution exists. HGS found that a large initial penalty hurts final quality, which matches Boža's "lower the penalty first" in Santa 2018 and the slowly rising penalty in Santa 2022 2nd place.
- **SREX works because it keeps whole routes intact**, so constraint structure survives crossover, whereas OX needs repair. For a single sequence, the analogue is a crossover that transplants whole *position-aligned* segments (Q5).
- **Granular neighbourhoods on spatial-plus-temporal proximity** map to ranking candidate successors by a mix of G/E link quality and window compatibility (|L_i − L_j|, overlap of [L,R] windows). Our link-history proposals may already approximate this.

### Gaps
- No primary description was found for HustSmart DLLSMA or Alkaid-X FHDSolver (VRPTW runners-up), or for any TSPTW-specific DIMACS result.
- The LKH-3 technical report itself (Roskilde server) timed out. Its exact penalty function design and SOP/TSPTW benchmark numbers are cited only through secondary papers.

---

## Q5. General lessons that recur, and which techniques concretely transfer to our problem

### Takeaway
Across Santa 2018/2022, ROADEF 2005 and DIMACS 2021, three themes recur:
- **(i)** The last gains came from **recombining diverse elite solutions with constraint-aware merges** (IPT, merge-kicks, EAX with penalties, SREX), not from running one search longer.
- **(ii)** Constraints were handled with **adaptive or continued soft penalties** rather than hard rejection.
- **(iii)** Large exact subproblems (MIP/ILP VLNS) mostly lost to fast, well-engineered k-opt local search on TSP-like and sequencing problems. They won only where the structure was assignment-like (Santa 2019).

For our 5 s, N ≤ 500 setting, the most promising untried idea is a feasibility-preserving, position-aligned segment-exchange merge between several independently annealed solutions. A second is checking with an exact bound or solution on small instances whether the "ceiling" is near-optimal.

### Cited Findings
- **Merging elites gave the final gains:**
  - Santa 2018 2nd: penalty-aware IPT and slower merges, the latter finding something "quite a bit better" in 20–30% of merges (snippet, [Kaggle 77250](https://www.kaggle.com/c/traveling-santa-2018-prime-paths/discussion/77250)).
  - Santa 2018 4th: merge-based kicks; merging several good solutions gave better ones ([slides](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)).
  - Santa 2022 2nd: IPT merging went from 76 to 75.706541 in under 30 min ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).
  - Santa 2022 1st: saved and merged GA populations ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).
  - DIMACS VRPTW winner: population GA with OX+SREX ([Kool et al.](https://wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf)).
- **Unconstrained crossovers break path-dependent constraints:** GPX2 children "mostly" violated them in Santa 2022. The fixes were penalised fitness (1st) or hard rejection plus constrained seeding (4th) ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).
- **Soft and adaptive penalties beat hard rejection or a fixed large penalty:**
  - HGS feasibility-rate control ([Kool et al.](https://wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf)).
  - Santa 2018: penalty lowered then raised (snippet, [Kaggle 77250](https://www.kaggle.com/c/traveling-santa-2018-prime-paths/discussion/77250)).
  - Santa 2022 2nd: slowly increasing penalty ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).
  - LKH-3: violation primary, cost secondary ([arXiv 2207.03876](https://arxiv.org/abs/2207.03876)).
- **Exact subproblems mostly lost on TSP-like and sequencing problems:**
  - Santa 2018 MIP "didn't work out" ([opensourc.es](https://opensourc.es/blog/kaggle-santa-2018/)).
  - ROADEF 2005 ILP-VLNS lost to VFLS ([Estellon et al.](https://pageperso.lis-lab.fr/karim.nouioua/download/ejor2008.pdf)).
  - Santa 2015: MIP was viable only for single trips ([deepsense.ai](https://deepsense.ai/santas-stolen-sleigh-kaggles-optimization-competition/)).
  - They won on assignment-like Santa 2019, where pair-linearization plus bounds made the full MIP solvable ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).
  - Santa 2022 8th used CPLEX only in 200-point windows for the conversion step ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).
- **An established k-opt engine plus a custom penalty layer:**
  - Santa 2018 top teams used LKH for the base tour, then wrote their own penalty-aware LK because "LKH-style pruning doesn't carry over to the penalty setting" ([slides](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)).
  - Santa 2022 2nd hybridised LKH3 with his own solver ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).
- **Hyper-parameter tuning produced measurable late gains:** Optuna/ASHA on LKH parameters and seed, 1502661 → 1502583 ([slides](https://speakerdeck.com/iwiwi/kaggle-traveling-santa-2018-4th-place-solution)).
- **Engineering speed matters but has diminishing returns:**
  - VFLS reached 20M moves per minute ([Estellon et al.](https://pageperso.lis-lab.fr/karim.nouioua/download/ejor2008.pdf)).
  - HGS used integer arithmetic, a flat matrix and pre-checks ([Kool et al.](https://wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf)).
- **Deep local optima can differ globally from the optimum:** Santa 2019's LNS stalled at 68910.94 because the optimum needed one extra structural feature ([HF mirror](https://huggingface.co/datasets/Abirate/min_write_ups)).

### Inferences
These are my design proposals, derived from the cited findings, not taken from any source.

1. **Position-aligned segment transcription (IPT/GPX-style merge for windows and precedence).**
   - Run k independent anneals (for example 4–6 with different seeds and penalty schedules, within the 5 s) to form an elite set. For parents A and B, maintain prefix set-hashes (sum or XOR of random 64-bit keys per agent).
   - Wherever hash(A[0..i−1]) = hash(B[0..i−1]) and hash(A[0..j]) = hash(B[0..j]), the segments A[i..j] and B[i..j] hold the same agents in the same position range, with the same agents before and after.
   - Transplanting B[i..j] into A then automatically preserves:
     - every window, because each agent keeps B's position, which was feasible;
     - every precedence, because inside pairs follow B's feasible order and inside–outside sides are unchanged;
     - Cost contributions of all pairs crossing the segment boundary, so only intra-segment Cost and the two boundary G/E links change.
   - Only the global budget Cost ≤ B needs rechecking.
   - The minimal common segments are independent, so they can be combined greedily per segment (like GPX partition crossover), choosing the better version in each. That yields the best of 2^m children in O(N) per parent pair, with zero infeasible children. This directly answers why EAX gave 93–98% infeasible children: EAX does not preserve positions or prefix sets.
   - If elites share too many prefixes (few segments), relax to "same set, positions shifted by a constant δ inside the segment's shift-feasibility interval".
2. **Merge-based kick** (Akiba): instead of random perturbation at restarts, kick toward the segment-transcription child of the current solution and an elite, then re-anneal briefly.
3. **Adaptive penalty controller** (HGS): replace the fixed soft-window phase with feedback on the feasible fraction of recent local optima (×1.2 / ×0.85 per window, target band of about 15–25%). Test a "low then full" schedule as Boža did.
4. **Non-sequential orientation-preserving 4-opt and 5-opt block exchanges** (Akiba's segment-tree moves), such as A B C D E → A D C B E. Evaluate them in O(1) to O(log N) using per-block aggregates (ΣO, ΣPIN, shift-feasibility interval, precedence range maxima). Add them to the proposal mix if not already present.
5. **Bound the ceiling before investing more.**
   - Following Santa 2019's bound-driven approach, solve small instances (N ≈ 30–60) exactly offline with MIP or DP to measure the true gap of the 5 s solver.
   - Compare edge and position overlap among independent elites. If elites agree on more than about 95% of links and the exact gap is under about 0.5%, the "914 ceiling" is largely real and further work has low expected value.
   - If elites differ structurally (as in Santa 2019's "extra dip"), recombination (items 1–2) is the lever.
6. **Automated tuning** (Optuna/ASHA-style successive halving) of the existing move mix, temperature and penalty parameters on the TL-2.0 s local budget. This yielded about 0.005% on Santa 2018 LKH and is cheap to run.
7. **Deprioritise** full MIP or ILP large neighbourhoods and a full GA in a 5 s budget. They lost in ROADEF 2005 and Santa 2018 and needed hours to days in Santa 2022.

### Gaps
- No contest found combines all of our features in one problem: asymmetric pair gains, rank-one ordering cost, position windows, a precedence DAG and a budget. The transfers above are by analogy.
- I found no published evaluation of position-aligned segment transcription (item 1) for problems with time or position windows. It should be validated empirically under our noise discipline (control arm, no concurrent CPU jobs).
- The amount of compute behind the top Kaggle gains (often days on many cores) is far above our 5 s per test, so effect sizes will not carry over directly.

# Similar contests and winning algorithms: TopCoder, Codeforces, Huawei/ICPC Challenge, Hash Code, Yandex

Scope note: I did not search for, open, or use anything about Codeforces 2291A ("Multi-Agent Collaboration Routing") or its contest. I deliberately skipped two recent ICPC/Huawei Codeforces blog entries (entry/155646 and entry/155962) that turned up in searches because they might belong to the current challenge. Codeforces blog pages returned HTTP 403 to the fetch tool. Every Codeforces-thread detail below therefore comes from search-engine snippets of those threads, not from reading the full thread, and is marked "(snippet-level)".

Reference problem (ours): a Hamiltonian path over N ≤ 500 agents. It combines asymmetric consecutive-pair gain and risk (ATSP-path-like), a rank-one linear-ordering cost (a weighted-completion-time / Smith-rule term), a precedence DAG, per-agent position windows [L, R], and a budget. The current SA plateaus: 16× more time gains only +0.35%. EAX children are 93–98% infeasible.

## Q1. Which TopCoder Marathon Matches (incl. TCO finals) had permutation/TSP/scheduling/precedence structure, and what did top competitors do?

### Takeaway
TopCoder's archive has many ordering, routing and scheduling marathons. For the ones with surviving write-ups (CrossStitch/MM93, GraphDrawing/TCO17 R1, CrystalLighting/TCO18 R2, SameColorPairs/MM100), the winners (hakomo, nika, mugurelionut, kmyk) all used simulated annealing. What separated them was not the metaheuristic. It was (a) candidate-restricted moves (k-nearest or MST "alpha-nearness" neighbour lists), (b) an exact DP pass over a fixed order, (c) annealing a simpler surrogate objective rather than the raw score, (d) a multi-phase relaxed-then-integral schedule, and (e) raw speed. For the pure-permutation marathons closest to us (Permute MM26, PointsOnTheCircle MM97, ConnectedComponent MM94, OptimalScheduling TCO11 final, LineUp TCO19 R1), I found no winner write-ups.

### Cited Findings
**Candidate list of TopCoder marathons with ordering, routing or scheduling structure** (problem names and dates from the archive index):
- Ordering/permutation: CostlySorting (Marathon Beta, 2005-12), SortedCube (MM9, 2007-01), **Permute (MM26, 2007-11-28)**, **LineUp (TCO19 MM R1, 2019-06-06)**, ReversalSort (MM120, 2020-09), **ConnectedComponent (MM94, 2017-08-17)**, **PointsOnTheCircle (MM97, 2018-01-25)** — [competitiveprogramming.info TopCoder marathon index](https://competitiveprogramming.info/topcoder/marathon)
- TSP/routing: AntiTravelingSalesperson (MM74, 2011-10), RobotRouting (MM16/TCO07 R4), Navigator (TCO07 Finals), LawnMowing (TCO15 Final), StarTraveller (TCO16 R2), TerrainCrossing (TCO16 R3), WanderingTheCity (MM91), CrossStitch (MM93), TrucksAndCouriers (MM102, 2018-09), RoadNetwork (TCO19 MM109), "Vehicle Routing Problem: Relay" and the "2nd/3rd Vehicle Routing Problem" (2019), "Capacitated Vehicle Routing" rounds (2021) — [competitiveprogramming.info](https://competitiveprogramming.info/topcoder/marathon)
- Scheduling: ProcessorScheduling (AMD Threadfest 1, 2008), FactoryManager (MM32), LiftScheduler (MM33), TrafficTiming (MM22), **OptimalScheduling (TCO11 Championship Round, 2011-09-26)**, LoadBalance (2012), ContestOrganizer (TCO19 R2), SoccerTournament (MM121, 2020-10) — [competitiveprogramming.info](https://competitiveprogramming.info/topcoder/marathon)
- The archive has no problem whose name clearly signals precedence constraints — [competitiveprogramming.info](https://competitiveprogramming.info/topcoder/marathon)

**MM97 PointsOnTheCircle** (a pure permutation problem): implement `permute(m)` on an adjacency matrix and return a label assignment for points placed clockwise on a circle, to minimise total line length. N is 20–200 — [TopCoder MM97 challenge page](https://www.topcoder.com/challenges/17063)

**MM94 ConnectedComponent** (a permutation problem): choose a single permutation applied to both the rows and the columns of an S×S matrix. The score is the sum of the elements of a connected nonzero region times √(region size) — [TopCoder MM94 challenge page](https://topcoder.com/challenges/16958)

**MM93 CrossStitch** (TSP reduction; winner **hakomo**; nika and mugurelionut credited for alternative approaches) — [TopCoder blog: Final Results of MM93](https://www.topcoder.com/blog/final-results-marathon-match-93):
- "all the solutions from the Top-10 use the Simulated Annealing (SA) technique". The task reduced to TSP, and the estimated heuristic-to-optimal gap was under 2%.
- Hard structure was handled by construction. Front-side stitches must be cell diagonals, so those edges are fixed and solutions only swap their endpoint orientation. Path-not-cycle is handled with zero-distance pseudo-vertices, which beat extra if-statements.
- Main move: 2-opt. hakomo restricted the first removed edge to length > 1 and chose the second edge from the neighbour list of vertex i+1 (about 29 neighbours on small boards, 17 on large).
- mugurelionut used an "alpha-neighbour" distance based on minimum-spanning-tree edges to build candidate lists.
- An exact forward DP changes edge directions without reordering. hakomo's version also allowed swapping two consecutive diagonals.
- Anneal a surrogate: "it is preferable to use the plain total length of the path" as the SA delta, not the problem's cubic score.
- A random initial state beat greedy starts for the author.

**TCO17 Marathon R1 (GraphDrawing, 2017-04-13 per the archive index)**: two competing metaheuristics, SA and spring-force methods. One leader computed a start with multidimensional scaling per connected component, then ran a multi-phase SA: a relaxed phase first, then an integral-coordinate phase — [TopCoder blog: TCO17 Marathon Round 1 analysis](https://www.topcoder.com/?p=19519)

**TCO17 marathon (nika won)**: the organiser's post says SA is "no longer a secret technique", so a longer contest would turn into a performance-tuning contest — [TopCoder blog: TCO17 Marathon Finalists Selected](https://www.topcoder.com/blog/tco17-marathon-finalists-selected)

**TCO18 Marathon R2 (CrystalLighting; nika won)**: SA was again strongest, and the winning margin came from optimising SA's inner operations. One competitor used tabu search instead. The forum also discussed a greedy-plus-reordering method — [TopCoder blog: TCO18 Marathon Round 2 analysis](https://www.topcoder-dev.com/blog/tco18-marathon-round-2-an-analysis/)

**MM100 SameColorPairs (kmyk, 1st)**: ran SA chunk by chunk on sub-boards (decomposition) and scored 1.000 on nearly all tests — [kmyk GitHub](https://github.com/kmyk/topcoder-marathon-match-100-same-color-pairs)

**Practitioner SA lessons** (B. Minaiev's blog, which uses a Psyho AtCoder Heuristic Contest solution as its reference implementation) — [Converging on Simulated Annealing](https://bminaiev.github.io/simulated-annealing):
- Geometric cooling. Tune `temp_end` first, then `temp_start`; the effects were roughly independent.
- Always keep the best state, not the last.
- On a 100-city TSP, many 0.2 s runs beat one long run: expected time to optimum was 15.8 s at 0.2 s/run, versus 33 s at 1 s and 153.8 s at 10 s. The author warns this may not hold for larger instances.
- Ceiling detection: a flat score-vs-time tail and near-zero late acceptance.
- Speed: 10M → 90M moves/s via O(1) deltas, checking the clock every 128 iterations, a cached temperature, and an xorshift RNG.
- The blog says almost every TopCoder Marathon or AHC winner probably used SA. The Codeforces repost says it was inspired by Psyho's Twitter thread — [Codeforces repost](https://codeforces.com/blog/entry/111647) (snippet-level)

TopCoder's own guide calls SA the most important marathon metaheuristic and recommends reading post-match forum threads and other competitors' code — [TopCoder: Approaching Marathon Match Task, Pt. 1](https://www.topcoder-dev.com/blog/approaching-marathon-match-task-pt-1/)

### Inferences
- For our problem, the MM93 recipe maps directly:
  1. Our "link-history proposals" are a learned candidate list. A structural candidate list such as **alpha-nearness on the asymmetric gain−0.002·risk matrix** (a 1-arborescence analogue of mugurelionut's MST alpha-nearness) is a cheap test of whether proposal quality, rather than move type, is the bottleneck.
  2. hakomo's "first removed edge must be bad" filter corresponds to regret-targeted proposals, which we already have.
  3. Since 16× time gives only +0.35%, the TCO17 "performance-tuning contest" lever is exhausted for us. Gains must come from search-space or neighbourhood changes, not speed.
- MM93's "anneal a surrogate, not the raw score" suggests trying SA on a linearised objective: replace log(Q+G) with G/(Q+G\*), re-linearised periodically around the incumbent G\*. Because log is monotone and concave, any gain would come from changed acceptance behaviour, so expect it to be small. Low priority.
- The TCO17 R1 relaxed→integral multi-phase SA is the same pattern as our soft-window penalty phase, so that idea is already in our solver.

### Gaps
- I found no write-ups or forum threads for Permute (MM26), PointsOnTheCircle (MM97), ConnectedComponent (MM94), OptimalScheduling (TCO11 Championship), LineUp (TCO19 R1), ContestOrganizer (TCO19 R2), SoccerTournament (MM121), TrucksAndCouriers (MM102), StarTraveller/TerrainCrossing (TCO16) or the 2019/2021 TopCoder VRP rounds. The TopCoder forums that hosted them are mostly offline or not search-indexed.
- I could not confirm whether MM26 "Permute" was a linear-ordering problem; searches conflated it with MM97's `permute` method.
- I found no Psyho, wleite, tomerun, ainu7 or Milanin write-up specific to an ordering or scheduling marathon. Psyho's general SA advice exists only indirectly, via the Minaiev blog and its Twitter-thread origin.

## Q2. Which past Codeforces optimization or marathon problems had ordering or scheduling structure, and which approaches won?

### Takeaway
The best-documented Codeforces marathon with routing, time and feasibility structure is the **VeeRoute Marathon (2016; Psyho 1st)**, a pickup/delivery routing problem with time and duty limits. Psyho used SA-style local search with seven move types over a time-bucketed state. mugurelionut used a **time-expanded network** whose paths are feasible by construction. Other Codeforces optimization rounds (the Yandex.Algorithm optimization track and the Huawei Honorcup Marathon) were found, but without accessible approach details.

### Cited Findings
- **VeeRoute Marathon (Codeforces, 2016)** — [Codeforces: VeeRoute Marathon is finished](https://codeforces.com/blog/entry/43797) (snippet-level; thread not readable):
  - Psyho's comments: he split the day into 30-minute slots and recorded which driver/order pairs were active in each slot. He used Mersenne Twister, which was still faster than `rand()`. He said tuning **seven different move types** was hard.
  - mugurelionut built a **time-expanded network** with (time, place) nodes and arcs for feasible pickup→drop-off sequences. For tractability he only checked that a path could end at a garage with drivers available, within 12 h of start and 9 h of travel.
  - The official results list Psyho's score as ≈488260.182.
- **"Solving Marathons and NP problems"** (an early Codeforces guide) lists SA, Lin–Kernighan, tabu search, GA and iterated local search as standard marathon methods. It notes that apart from the TCO qualifying rounds there were few pure optimization marathons at the time — [Codeforces blog 13539](https://codeforces.com/blog/entry/13539) (snippet-level)
- **Yandex.Algorithm optimization track**: Codeforces hosted announcements, e.g. "Yandex.Algorithm — Optimization track, round 1" — [mirror.codeforces.com](https://mirror.codeforces.com/blog/artmadar) (snippet-level). A search snippet says the 2018 optimization round's problem was prepared by Yandex's self-driving-car team — [Gassa's blog](https://codeforces.com/blog/entry/67025?locale=ru) (snippet-level; attribution of this snippet to this URL is uncertain).
- **Yandex Cup 2022 algorithm-track marathon**: a VRP-like "generalisation of TSP". One participant (placement not stated) used Google OR-Tools routing with distance and capacity dimensions — [Habr post 705582](https://habr.com/ru/post/705582)
- **Huawei Honorcup Marathon (2018)** was an unrated Codeforces marathon for individuals and teams of up to 3. Winners had to submit source code and a description of their solution. I found no problem statement or approach — [Codeforces announcement (mirror)](https://mirror.codeforces.com/blog/entry/61942)

### Inferences
- mugurelionut's time-expanded network transfers directly. Our position window [L, R] is a time window on a unit-time axis. A **layered graph with layers = positions 1..N and node (pos, agent) allowed only if L ≤ pos ≤ R** is the natural "feasible-by-construction" space. Any DP or beam search over this layered graph that also tracks DAG-predecessor satisfaction (the hard part) produces window-feasible sequences without penalties.
- Psyho's slot bucketing is a constant-factor trick. The more transferable lesson is his remark that seven move types were hard to tune: past about 5 move types, adaptive operator selection matters more than adding moves.

### Gaps
- I could not read any Codeforces "share your approach" thread in full (HTTP 403), and I did not use the bypass mirrors that appeared in search results.
- I found no VK Cup marathon round with ordering structure.
- I found no Kotlin Heroes optimization round; those rounds appear to be standard algorithmic problems, so I could not identify any "Kotlin-style optimization contest" with relevant structure.
- I did not find Yandex optimization winners' write-ups.

## Q3. Huawei Challenge / ICPC Challenge / Hash Code problems with scheduling or ordering plus constraints: what won (SA, LNS, beam, MIP, LKH)?

### Takeaway
The closest analogue is the **45th ICPC World Finals Challenge (Huawei, 2022): "Task Scheduling and Data Assignment"**. It schedules a DAG of tasks onto machines and disks to minimise makespan. Reported approaches were (i) greedy list scheduling (earliest finish, critical-path priority) and (ii) hill-climbing over an **indirect encoding** (task order + machine assignment + disk preference) decoded by a scheduler. Hash Code winners overwhelmingly used greedy construction with a carefully engineered scoring function, followed by randomised hill-climbing. Hash Code 2020 top teams searched over the library order and decoded an optimal assignment for each fixed order. I found no evidence that MIP or LKH won any of these.

### Cited Findings
**ICPC / Huawei challenges (chronological)**
- **NERC Huawei Cloud Scheduling Challenge (Dec 2020)**: over 8,000 participants from 38 countries. Simplified real Huawei Cloud scheduling problems, minimising two different cost functions with a trade-off — [Huawei news](https://www.huawei.com/en/news/2020/12/icpc-scheduling-algorithm-innovation). Andrey Tikhonov's explanation: move VMs from servers lacking the needed VMs to servers that have them (each VM moves at most twice), with randomised algorithms and optimisations run until the time limit — [Codeforces blog 85241](https://codeforces.com/blog/entry/85241) (snippet-level)
- **ICPC 2021 Huawei Challenge (May 26–30, 2021)**: a pure graph-theory formulation of compiler/runtime optimisation for big-data frameworks on multi-node clusters. I found no approach details — [Codeforces icpchuawei2021](https://codeforces.com/icpchuawei2021) (snippet-level)
- **45th ICPC WF Challenge (2022), "Task Scheduling and Data Assignment"**: assign DAG tasks to computing units and their data to memory disks to minimise makespan. A task reads its inputs from disks at start and writes its output to a disk at the end — [Codeforces blog 107590](https://codeforces.com/blog/entry/107590) (snippet-level). Reported approaches (same source, snippet-level):
  - Greedy: allocate each task to the machine where it finishes soonest, assign disks by data volume, and give faster disks to critical-path tasks. This placed 18th.
  - State = (task order, machine assignment, disk preference) with two hill-climbers. One takes 2 random tasks and gives them random disks and machines, keeping the change if the score is not worse.
  - A top write-up stressed that "the best solving method highly depends on the input" and linked a GitHub solution. I could not retrieve the link.
- **ICPC 2022 Online Challenge (Huawei)**: two problems with separate winners. I found no statements or approaches — [Codeforces blog 105097](https://codeforces.com/blog/entry/105097), [results blog 107690](https://codeforces.com/blog/entry/107690?mobile=false)
- **ICPC 2023 Online Challenge (Huawei)**: deterministic XR-frame scheduling over 5G, maximising successfully transmitted frames under transmission requirements, described as NP-hard. One participant's final approach was a simple greedy sorting frames ascending by TBS — [Codeforces blog 120925](https://codeforces.com/blog/entry/120925) (snippet-level); [ICPC 2023 Online Challenge page](https://u.icpc.global/2023onlinechallenge/)
- **ICPC 2026 Online Challenge 1 (Codeforces 2251A, Edge–Cloud Collaborative Scheduling of LLM inference)**: interactive and online. Top-100 write-ups describe hybrid policy-switching schedulers and an exact local "score oracle" matching the judge to ~1e-10. This is structurally unlike our offline permutation problem — [n-dlms/ICPC2026](https://github.com/n-dlms/ICPC2026), [EduardoTostesC repo](https://github.com/EduardoTostesC/icpc-2026-huawei-challenge-solution)

**Google Hash Code**
- A DeepMind study of all 2015–2022 qualification rounds: "Top teams tend to write scoring functions for a locally-optimal greedy search, often followed by randomised hill-climbing" — [arXiv 2411.19744](https://arxiv.org/html/2411.19744). The same study:
  - kept the backbone as "a greedy construction algorithm guided by a scoring function" and evolved only the scoring function, using FunSearch with Gemini 1.5 Flash;
  - beat the rank-1 team in 5 of 8 rounds (2015, 2018, 2020, 2021, 2022);
  - improved 2018 Self-driving rides *metropolis* from 3,528,556 at baseline to 12,296,845;
  - used local search only once (one testcase of 2020).
- **Hash Code 2019 qualification, Photo slideshow** (maximise the sum of a pairwise transition score over an ordering, i.e. a Hamiltonian path):
  - The 1st-in-Italy, 22nd-worldwide team used a greedy next-best-slide construction with a tag→photo inverted index to find candidates fast — [Medium (danieleratti)](https://medium.com/@danieleratti/how-we-placed-1st-in-italy-and-22nd-in-the-world-google-hashcode-2019-e59e52232b4e)
  - Other teams used greedy next-best transitions (one placed 3rd in the Extended Round) — [team-pithon](https://github.com/team-pithon/hash-code-2019); and stochastic hill-climbing that gets stuck in local optima — [lukasz-fiszer](https://github.com/lukasz-fiszer/Google-Hash-Code-2019)
  - A later academic paper used GA initialisation followed by iterated local search — [Springer 2023](https://link.springer.com/article/10.1007/s43069-023-00261-0)
- **Hash Code 2020 qualification, Book scanning** (order library sign-ups over time, then assign books):
  - A top-5 write-up says that "when the order of libraries to signup is fixed, there is a way to find the optimal way to send the books", followed by local optimisation of the order — [Medium (achille.nazaret)](https://medium.com/@achille.nazaret/hashcode-2020-1e1ef62e1229) (snippet-level; page 403)
  - An ILS-with-restarts solver also exists — [dritonalija/ils_book_scanning](https://github.com/dritonalija/ils_book_scanning)
- **Hash Code 2018 qualification, Self-driving rides** (VRP with earliest-start and latest-finish time windows):
  - Search snippets describe a top-15 team using a generalised greedy that assigns each vehicle non-overlapping rides, refined by ride-length weighting — [gist](https://gist.github.com/0b690ecc04db8a88a086a922029a7c1e) (snippet-level; attribution uncertain)
  - One team found that only plain SA finished in time, compared with an agent-based model — [Medium (plapadoo)](https://medium.com/plapadoo/lessons-learned-from-google-hash-code-9982e5e207d)

### Inferences
- The 45th WF "task order + preferences → decoder" design and the Hash Code 2020 "order + optimal assignment" design are the same idea. **Search over a priority/key space, and let a deterministic decoder enforce every hard constraint.**
  - For us the decoder would be a **serial schedule-generation scheme**: at position p, the eligible set is agents whose DAG predecessors are all placed and whose L ≤ p.
  - Any eligible agent with R = p is forced. More generally, use an "earliest-R-first if slack is zero" look-ahead check: the number of unplaced agents with R ≤ p+k must be ≤ k+1. Plus a budget check.
  - Among eligible agents, pick the maximum key, where the key = learned per-agent priority + λ·gain(last, a) − μ·risk(last, a) − ν·(Smith-ratio cost increment).
  - Every decoded child is feasible (or detectably infeasible early), which is exactly what EAX lacked.
- The Hash Code meta-lesson (arXiv 2411.19744) is that **the scoring function in the greedy decoder carries most of the value**. Tuning the decoder's weights (λ, μ, ν, per-agent offsets) by CMA-ES or SA in key space, then polishing the decoded sequence with our existing SA, is a cheap, testable pipeline.
- Hash Code 2019 is the closest public analogue to our G/E term: an ordering maximising consecutive-pair scores. Top teams there did not beat greedy-plus-candidate-index by much, which suggests our consecutive-pair component is probably already near-saturated. The remaining slack is more likely in the interaction between windows/DAG and the rank-one cost.

### Gaps
- I could not retrieve full Codeforces threads for the 45th WF Challenge, the 2020 NERC challenge, or the 2022/2023 Online Challenges, so ranks and handles of the hill-climbing and decoder approaches are unconfirmed.
- I found no evidence about MIP, LKH, beam search or LNS winning any Huawei/ICPC Challenge. That is absence of evidence, not evidence of absence.
- I did not research Hash Code finals with scheduling structure (e.g. 2021 Final "Software engineering at scale", 2022 Final "Santa tracker").

## Q4. Which recurring techniques got the last 0.3–1% after SA plateaued?

### Takeaway
The documented late-game levers are:
- **neighbourhood restriction and candidate lists** (hakomo, mugurelionut);
- **exact DP sub-solvers on a fixed order** (MM93);
- **annealing a smoother surrogate objective** (MM93);
- **multi-phase relaxed→exact annealing** (TCO17 R1);
- **decomposition / chunked SA** (kmyk MM100);
- **indirect encodings with a decoder** (45th WF, Hash Code 2020);
- **many short runs instead of one long run** (Minaiev; instance-dependent);
- raw speed, which our 16×-time experiment shows is exhausted.

### Cited Findings
- Candidate-restricted 2-opt (17–29 nearest neighbours) and MST alpha-nearness candidate lists were differentiators among MM93's top solutions — [TopCoder MM93 results](https://www.topcoder.com/blog/final-results-marathon-match-93)
- An exact forward DP that re-optimises orientations on a fixed visiting order, extended by hakomo with adjacent-pair swaps — [TopCoder MM93 results](https://www.topcoder.com/blog/final-results-marathon-match-93)
- Annealing on the plain path length rather than the nonlinear contest score was preferable — [TopCoder MM93 results](https://www.topcoder.com/blog/final-results-marathon-match-93)
- Multi-phase SA (MDS-initialised, relaxed phase then integral phase) — [TCO17 R1 analysis](https://www.topcoder.com/?p=19519)
- SA run chunk by chunk on sub-boards reached 1.000 on nearly all tests (MM100 winner) — [kmyk GitHub](https://github.com/kmyk/topcoder-marathon-match-100-same-color-pairs)
- Optimising SA inner operations was the winning margin in TCO18 R2 — [TCO18 R2 analysis](https://www.topcoder-dev.com/blog/tco18-marathon-round-2-an-analysis/). Long contests become performance-tuning contests — [TCO17 finalists post](https://www.topcoder.com/blog/tco17-marathon-finalists-selected)
- Short repeated runs beat one long run on a 100-city TSP (0.2 s runs reach the optimum ≈10× faster than 10 s runs). The author cautions that larger instances may favour longer runs — [Minaiev](https://bminaiev.github.io/simulated-annealing)
- Hash Code: greedy plus a scoring function plus randomised hill-climbing is the top-team pattern. Automatic search over the scoring function alone beat the rank-1 human team in 5 of 8 rounds — [arXiv 2411.19744](https://arxiv.org/html/2411.19744)
- Hill-climbing over (task order, machine, disk preference) with a scheduler decoder — [45th WF Challenge blog](https://codeforces.com/blog/entry/107590) (snippet-level). Fixed order → optimal assignment — [Hash Code 2020 top-5 write-up](https://medium.com/@achille.nazaret/hashcode-2020-1e1ef62e1229) (snippet-level)
- Tabu search was a viable alternative to SA in at least one top TCO18 R2 entry — [TCO18 R2 analysis](https://www.topcoder-dev.com/blog/tco18-marathon-round-2-an-analysis/)

### Inferences
Prioritised concrete transfers for our solver, given that time scaling is dead (+0.35% at 16×) and EAX failed on feasibility:
1. **Decoder-based outer search (highest expected value).**
   - Keep the current SA as the inner polisher.
   - Add an outer loop over a key vector (per-agent priority offsets plus 2–4 global weights). Decode with the serial schedule generator above, which handles windows, DAG and budget. Then run a short SA polish.
   - This changes the search space, which is the remaining lever when move-set tweaks are neutral (as our V9 results were). Use an elite pool: perturb keys of elite solutions, decode, polish, and replace the worst.
2. **Feasibility-aware recombination instead of raw EAX.**
   - Use the decoder as the crossover operator: at each step prefer the successor that one of the parents uses after the current agent (common edges first, then either parent's), subject to the decoder's eligibility test.
   - This is "EAX by construction", and children are feasible by design. It is my synthesis, not something a contest winner documented.
3. **Exact DP on a fixed backbone (MM93-style).**
   - Our DP segment operators already do this locally. The extension is a DP over the **whole sequence** with a restricted reordering, e.g. each agent may move at most k positions (Balas–Simonetti-style bounded-displacement DP; that literature was not verified in this session).
   - It also enforces windows, since windows are themselves displacement limits. Practical for k ≈ 6–8 at N = 500 when the state is position × set of "displaced" agents.
4. **Many short annealing restarts from an elite pool versus one long run.** Our 16×/64× numbers suggest one long trajectory is converging to a single funnel. Testing 8–16 short runs plus elite recombination at the same total budget is cheap.
5. **Alpha-nearness / 1-arborescence candidate lists** to replace or augment link-history proposals (MM93 mugurelionut).
6. **Decomposition (kmyk MM100):** SA restricted to a sliding window of positions with frozen boundaries, with re-optimisation at higher effective temperature inside the window. This approximates our block DP but with stochastic moves.

### Gaps
- No source quantified how much (in %) each late-game technique contributed in the contests above.
- I found no contest write-up documenting kick/perturbation ILS or ejection chains as the final differentiator in an ordering marathon.
- The Balas–Simonetti DP mention is from general OR knowledge and was not verified in this session.

## Q5. How did top finishers handle hard feasibility constraints (precedence, time windows) inside local search?

### Takeaway
The documented patterns, roughly in order of how often they appear:
1. **Feasible by construction**: freeze forced structure and only search the free part (MM93); use a time-expanded network whose paths are feasible (mugurelionut, VeeRoute).
2. **Indirect encoding with a feasibility-enforcing decoder** (45th WF Challenge; Hash Code 2020; most Hash Code greedy backbones).
3. **Relaxation phase followed by an exact or integral phase** (TCO17 R1), which is the analogue of a penalty phase.

I found no documented case of a winner using a penalty-only approach for hard precedence or window constraints in these contests.

### Cited Findings
- MM93: required diagonal edges were kept fixed. Solutions only swapped endpoint orientation, and pseudo-vertices handled the path start/end, so infeasible tours were never generated — [TopCoder MM93 results](https://www.topcoder.com/blog/final-results-marathon-match-93)
- VeeRoute Marathon:
  - mugurelionut's time-expanded network had arcs only for feasible pickup→drop-off sequences, plus a cheap end-of-day feasibility check (garage reachable within 12 h of start and 9 h of travel) — [Codeforces blog 43797](https://codeforces.com/blog/entry/43797) (snippet-level)
  - Psyho used per-30-minute-slot activity tables to make the time-feasibility checks of his seven move types fast — [same thread](https://codeforces.com/blog/entry/43797) (snippet-level)
- 45th WF Challenge: the state was (task order, machine assignment, disk preference) and a scheduler decoded it, so DAG precedence was respected by the decoder rather than by the moves — [Codeforces blog 107590](https://codeforces.com/blog/entry/107590) (snippet-level)
- Hash Code 2020: fixing the library order and computing the optimal book assignment for it — [Medium top-5 write-up](https://medium.com/@achille.nazaret/hashcode-2020-1e1ef62e1229) (snippet-level)
- Hash Code generally: the backbone is a greedy construction whose scoring function picks among feasible next steps — [arXiv 2411.19744](https://arxiv.org/html/2411.19744)
- TCO17 R1: SA first in a relaxed (continuous) space, then in the exact integral space — [TCO17 R1 analysis](https://www.topcoder.com/?p=19519)

### Inferences
- Our solver currently mixes three of these: feasible-only moves (DAG and window checks on rotations, swaps and blocks), a soft-window penalty phase, and DP segment operators. The one family we have **not** tried is the **decoder / indirect-encoding** family, the one the most constraint-heavy contest (the 45th WF DAG scheduling challenge) used.
- The EAX failure (93–98% infeasible children) is exactly what the literature-free contest consensus avoids: recombination in the direct permutation space under hard precedence and windows. Contest winners recombine (if at all) in a key space, or rebuild children with a decoder.
- Practical decoder details for our constraints:
  - Maintain in-degree counters for the DAG.
  - Keep a min-heap of unplaced agents by R for deadline forcing, and a bucket of agents by L for release.
  - Run a Hall-type slack check: for all k, the number of unplaced agents with R ≤ p+k must be ≤ k+1, which is O(N) incremental.
  - Keep a running Cost for budget pruning.
  - Decode cost is O(N log N) per child, so about 10⁴–10⁵ decodes fit in 5 s at N = 500.

### Gaps
- I found no contest write-up that explicitly compares penalty versus repair versus decoder on the same problem.
- I found no write-up handling **both** a precedence DAG and position windows together. That combination appears unique to our problem among the contests surveyed.

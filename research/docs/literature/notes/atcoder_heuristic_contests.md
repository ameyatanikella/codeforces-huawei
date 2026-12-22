# AtCoder Heuristic Contests (AHC) and AtCoder long contests similar to our ordering/routing problem, and what their top finishers used

Scope note: I checked every AHC from AHC001 to AHC075 (2021-03 to 2026-11-29) and the sponsored or long contests I could find on AtCoder: HTTF/Future, Asprova, Hitachi-Hokudai, Masters, AWTF and Toyota finals. For each I read the problem statement's opening, then looked for top-finisher write-ups on the most similar ones. I did not search for or use anything about Codeforces 2291A.

Our problem, for comparison: choose a permutation of N ≤ 500 agents. The objective is log(Q+G) − Cost/B − 0.002·E. G and E are asymmetric consecutive-pair sums, and Cost is a rank-one linear-ordering cost. The hard constraints are a precedence DAG, a position window per agent, and a budget.

---

## Q1. Which AHC / AtCoder long contests have ordering, permutation, TSP-like routing, pickup-delivery precedence or time/position-window structure?

### Takeaway
About a dozen AtCoder contests have real ordering, routing or precedence structure. The closest to ours are:
- **AHC062 "King's Tour" (2026)**: a Hamiltonian path that maximises Σ k·A. That is a rank-one, position-weighted ordering cost under a hard adjacency constraint.
- **AHC006 "Food Delivery" (2021)**: a pickup-and-delivery TSP with precedence.
- **AHC028 "Lucky Words" (2024)**: an asymmetric TSP over words.
- **AHC059 "Stack to Match Pairs" (2026)**: an order with precedence-like feasibility.
- **AHC055 "Weakpoint" (2025)**: an order of box openings with asymmetric pairwise effects and availability precedence.
- **HTTF 2022 qual "Project Leader" (2021)**: a precedence DAG.
- **AHC049 "Durability-Constrained Transport" (2025)**: a weight-above-you cost, which is close to rank-one.

The ALE-Bench taxonomy labels every AHC "Routing" problem as solved at the top with SA (sometimes plus DP). None is labelled with beam search.

### Cited Findings
**Master list.** Relevance to us: H = high, M = medium, L = low. Statement links are the official task pages.

| Contest (start date, sponsor) | Problem | Structure | Rel. |
|---|---|---|---|
| AHC062 (2026-03-14, UNIQUE VISION) | King's Tour | Visit all N² = 40,000 cells once, with consecutive cells king-adjacent. Maximise Σ_k k·A_{i_k,j_k}. Start and end are free. — [statement](https://atcoder.jp/contests/ahc062/tasks/ahc062_a) | **H** |
| AHC006 (2021-11-14, Kyocera, 4 h) | Food Delivery | Choose 50 of 1000 orders. Build a route from the office that visits each pickup before its delivery. Minimise length. — [statement](https://atcoder.jp/contests/ahc006/tasks/ahc006_a); 2 s TL, pickup-delivery routing — [ALE-Bench](https://arxiv.org/html/2506.09050) | **H** |
| AHC028 (2024-01-13, ALGO ARTIS, 4 h) | Lucky Words | Type all words on a key grid. Choose the word order, then the key path. The cost is asymmetric because word overlaps are directional. — [statement](https://atcoder.jp/contests/ahc028/tasks/ahc028_a) | **H** |
| AHC059 (2026-01-10) | Stack to Match Pairs | Collect paired cards into a deck. A pair cancels only when both are on top, which is a precedence-like feasibility rule. Minimise moves. — [statement](https://atcoder.jp/contests/ahc059/tasks/ahc059_a) | **H** |
| AHC055 (2025-10-19, RECRUIT Nihonbashi Half Marathon) | Weakpoint | Open N = 200 boxes. Weapon i becomes usable only after box i is opened, and its damage A_{w,b} is asymmetric. Minimise attacks. — [statement](https://atcoder.jp/contests/ahc055/tasks/ahc055_a) | **H** |
| HTTF 2022 qual (Nov 2021, FUTURE) | Project Leader | Assign 1000 tasks with a dependency DAG to 20 members of unknown skill. Minimise makespan. — [statement](https://atcoder.jp/contests/future-contest-2022-qual/tasks/future_contest_2022_qual_a) | **H** (precedence) |
| AHC049 (2025-06-21, Toyota 2025#3) | Durability-Constrained Transport | Carry boxes out in stacks. Each move, every box loses durability equal to the total weight stacked above it, and a box that reaches 0 means WA. Minimise moves. — [statement](https://atcoder.jp/contests/ahc049/tasks/ahc049_a) | **H/M** |
| AHC005 (2021-08-07, 4 h) | Patrolling | Build a closed tour from which every road cell is seen. TSP over roads. — [statement](https://atcoder.jp/contests/ahc005/tasks/ahc005_a) | M |
| AHC027 (2023-12-01, HTTF 2024) | Recurring Cleaning Route | Choose a periodic route minimising average dirt. The score is time-weighted. — [statement](https://atcoder.jp/contests/ahc027/tasks/ahc027_a) | M |
| AHC023 (2023-09-03, 10th Asprova) | Crops on Grid | Plant crops, each with its own planting (S) and harvest (D) turns, on a 20×20 grid with reachability constraints. This is scheduling with time windows. — [task list](https://atcoder.jp/contests/ahc023/tasks/asprocon10_a); [Shun_PI slides](https://speakerdeck.com/shun_pi/ahc023can-jia-ji-zan-ding-ban-shou-shu-kitu-duo-me) | M |
| AHC017 (2023-01-28, THIRD) | Road Repair | Assign edges to D days with at most K per day. Minimise the average shortest-path increase. — [statement](https://atcoder.jp/contests/ahc017/tasks/ahc017_a) | M (scheduling, not ordering) |
| Asprova 7 (c. Aug 2021) | Car Assembly Line | Choose the sequence of car types on a conveyor so that worker-station stoppages are minimised. — [statement](https://atcoder.jp/contests/asprocon7/tasks/asprocon7_a) | M (pure sequencing) |
| Hitachi-Hokudai 2022 | Scheduling of Agricultural Machinery Sharing (static and dynamic) | Scheduling and routing. Titles only were checked. — [contest](https://atcoder.jp/contests/hokudai-hitachi2022) | M (unverified) |
| AHC044 (2025-03-16) | Cleaning Up | Choose a_i, b_i so a deterministic rotation hits target counts. ALE-Bench labels it "Scheduling", solved with SA. — [statement](https://atcoder.jp/contests/ahc044/tasks/ahc044_a); [ALE-Bench](https://arxiv.org/html/2506.09050) | L |
| AHC002 (Walking on Tiles), AHC009 (Robust Memory of Commuting Routes) | path construction | ALE-Bench labels both "Routing". AHC002 top was SA; AHC009 top was SA plus DP. — [ALE-Bench](https://arxiv.org/html/2506.09050) | L |
| AHC026 (Stack of Boxes), AHC033 (Container Handling with Cranes), AHC064 (Non-Crossing Railcar Rearrangement), AHC034 (Leveling with a Dump Truck), AHC060 (Ice Cream Collection) | stack, crane and rail sequencing, truck routing | The tops used beam search or flow: AHC026 Beam+Evaluation, AHC033 Beam, AHC034 Flow. — [ALE-Bench](https://arxiv.org/html/2506.09050); statements for [AHC064](https://atcoder.jp/contests/ahc064/tasks/ahc064_a) and [AHC060](https://atcoder.jp/contests/ahc060/tasks/ahc060_a) | L |

- **No ordering structure (by title and statement)** — [AtCoder archive](https://atcoder.jp/contests/archive?lang=en&keyword=Heuristic); [Masters tasks](https://atcoder.jp/contests/masters-qual/tasks):
  - Masters Championship: qual "Smoothing by Swaps"; 2024 final "Windy Drone Control"; 2025 qual "Ore Rolling"; 2025 final "Cooperative Trash Sorting"; 2026 qual "Periodic Patrol Automata"; 2026 final "Copy-Paste Painting".
  - AWTF 2025 Heuristic "Group Commands and Wall Planning"; AWTF 2026 Heuristic "Brightness Control".
  - AHC065–075 (2026). Examples: AHC069 "Picnic" is online interval assignment; AHC074 "Layered Barcode Display"; AHC075 "Testcase Generation".
- **ALE-Bench Table A1** labels AHC002, 005, 006, 009, 027 and 028 as "Routing":
  - Top-level solutions: AHC002 SA; AHC005 SA; AHC006 SA; AHC009 SA+DP; AHC027 SA+Structure; AHC028 DP+SA.
  - "Scheduling": future-contest-2022-qual (Bayes, Evaluation) and AHC044 (SA).
  - No Routing or Scheduling row lists beam search.
  - Source: [ALE-Bench, arXiv 2506.09050, Table A1](https://arxiv.org/html/2506.09050)
- **A community spreadsheet of best-found write-ups** classifies:
  - AHC006 as "SA + greedy", with noimi 2nd.
  - AHC005 as SA, with phocom 5th.
  - AHC009 as SA + Dijkstra, with terry_u16 1st.
  - AHC023 as SA, with Shun_PI 4th.
  - AHC001 as multi-start LS + ILS, with hakomo 1st.
  - Source: [Google Sheet "AHC 解説 master"](https://docs.google.com/spreadsheets/d/16i1Z-151b2c3dmiPqPzkoMJp5_ilR83TJGNi6iioUPo)

### Inferences
- AHC062 is the closest analogue to our Cost term. Σ_k k·A_{i_k} equals Σ over ordered pairs (b before a) of 1·A_a. That is our rank-one cost with O_b ≡ 1 and PIN_a = A_a, maximised instead of minimised, under a hard Hamiltonian-adjacency constraint in place of our windows and DAG.
- AHC006 and AHC059 are the closest analogues to our precedence constraints.
- AHC028 is the closest to our asymmetric consecutive-pair G/E terms.

### Gaps
- I could not open the full AHC065–AHC075 statements beyond their opening paragraphs, so a 2026 problem with ordering structure deeper in its statement could have been missed.
- I did not read the Hitachi-Hokudai 2022 and Future 2021 qual ("カードの回収", card collection) statements in full, and found no top write-ups for them.

---

## Q2. What did the top finishers do on each of these contests (search, neighbourhoods, fast evaluation, constraint handling, temperature)?

### Takeaway
Top routing and sequencing solutions are almost always single-trajectory SA or hill climbing over the order, with cheap O(1)–O(n) deltas. The exceptions are the most relevant ones:
- **AHC062:** a structured DP construction beat SA by a wide margin.
- **AHC059:** ruin-and-recreate with exact greedy best-insertion plus record-to-record acceptance reached the 1st-place-equivalent score.
- **HTTF 2022:** soft critical-path priorities plus incremental re-evaluation in topological order handled the DAG.

Hard constraints are mostly handled with feasible-only moves or repair-by-insertion, not penalties.

### Cited Findings

**AHC062 King's Tour (Hamiltonian path, maximise Σ k·A)**
- **Top score:** 47,977,832,828. — [kaede2020](https://kaede2020.hatenablog.com/entry/2026/03/15/221001)
- **9th place, dokukuma: construction.**
  - Split the board into 4-cell-wide strips, each holding four independent paths.
  - A DP assigns smaller values to earlier path segments and larger values to later ones, and the segments are joined into one route that sweeps the board end to end twice.
  - All 8 rotations and reflections are tried.
  - — [dokukuma](https://dokukuma.hatenablog.com/entry/2026/04/02/123616)
- **9th place, dokukuma: SA results.**
  - SA with 1-point swap and 2-opt on top of the DP solution gained little. On a snake initial solution it also gained little, because that solution was "too locally strong".
  - Going from a 2-row to a 4-row DP lifted the score from about 46.5B (about 124th) to about 47.8B (3rd at that moment).
  - The author believes a 5-row DP would have reached about 7th.
  - — [dokukuma](https://dokukuma.hatenablog.com/entry/2026/04/02/123616)
- **154th place, kaede2020 (in-contest).**
  - Snake path plus 2×2 blocks: 39.99B. With swap and 2-opt hill climbing: 40.34B.
  - SA plus trying 4 corners helped a little. Multi-start lowered the score.
  - Warnsdorff-rule construction on a smoothed potential passed 41B.
  - — [kaede2020](https://kaede2020.hatenablog.com/entry/2026/03/15/221001)
- **kaede2020 (post-contest).** A go-and-return initial path plus swaps of same-column pairs that violated value order reached 46.28B. Adding lane swaps and short-range swaps reached 46.59B. — [kaede2020](https://kaede2020.hatenablog.com/entry/2026/03/15/221001)
- **125th place, shoyama.** A simple "just go and return" greedy was a strong, fast baseline. — [shoyama.jp](https://shoyama.jp/?p=999), via search summary

**AHC006 Food Delivery (pickup-and-delivery TSP)**
- **2nd place, noimi.** Their summary tweet says only "SA plus greedy" (焼きなましプラス貪欲だけ). — [noimi tweet](https://twitter.com/noimi_kyopro/status/1459838753967513610); [community sheet](https://docs.google.com/spreadsheets/d/16i1Z-151b2c3dmiPqPzkoMJp5_ilR83TJGNi6iioUPo)
- **13th place (perf. 2831), threecourse.**
  - SA move: remove a random order, add a random order, and insert it "best".
  - The pickup goes to its best position (2 × #orders choices); the delivery goes to the best position after the pickup, which keeps precedence by construction.
  - In hindsight, keeping per-position insertion gains with a running ("cumulative") maximum gives a truly best pickup-and-delivery pair insertion in O(#orders).
  - Ideas the author listed but did not implement: TSP "kicks", and speed-ups that avoid array copies.
  - — [threecourse](https://threecourse.hatenablog.com/entry/2021/11/17/234223)
- **19th place, shibh308.** Argument (angle) sort, then insertion SA run twice in different directions, then 1-point hill climbing. — [shibh308](https://shibh308.hatenablog.com/entry/2021/11/16/231259), via search summary
- **20th place, terry_u16.** Pure greedy reached the 2nd page of the standings; the author notes 2-opt SA would be advantageous. — [terry_u16](https://blog.terry-u16.net/entry/ahc006-for-beginners), via search summary
- **Teaching implementation (not a contest entry), kazu107/heuristic-lab.**
  - Neighbourhoods: swap the selected order set; move a point while keeping each pickup before its delivery; reverse a segment only where legal; reinsert a pickup-delivery pair at its best legal position.
  - — [kazu107/heuristic-lab](https://github.com/kazu107/heuristic-lab), via search summary

**AHC028 Lucky Words (asymmetric TSP over words)**
- **Prize ranks:** 1st yosupo, 2nd square1001, 3rd Shun_PI. — [AHC028 page](https://atcoder.jp/contests/ahc028?lang=ja), via search summary
- **Shun_PI's account.**
  - SA on the word visiting order with swap moves (O(1) to apply).
  - Precompute each word's minimum cost for fixed start and end key positions, and add word end positions to the SA state for fast scoring.
  - The author estimated that about 95% of the solution stays optimal after a swap, so SA was viable.
  - — [Shun_PI, 短期AHCで勝つためのテクニック](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- **terry_u16's commentary slides.**
  - Beam search first, then SA over word order. A DP on (prefix length, key cell) gives the optimal path for a fixed string.
  - Moves: remove a few adjacent words and reinsert them elsewhere; cut at random points and swap blocks; insertion guided by pair affinity f(t_i,t_j) = base(t_i) + base(t_j) − base(t_i t_j), with the affinity sum tracked in O(1).
  - The beam evaluation used per-word base costs instead of raw path cost, to avoid favouring nearby words.
  - Words are merged when overlap saves more than a tuned threshold.
  - The slide text is partly garbled, so details are uncertain.
  - — [terry_u16 AHC028 解説](https://speakerdeck.com/terryu16/ahc028jie-shuo)

**AHC005 Patrolling (TSP over road segments)**
- **5th place, phocom.**
  - SA on the "edge visiting order", treating each straight road as a vertex.
  - Precompute, for each cell and each edge, the nearest entry cell and its travel time, so one score evaluation is an O(#edges) re-simulation.
  - Moves: 2-point swap, segment reverse and 1-point remove-and-insert, in a 1:1:1 ratio.
  - — [phocom tweet](https://twitter.com/_phocom/status/1423964300905910274)
- **9th place, assy.**
  - SA on passage order with 2-opt only.
  - Full re-evaluation each step, about 2M transitions; linear cooling worked best.
  - A shortest-path pass between consecutive passages at the end added only about 0.2%.
  - — [assy](https://assy.hatenablog.jp/entry/2021/08/08/000925)

**AHC059 Stack to Match Pairs (sequencing with precedence-like feasibility)**
- **2nd-place solution (official user editorial).** It used no DP or beam search.
  - State: a permutation of card-take operations that is always feasible.
  - Repair: each removed pair's two cards are inserted greedily at the feasible positions that minimise moves, found in O(|p|).
  - Destroy: remove a random contiguous segment of about 15 operations plus their paired cards, then reinsert in random order.
  - Results: hill climbing (about 35k iterations) gave 2,300,629, the 2nd-place equivalent. Record-to-record travel (accept if within θ = 2 of the best) gave 2,301,784, the 1st-place equivalent.
  - The author likens the problem to vehicle routing, where large neighbourhood search is standard.
  - — [AHC059 editorial 15052](https://atcoder.jp/contests/ahc059/editorial/15052)

**AHC055 Weakpoint (order of box openings with asymmetric pairwise damage)**
- **14th place, miiitomi.**
  - Greedy initial solution, then about 40M SA iterations.
  - Move 1 (75%): retarget weapon w's k-th attack to box t, allowed only if open-order o_w < o_t (feasible-only), with an O(1)-ish delta.
  - Move 2 (25%): swap two boxes' opening order if still feasible. This does not change the score; it is a plateau move that unlocks later Move-1 options.
  - — [AHC055 editorial 14266](https://atcoder.jp/contests/ahc055/editorial/14266)
- **Other participants.**
  - 31st place: the order "need not be fixed in advance, only needs to remain valid".
  - Others: hill climbing on the opening order, or 2-point swap of the order plus re-simulation.
  - — [nurupo0723](https://note.com/nurupo0723/n/n9dff4dd66b7b), via search summary

**HTTF 2022 qual, Project Leader (precedence DAG scheduling)**
- **1st place (6.376M), contramundum (eivour).**
  - **Priority:** a soft critical path. Path lengths use logsumexp with κ ≈ 25 in place of max, in forward and backward DPs. The backward value, the time from a task's finish to the end, is the priority.
  - **Initial solution:** greedy earliest-finish insertion in priority order.
  - **Search:** hill climbing over three move types in deterministic sweeps, which beat random sampling.
  - **Incremental evaluation:** after a change, mark affected tasks by DFS and recompute only them in topological order. Work in exp space (e^{a/κ}) to avoid repeated log/exp calls.
  - **Time management:** stop estimation at 2.6 s of 3 s; fall back to the greedy result after 2.95 s.
  - **Other top entries:** some ignored dependencies at high R and solved an LP or min-cost flow.
  - — [contramundum Qiita](https://qiita.com/contramundum/items/52609b5a4c943bc6a275)

**AHC049 Durability-Constrained Transport**
- **SA editorial (about 1.85M in contest, over 1.87M after).**
  - State: a partition of boxes into trips ("groups"), averaging about 4.5–5 boxes each.
  - Moves: move one box between groups; swap two boxes; swap the tails of two groups (cross-exchange, +2,000).
  - Fast evaluation: rescore backward from the exit incrementally (+1,000).
  - Pre-filter: compute the cheap travel-distance delta first and skip moves worsening it by ≥ 3 (+5,500).
  - Relaxing a self-imposed sorted-weight rule enlarged the reachable states (+3,000). Removing divisions and modulos also helped (+1,000).
  - — [AHC049 editorial 13384](https://atcoder.jp/contests/ahc049/editorial/13384)

**AHC027 Recurring Cleaning Route**
- **6th place, terry_u16.**
  - **Relaxation:** treat cleaning times as continuous. This shows cell frequency should be ∝ √dirt, which the author rounded to powers of 2.
  - **Banded construction:** add cells from high to low dirtiness bands, each by farthest-first greedy insertion plus SA over the sequence. Moves: single remove-and-reinsert, block remove-and-reinsert, 2-opt.
  - **Route SA:** insert or delete waypoints and reconnect with randomized Dijkstra. Full rescore, no delta; the author believes a fast delta would have helped.
  - — [terry_u16 HTTF2024](https://blog.terry-u16.net/entry/httf2024)

**AHC023 Crops on Grid (time windows)**
- **4th place, Shun_PI.**
  - Moved from a corridor-and-group greedy (plateau about 41–42M) to SA over per-turn harvest regions.
  - Moves: add or remove one cell; only affected crops are reassigned.
  - Feasibility (connectivity) is kept by allowing only non-articulation removals. Checking this with a local 3×3 test instead of LowLink was a major speed-up.
  - Periodic full re-optimisation of assignments; move weights biased toward additions; about 10M precomputed random numbers.
  - The author attributes the gap to the top three to about 5M versus about 15M iterations.
  - — [Shun_PI AHC023](https://speakerdeck.com/shun_pi/ahc023can-jia-ji-zan-ding-ban-shou-shu-kitu-duo-me)

**AHC017 Road Repair**
- **Psyho (rank not stated in his approach.md).**
  - Greedy edge-to-day assignment with a hand-shaped evaluation, then random-move hill climbing.
  - Dynamic Dijkstra for one-edge changes.
  - Multi-fidelity filtering: score candidate days with few source vertices, keep 5, raise accuracy, keep 4, and so on.
  - Time-scaling ablation (relative score, 1000 seeds): base 99.370; 2× TL 99.623; 4× 99.805; 8× 99.958; 0.5× 98.678.
  - — [Psyho AHC017 approach.md](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/ahc017/approach.md)

**Asprova 7, Car Assembly Line (pure sequencing)**
- **29th place, jupiro.**
  - Final method: greedy, placing each car to minimise the stoppage of the last two cars.
  - Periodic sequences with the 1..m block annealed reached about 96.5M, but the author judged it a dead end.
  - Delta evaluation for swaps was not worked out. Simulating only the first few busy lanes sped up evaluation.
  - Beam search was not clearly better.
  - — [jupiro](https://jupiro.hatenablog.com/entry/2021/08/15/220037)

**Temperature schedules seen**
- Exponential t = t_start·(t_final/t_start)^progress is called "the best starting point in almost all cases"; aim for an acceptance rate that falls slowly. — [Psyho thread #12–13](https://threadreaderapp.com/thread/1605570944537280512.html)
- Linear cooling was best in AHC005 9th. — [assy](https://assy.hatenablog.jp/entry/2021/08/08/000925)
- Record-to-record travel with a fixed θ took AHC059 from the 2nd- to the 1st-place-equivalent score. — [AHC059 editorial](https://atcoder.jp/contests/ahc059/editorial/15052)

### Inferences
- In AHC062 the generic "SA with swap and 2-opt" pipeline stalled around 40–41B. The top was about 48B, roughly 17–19% higher, and the gap was closed by structural DP construction, not by more SA. Our observation that 16× more time gives only +0.35% fits the same pattern: the neighbourhood, not the time budget, is what limits us.
- Precedence was handled in feasible space every time:
  - AHC006: insert the delivery after the pickup.
  - AHC055: allow a move only if o_w < o_t.
  - AHC059: repair by feasible best insertion.
  - HTTF 2022: recompute in topological order.
- No top write-up I found used a penalty for precedence. Penalties appear only for soft, collision-type constraints (Psyho #15a).

### Gaps
- I found no full write-ups for the 1st–3rd places of AHC006, AHC028 (yosupo), AHC062 or AHC055. The best-documented results are 2nd (AHC006, one line), 4th–14th and post-contest analyses.
- No top write-up was found for Asprova 7 or Hitachi-Hokudai 2022.
- Exact temperature values were rarely published.

---

## Q3. Which tricks recur in top AHC write-ups for getting past a plain-SA plateau?

### Takeaway
The recurring tricks, in rough order of how often they appear:
1. Faster or partial evaluation, including early rejection with a pre-drawn acceptance threshold and cheap pre-filters.
2. Richer structural moves: block or tail exchange, segment remove-and-reinsert, and ruin-and-recreate with exact best insertion.
3. Plateau-crossing neutral moves.
4. Dropping self-imposed restrictions so more states are reachable.
5. Objective shaping or relaxation, such as soft-max critical paths, base-cost evaluation, and continuous relaxation.
6. Alternative acceptance rules: RRT, or hill climbing with deterministic sweeps.
7. Structured or DP construction that SA cannot reach.

Multi-start, kicks and GA are rarely what wins at AHC time scales.

### Cited Findings
- **Psyho's tips.**
  - Plain SA with fast dynamic evaluation is almost always better than GA, tabu or ACO (#10–11).
  - For local optima, try very high temperatures, more complex transitions, and "rarely" kicks, soft restarts (reset the temperature, keep the solution) or multiple runs (#14).
  - For many invalid states, use a penalty whose weight ramps from 0 to very large (#15a), or many short high-temperature SA runs on partial sub-solutions (#15b).
  - Use a separate acceptance function per transition type when mixing simple and complex moves (#19).
  - Always return the best solution seen, which allows a higher final temperature (#18).
  - Use pruning or early exits when a transition clearly ruins the score (#68).
  - Make sure the RNG, exp and timer calls are not the bottleneck (#16, #67).
  - — [Psyho thread (Thread Reader)](https://threadreaderapp.com/thread/1605570944537280512.html)
- **Pre-drawn threshold with early exit.** Rewrite acceptance as Δ ≥ T·log(u). Draw u before evaluating, so evaluation can stop as soon as the running delta can no longer reach the threshold. — [not522, Qiita](https://qiita.com/not522/items/cd20b87157d15850d31c), via search summary
- **Cheap pre-filter.** Reject on the cheap component of the delta before computing the expensive one; this gave +5,500 in AHC049. — [AHC049 editorial](https://atcoder.jp/contests/ahc049/editorial/13384)
- **Multi-fidelity candidate filtering.** Approximate evaluation to shortlist candidates, then exact evaluation only on the survivors. — [Psyho AHC017](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/ahc017/approach.md)
- **Ruin-and-recreate.** Remove about 15 consecutive operations, reinsert them with an O(n) greedy best insertion that keeps feasibility, and accept with RRT (θ = 2). This turned a 2nd-place hill climber into the 1st-place-equivalent score. — [AHC059 editorial](https://atcoder.jp/contests/ahc059/editorial/15052)
- **Block and tail exchanges.**
  - Tail swap between two routes ("very strong", +2,000). — [AHC049](https://atcoder.jp/contests/ahc049/editorial/13384)
  - Cut-and-swap blocks, and adjacent-block remove-and-reinsert. — [AHC028 terry slides](https://speakerdeck.com/terryu16/ahc028jie-shuo)
  - Block remove-and-reinsert plus 2-opt. — [AHC027 terry](https://blog.terry-u16.net/entry/httf2024)
- **Affinity-guided insertion.** Low acceptance rates were fixed by proposing insertions next to high-affinity partners, with the affinity sum tracked in O(1). — [AHC028 terry slides](https://speakerdeck.com/terryu16/ahc028jie-shuo)
- **Neutral plateau moves.** Swapping the opening order leaves the score unchanged but makes other moves feasible. — [AHC055 miiitomi](https://atcoder.jp/contests/ahc055/editorial/14266)
- **Removing self-imposed restrictions.** Dropping a sorted-weight rule gave +3,000 (AHC049). — [AHC049](https://atcoder.jp/contests/ahc049/editorial/13384) Shun_PI's guidance: "fast neighbourhood + fast evaluation with no self-imposed constraints" is the strongest SA baseline, and when SA's ceiling is unreachable, allow passing through forbidden states with a penalty. — [Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- **"Context" test for SA versus beam search.** If over 99% of a solution stays optimal after a move, SA is nearly certain to be right; about 90% is the borderline. Across 16 short AHCs to May 2024, the top method was SA 9 times, beam search 2, greedy 2 and Monte Carlo 3. — [Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- **Periodic global re-optimisation of a sub-decision inside SA.** In AHC023, crop assignments were periodically re-optimised in full while SA changed regions. — [Shun_PI AHC023](https://speakerdeck.com/shun_pi/ahc023can-jia-ji-zan-ding-ban-shou-shu-kitu-duo-me)
- **Deterministic sweeps of moves** beat random sampling of moves in the HTTF 2022 winner's hill climber. — [contramundum](https://qiita.com/contramundum/items/52609b5a4c943bc6a275)
- **Multi-start versus one long run.**
  - Multi-start lowered the score in AHC062. — [kaede2020](https://kaede2020.hatenablog.com/entry/2026/03/15/221001)
  - Psyho lists multiple runs as a rarely useful escape (#14). — [Psyho](https://threadreaderapp.com/thread/1605570944537280512.html)
  - The AHC001 winner used multi-start local search plus ILS, on a packing problem. — [community sheet](https://docs.google.com/spreadsheets/d/16i1Z-151b2c3dmiPqPzkoMJp5_ilR83TJGNi6iioUPo)
- **GA / EAX.**
  - All four teams that reached the best score in Kaggle Santa 2022, a constrained TSP, used GA. One was GA-EAX-restart with a penalty function enforcing the constraints.
  - nagiss attributes this to runtimes of months; with AHC runtimes of seconds, SA or beam search dominates. Designing a crossover is hard, and scoring children fast is hard.
  - ILS (hill climbing with kicks) is competitive and avoids tuning a temperature schedule.
  - — [nagiss, サンタとAHCと遺伝的アルゴリズム](https://speakerdeck.com/nagiss/santatoahctoyi-chuan-de-arugorizumu)
- **Kicks.** The TSP double-bridge kick was listed as an unimplemented idea in AHC006 13th. — [threecourse](https://threecourse.hatenablog.com/entry/2021/11/17/234223) I found no top AHC ordering write-up that credits kicks for a gain.

### Inferences
- Our EAX failure, with 93–98% of children infeasible, matches nagiss's analysis: crossover is hard to design under constraints, and GA pays off only with very long runs. The AHC-proven substitute for "big jumps" is ruin-and-recreate with feasible best insertion (AHC059), not GA.
- RRT or threshold acceptance is a cheap A/B test against our SA acceptance. It is the one acceptance change with a documented first-place effect in an ordering problem.

### Gaps
- I found no controlled AHC study comparing one long run with K independent runs on an ordering problem. The evidence is anecdotal: AHC062 negative, AHC001 positive.
- I found no published double-bridge result in AHC.

---

## Q4. Are there AHC problems whose score has a log or ratio of sums, or a quadratic / rank-one ordering cost? How did competitors handle non-separable objectives?

### Takeaway
No AHC I found has a log(Q+G)-type score. Several have rank-one or quadratic ordering costs:
- **AHC062:** Σ k·A, exactly a rank-one linear-ordering cost.
- **AHC049:** durability lost to the weight stacked above.
- **AHC027:** time-weighted dirt.

Competitors handled non-separability in four ways:
1. Exploiting exact structure with DP (AHC062 strips; AHC028 path given order).
2. Smoothing max-type objectives (logsumexp in HTTF 2022).
3. Solving a continuous relaxation to set targets (AHC027's √d rule).
4. Using a proxy evaluation that is separable or incremental (AHC028 base costs; AHC017 shaped greedy evaluation).

### Cited Findings
- **AHC062.**
  - Score = Σ_k k·A over a Hamiltonian king-move path, maximised. — [statement](https://atcoder.jp/contests/ahc062/tasks/ahc062_a)
  - The strongest documented approach is a DP over 4-wide strips that puts low values early and high values late within each strip, chained into a two-sweep route. SA on top added little. — [dokukuma](https://dokukuma.hatenablog.com/entry/2026/04/02/123616)
- **AHC049.** Box i loses Σ_{j above i} w_j durability per move. — [statement](https://atcoder.jp/contests/ahc049/tasks/ahc049_a) The SA carries a running total of distance × weight backward from the exit for incremental scoring. — [AHC049 editorial](https://atcoder.jp/contests/ahc049/editorial/13384)
- **HTTF 2022 qual.** The makespan objective (max over paths) was replaced by logsumexp (κ ≈ 25), which keeps it a semiring so longest-path DPs still apply, and computed in exp space to avoid log and exp in the inner loop. — [contramundum](https://qiita.com/contramundum/items/52609b5a4c943bc6a275)
- **AHC027.** A continuous relaxation gave target frequencies ∝ √d, used to stage construction by dirtiness band. — [terry_u16](https://blog.terry-u16.net/entry/httf2024)
- **AHC028.** The beam evaluation used per-word base costs instead of raw path cost, because raw cost biased toward nearby words. — [terry_u16 slides](https://speakerdeck.com/terryu16/ahc028jie-shuo)
- **AHC017.** The greedy used a hand-shaped evaluation, added frustration × (1 − 0.3·(edges_left/M)^3.5·(day_edges_left/K)^12) × bonus, to spread work evenly early. — [Psyho AHC017](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/ahc017/approach.md)
- **AHC017 score form.** The score is an average of ratio-like frustration terms, f_k = Σ(d_k − d)/(N(N−1)), a non-separable function of the schedule. — [statement](https://atcoder.jp/contests/ahc017/tasks/ahc017_a)

### Inferences
- AHC062 reframes our Cost term. With O_b ≡ 1, the optimum without adjacency is plain sorting by A (Smith's rule), and adjacency forces a compromise. Winners kept a sorted-by-value macro structure (outbound and return sweeps) and used DP to decide locally which cells go out and which come back.
  - The analogue for us: build a skeleton from Smith's ratio order, then run a DP or assignment over a small number of "lanes" or interleavings that trades G and E (adjacency) against Cost, within windows and the DAG. Then polish with SA.
  - This differs from our current SA-from-anywhere approach.
- log(Q+G) can be handled like HTTF 2022's logsumexp: keep the running G, use ΔF = log1p(ΔG/(Q+G)) exactly (O(1)), and pre-draw the acceptance threshold so the Cost/E parts can short-circuit.
- A Lagrangian penalty λ·Cost on the budget, in the spirit of AHC027's relaxation-driven targets, could let the search cross infeasible-budget regions, with λ tuned per instance.

### Gaps
- I found no AHC with an explicit log-of-sum or ratio-of-sums objective over an ordering, and no AHC write-up on handling a budget constraint Cost ≤ B on a rank-one cost.

---

## Q5 (synthesis). Which techniques could transfer concretely to our solver?

### Takeaway
The techniques with the best evidence that we have not already exhausted:
- **(a) Ruin-and-recreate.** Remove a contiguous segment, or a related set of agents, and reinsert each with an exact O(n) best insertion that respects the DAG, windows and budget. Accept with record-to-record travel. This moved AHC059 from 2nd to 1st.
- **(b) Structured DP construction.** Build a Smith-order skeleton with DP-chosen interleavings, as in AHC062, where DP construction beat SA by roughly 17–19%.
- **(c) Evaluation pruning.** Pre-drawn thresholds with early exit, and cheap-component pre-filters (AHC049 +5,500).
- **(d) Neutral or plateau moves and tail/block exchange.**

Kicks, multi-start and GA have weak or negative AHC evidence.

### Cited Findings
- **Exact O(n) best insertion under precedence**, using per-position gain arrays and a running maximum. — [threecourse AHC006](https://threecourse.hatenablog.com/entry/2021/11/17/234223) The AHC059 version runs in O(|p|) and preserves feasibility. — [AHC059 editorial](https://atcoder.jp/contests/ahc059/editorial/15052)
- **Ruin-and-recreate setup:** a segment of about 15, random reinsertion order, and RRT θ = 2 beating hill climbing. — [AHC059 editorial](https://atcoder.jp/contests/ahc059/editorial/15052)
- **DP-structured construction dominating SA polish** in a rank-one Hamiltonian-path objective. — [dokukuma AHC062](https://dokukuma.hatenablog.com/entry/2026/04/02/123616); [kaede2020 AHC062](https://kaede2020.hatenablog.com/entry/2026/03/15/221001)
- **Incremental DAG re-evaluation** by marking affected nodes and recomputing in topological order. — [contramundum HTTF2022](https://qiita.com/contramundum/items/52609b5a4c943bc6a275)
- **Neutral order-swap moves that unlock other moves.** — [AHC055 miiitomi](https://atcoder.jp/contests/ahc055/editorial/14266)
- **Separate acceptance per move type; best-so-far tracking; soft restarts.** — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- **Diminishing returns from more time are common even in winning solutions:** 8× TL gave +0.59 relative points in Psyho's AHC017. — [Psyho AHC017](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/ahc017/approach.md)

### Inferences
1. **LNS with exact repair.**
   - Ruin: a contiguous block of k ≈ 10–30 positions, or the k agents with the worst regret or link-history scores, or a DAG-connected cluster.
   - Recreate: insert agents one at a time in random or regret order at the best feasible position.
   - The per-position delta of the rank-one Cost is O(1) with prefix sums: inserting a at p adds O_a·Σ_{after p} PIN + PIN_a·Σ_{before p} O.
   - The G and E deltas are O(1) (three pair terms).
   - Precedence restricts p to (last predecessor, first successor).
   - Windows need a check that the shifted agents stay within [L,R]. Precompute prefix minima of slack (R_i − pos_i) and (pos_i − L_i) so each candidate is checked in O(1).
   - Accept with RRT against the best solution, or SA. This is the AHC059 recipe, and it moves many agents at once while staying feasible, which our EAX could not.
2. **Skeleton + DP (AHC062 lesson).**
   - Fix a "lane" decomposition, e.g. sort by the Smith ratio and cut into bands bounded by the windows.
   - DP over small groups or bands to choose the interleaving that maximises G − 0.002·E for a given Cost.
   - Use this as a periodic re-construction, then hand back to SA. Our existing DP segment operators can be reused as the DP engine.
3. **Cheaper rejection.** Draw u first, compute the needed threshold T·log(u), evaluate the cheapest delta component first (likely Cost via prefix sums, or the three-pair G delta), and stop early.
4. **Move-specific acceptance** (Psyho #19) for our block-rotation, Or-opt and dynasearch moves, plus soft restarts (reset temperature, keep the best) as a cheap test.
5. **Do not invest further in GA or crossover.** AHC and Kaggle evidence says GA needs months-long runs and constraint-aware penalties to pay off.

### Gaps
- None of the documented AHC ordering problems combines all three of our hard-constraint types (DAG, per-item position windows, budget). How well the AHC059 LNS recipe transfers when windows are tight is untested in the sources.
- No source quantifies LNS segment-size tuning beyond "about 15".

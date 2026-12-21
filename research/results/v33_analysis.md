# Multi-Agent Collaboration Routing • v33 experiments

**Keep v27b as the official reference.** Its 25 reported judge scores total 911.7276417861, leaving 2.2723582139 to reach 914. v33c is the first candidate I would test if another judge run is worth the risk. It improved all three full-time synthetic sets by small amounts. The uncertainty still includes a loss. The competition uses the last positive submission, so a weaker submission could replace the better result. Nothing was submitted.

The work starts from the readable v27b implementation. The compact v27b submission is the timed control. Earlier files are unchanged. The next available number in this workspace was v33. Each candidate is an independent change to v27b and uses the same scorer, order format, hard validity checks and default time setting. No candidate branches on the test number, generator identity or seed.

## What held up on new inputs

The standard set contains 25 synthetic cases. For the extra two sets, each of the 25 generator profiles got two new seeds. Those 50 inputs were excluded from development. The columns below are sums of paired point differences against the v27b run on those same inputs. The final column is a mean across sets, on a 25-test scale.

| Candidate | Standard | Fresh set 1 | Fresh set 2 | Mean per 25 |
|---|---:|---:|---:|---:|
| v33 • move a block across a misplaced agent | −0.05738 | — | — | — |
| v33b • regulate search using rank changes | +0.17888 | −0.06662 | +0.12015 | +0.07747 |
| v33c • price joint placement of neighboring agents | +0.06395 | +0.10418 | +0.07292 | +0.08035 |

The two new sets shared a common v27b control. On these 50 fresh inputs, v33c gained **0.17710 total**, with 20 wins, 17 losses and 13 ties. v33b gained 0.05354 total, with 16 wins, 20 losses and 14 ties. The extra tests matter because the initial standard run made v33b look considerably stronger.

| Full-time comparison | Cases | Wins / losses / ties | Gain part | Cost part | Risk part | Net per 25 | 95% bootstrap interval |
|---|---:|---:|---:|---:|---:|---:|---:|
| v33b vs v27b | 75 | 25 / 29 / 21 | +0.16178 | −0.02455 | −0.05976 | +0.07747 | [−0.032, +0.195] |
| v33c vs v27b | 75 | 29 / 27 / 19 | +0.32698 | −0.06171 | −0.18491 | +0.08035 | [−0.084, +0.253] |

Positive contributions help the final score. The v33c improvement came from gain. It gave back much of that benefit in risk and a smaller amount in cost. This tradeoff explains why I would keep v27b available.

For a case with points changing from p to q, let w = (q − p) / log(q / p), with w = p for a tie. Multiply the three changes in log quality, negative cost divided by budget, and negative 0.002 times risk by w. Their sum is exactly q − p. Calculations use recorded precision and compute quality by subtraction. The intervals resample the 25 generator profiles 10,000 times with replacement, keeping each profile's seeds together. They quantify variation among local profiles. They exclude generator mismatch and judge hardware differences.

### Separate reduced-time checks

| Candidate | Modeled cases | Change per 25 | Cases without a planted high-gain path | Change per 25 |
|---|---:|---:|---:|---:|
| v33 | 100 | −0.17745 | 40 | −0.07642 |
| v33b | 100 | +0.00423 | 20 | +0.11295 |
| v33c | 100 | +0.11301 | 20 | −0.58178 |

v33 also gained 0.22975 per 25 on 30 controlled cases, yet lost 0.08182 per 25 over all 170 cases at 2 seconds. That was enough evidence to drop it. v33b and v33c used a new panel at 1.95 seconds. On its 20 unplanted cases v33c gave up 0.81240 points per 25 in risk alone. That is the main robustness concern.

### Why raw local totals are unreliable

| Standard run | v20 | v27b | Candidate | Max candidate wall time | Max resident MiB |
|---|---:|---:|---:|---:|---:|
| v33 | 911.61376 | 912.88874 | 912.83136 | 4.8664 s | 26.14 |
| v33b | 911.51940 | 912.64343 | 912.82231 | 4.8207 s | 27.13 |
| v33c | 911.19806 | 912.52351 | 912.58747 | 4.8750 s | 26.19 |

The unchanged v27b moved by 0.36523 points across the standard runs, more than any of the three observed improvements. Its two fresh totals were 904.78437 and 907.96617. Fixed seeds do not fix how many moves fit into a time budget. A calibrated point forecast would require much stronger evidence that the synthetic and contest families respond similarly to algorithm changes. Adding the local improvement to 911.72764 would give false precision.

## How the candidates were derived

### 1. Check whether provisional scores can be recovered

I instrumented the original annealing loop on 25 synthetic cases with 1.8 seconds per instance. At 80% of annealing the sum of current scores was 918.604 while the best feasible sum was 912.133. Only about 16.3% of the sampled states in the preceding tenth had all positions in range. The best feasible sum reached 912.225 at 90% and 912.230 at the final sample before the closing stages. A high provisional score can disappear when agents are moved inside their windows.

To measure how much of that apparent improvement could be recovered, I saved 4,628 promising states with window violations in a separate run. An offline dynamic program sought nonoverlapping rotations separated by at least one untouched agent. Each rotation had to contain a violation. The separation keeps the changed boundary edges distinct. The search used a first-order approximation to log quality and then evaluated the resulting route with the original objective and constraints. With rotations whose shorter block had at most eight agents, 433 states beat the feasible incumbent at the time of capture. Only four beat the eventual output, all on the same instance, with a total improvement of 0.01418. This test covers one repair method and does not bound all possible repairs.

**v33** tries to fix a violation earlier. For a job that is d places too early, take a block of d or d+1 agents from the right and move it ahead of that job. This shifts the job and can preserve both its strong links. Use the mirror operation when it is late. After 30% of annealing, every 128 attempts with outstanding violations, select a job by penalty, sample six possible blocks and scan insertion gaps. The original acceptance and final checks remain in force. The selected screen gained 0.148 per 25, then lost on the independent tests.

### 2. Separate motion through positions from motion through links

Consider exchanging two adjacent blocks of length 100. Up to three directed joins change, but 200 agents move 100 positions. A swap of two consecutive single agents can change the same number of joins. A controller that counts changed successors cannot distinguish those two events from that count alone.

**v33b** measures capped absolute rank changes every 8,192 attempts. The cap is the larger of one and the integer part of 4% of N. Divide total capped movement by the cap times the original target number of changed links, guarding the denominator at one. Estimate a reference scale between 8% and 21% of annealing with exponential averaging at rate 0.06. Thereafter use a target equal to that scale times 0.5 raised to the elapsed fraction since 21%. Smooth the normalized measurement at rate 0.27 and give it 45% of the control signal. A near-zero reference falls back to the old controller. This changes how quickly the search cools. Scoring is unchanged.

There is an exact way to check whether position movement changes the bill. Write P for input price. For each agent i define

    D(i) = P(i) × sum of earlier outputs − O(i) × sum of earlier input prices.

Every ordered pair i before j contributes O(i)P(j) − O(j)P(i) to the sum of these D values. The sum over unordered pairs of the two opposite costs is constant. Therefore the change in the sum of D is exactly twice the change in the bill. The audit verified the integer identity on all three standard comparisons. Among case pairs with nonzero gross change, the median fractions canceled were 83.3% for v33, 73.1% for v33b and 74.7% for v33c. The fraction is one minus twice the absolute bill change divided by the sum of absolute D changes. This describes differences between final orders. It does not estimate cancellation along the annealing trajectory. A separate screen using D changes to control temperature failed to beat the position-only arm.

### 3. Assign agents fractional positions before ranking neighbors

**v33c** uses the cost of inserting u before gap k. For fixed prefix sums of outputs and input prices, the position-dependent term is

    F(u,k) = P(u) × prefixOutput(k) − O(u) × prefixPrice(k).

Subtract its value at the current position for the exact change in the token bill. Crossing the agent's own entry contributes zero. An independent sweep verified all 3,794,024 gap costs for the 25 saved v33c orders. This identity concerns the bill alone. Precedence, windows and changed directed links remain separate checks.

1. At 34% of the main anneal for N of at least 50, refresh the value of one gain unit using the current Q + G.
2. Divide the route into 24 contiguous regions. Exclude regions disjoint from each agent's propagated interval. Evaluate each surviving region at its center, clamped to the window.
3. Convert the excess bill over the best region, divided by budget, into exponential weights. Scale the rows and adjust column weights toward the number of places in each region. Stop after nine row normalizations. Finite iteration and truncation make the regional capacities approximate.
4. For two agents, take the inner product of the square roots of their normalized region probabilities. One minus this overlap is the squared Hellinger distance. Charge a larger penalty to a pair whose preferred regions scarcely overlap. The region temperature and penalty scale both use 0.17 times the initial annealing scale.
5. Rebuild the outgoing lists using these penalties and the original directed gains and risks. The regional penalty is symmetric. Link scores remain directed. No regional assignment is imposed on the final order.

The scaling experiment drew on Marco Cuturi's [Sinkhorn Distances](https://proceedings.neurips.cc/paper/2013/hash/af21d0c97db2e27e13572cbf59eb343d-Abstract.html). I first tried balancing the directed links themselves. On 50 development inputs that variant lost 0.055 per 25 while refreshing the gain slope alone gained 0.079. The regional version instead models competition for positions. Its full-time results measure the combined effect of slope refresh and regional pricing. The study does not isolate the regional term at full time.

## A lower bound on what a directed join forces the route to pay

The billed amount decomposes into an order-independent term and one product O(i)P(j) for each ordered pair with i earlier than j. Start with the constant and add the cheaper product of every unordered pair, respecting any orientation forced by transitive precedence or disjoint windows. Call the result C₀. Let r(i,j) be the extra product cost of putting i before j compared with the pair's chosen minimum. Treat an impossible orientation as infinitely expensive.

For consecutive u then v, every third agent w is either before both or after both. Define

    A(u,v) = 2r(u,v) + Σ over w outside {u,v}
             min[r(w,u)+r(w,v), r(u,w)+r(v,w)].

For every feasible path, the bill is at least C₀ plus one quarter of the sum of A over selected directed joins.

**Why the factor is one quarter.** Replace every minimum by the cost of the side the actual path uses. This can only increase the sum. A nonadjacent pair's extra product can then occur once per edge incident to either endpoint, at most four times. An adjacent pair is counted twice by the direct term and at most once at the other edge of each endpoint. All these costs are nonnegative. Dividing by four prevents double charging.

This gives a numerical ceiling on the score. Choose a positive reference h equal to Q + G for the saved route, with a lower guard of one. Replace log(Q + G) by its upper tangent log(h) + (Q + G − h)/h. Price each arc by S/h − 0.002R − A/(4B). Add a dummy node with zero-cost start and end connections. Maximize the sum via a one-in, one-out assignment, allowing disconnected cycles. Every valid path is represented in this relaxation. After adding the constants and exponentiating, the result is an upper estimate subject to floating-point precision. Recomputing feasible row potentials from the assignment's column prices checks the dual value. The code adds a small margin of 10⁻¹⁰ in log space. This analysis is offline.

On 180 small random instances of 2–8 agents, both ceilings covered the independently enumerated optimum. On the standard panel the new charge lowered the aggregate ceiling from 1055.4361 to 1021.3515 for the saved v27b total of 912.5235. It remains loose on most cases. On the **synthetic** 87-agent instance shh_07 the bound was 39.3311288782 against 39.3311288743 achieved. The numerical gap of about 3.9 × 10⁻⁹ lies at the safety margin. This does not certify anything about official test 7.

I also used the same expression as a proposal price in five development settings. Every setting saved token cost and every setting lost overall. At coefficient 0.25 with the old position price replaced, the change per 25 was −0.097 in quality, +0.533 in cost and −0.509 in risk. This extra experiment was exploratory. A separate bound check briefly overlapped that development screen. All production comparisons ran separately. I left this price out of the three candidates.

## Validation and handoff

- All 375 recorded default-time outputs were valid and below five seconds locally. The set covers the controls and candidates across three standard runs and two fresh sets. The largest wall time among the candidates was 4.883727 seconds. Peak measured candidate memory was 28.11 MiB. The process timer was left at the inherited 4.75-second setting for every production run.
- Each candidate passed 80 small exhaustive comparisons. Each validation run also measured v20 and v27b, giving 240 outputs per run. Input generation varied whitespace, zero outputs, prices, risk, tight budgets, windows and precedence. The small results test the inherited exact path. Larger tests are necessary to exercise the new heuristics.
- Address and undefined behavior sanitizer checks included 1,200 small dynamic-programming comparisons and 858 nested rearrangement checks per build. Twenty end-to-end cases per candidate also ran under sanitizers. Matching normalized assembly checked compact vs readable sources.
- The three compact sources take 65,032, 65,043 and 65,027 bytes respectively with CRLF. Local tests used Apple Clang 21 on ARM64, C++20, native optimization and up to eight workers. C++17, C++23 and Windows timing paths got syntax checks only. There was no actual GNU compiler or Codeforces run for v33 in this study. The timings are local evidence, without a guarantee on other machines or unseen inputs.
- The evidence archive contains source diffs against v27b, all three compact and readable versions, the official local scorer supplied with the project, the standard inputs, generation parameters, all default-time orders and replay instructions. The compact v27b control has SHA-256 66c74df49b1ba1849849edf0d4072f4781de6dc8e3dec2275925a958c9940a1d.

The most useful follow-up is to isolate the slope refresh from the regional penalty on a new full-time panel. A separate risk-preserving comparison would test whether the lost 0.18491 risk points per 25 can be retained alongside the gain improvement. The current numbers give no evidence for a 914-point prediction.

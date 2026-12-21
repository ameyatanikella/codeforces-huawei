## What changed

v22 starts from the v20 route representation and budget repair. It retains v21's exchange of separated blocks and its idea of charging an arc for displaced alternatives. The main changes are a different way to price forced positions and a different family of ways to combine orders. No network, test index, training file or fitted instance parameter is used at runtime.

### Slot costs from a one-agent relaxation

For output length \(O_i\) and input price \(p_i\), total cost is

\[
 C_0 + \sum_{u\prec v} O_u p_v,\qquad
 C_0=L_0\sum_i p_i+\sum_i O_i p_i^{out}.
\]

The sum is over all ordered-by-position pairs. A zero output can be especially useful early. However, sorting by the ratio of output to input price ignores forced predecessors and release dates.

Fix agent \(u\) at zero-based position \(t\). Account for each forced predecessor or successor first. The code recognizes transitive precedence and disjoint intervals, including a shared endpoint where distinct agents cannot both run. For every remaining agent \(v\), charge the after-u option provisionally. Moving it to the left costs

\[
 d_{vu}=O_v p_u-O_u p_v.
\]

If \(b\) predecessors are forced, take the \(t-b\) smallest differences. Their prefix sum yields the cheapest incident pair cost \(h_u(t)\) in this relaxation. Differences are sorted, so the function is discretely convex. Other jobs can disagree on their positions in different agents' relaxations. This is why the resulting price is only guidance.

Subtract each agent's minimum to obtain \(f_u\). For a proposed link \(u\to v\), minimize \(f_u(t)+f_v(t+1)\) over shared feasible slots by binary search. The preprocessing costs \(O(N^2\log N)\) time and \(O(N^2)\) space. v22 charges 0.45 times that value divided by B when forming the candidate graph and 0.07 when refreshing a row. These are empirical search weights. The trial that selected those weights also changed the early token multiplier. The measured improvement cannot be attributed to one parameter.

### Using both directions

A row can suggest a successor or a predecessor. One of every four update periods prioritizes incoming links. For each proposed link the solver evaluates both directions of relocation. Prefix sums give the exact token differences for moving either single agent. Current predecessor and successor positions, counts of agents already on window boundaries, and losses of displaced links influence proposal order. Those hints can become stale. Feasibility and score checks use the actual changed order. The quick rotation kernel packs three edge gains into 19 bits and the three risks above them. In thousandths the maximum sums are 300,000 and 3,000, so no carry or overflow occurs in a 32-bit unsigned sum.

### Recombining routes without requiring common cuts

Take an incumbent A, a stored donor D, and any interval in A. Filter D to exactly those agents. This preserves internal precedence because D respects it. Every external agent stays on the same side of the interval as before. The outside therefore contributes exactly the same token products and only the two boundary arcs can change across the cut. Windows still require checking.

Expand the left boundary backward. For each right index k accumulate the pair differences caused by earlier members that the donor puts after A[k]. The update for an inversion of x and u is \(O_u p_x-O_x p_u\). A linked list in donor order supports deleting the rightmost member of A with a constant number of boundary changes. This lets the algorithm score a large family of intervals without rebuilding them all.

For a fixed linearization of log quality, compare leaving position l untouched against replacing each interval [l,r] and continuing at r+2. The untouched separator prevents double counting the boundary arc. The score surrogate uses \(\Delta G/(Q+G)-\Delta C/B-0.002\Delta E\). A proposed combination must improve the actual objective and pass the actual budget and order checks. Gains in the linearization alone cannot promote it. The search stores up to 128 snapshots, samples every fourth, and caps the interval width at 155. In the last 44-case development trial the selected configuration accepted at least one donor combination on 25 cases, with 60 interval replacements in total.

The main anneal uses 91.5% of the nominal limit. Donor recombination can run until 94.5%, then exchange, repair and polishing use the balance. Late phases can finish earlier. The search may temporarily relax windows. A hard-budget fallback is heuristic on large instances. A feasible order is guaranteed by the problem, but the solver is not a complete algorithm for finding one under an arbitrarily tight budget.

## What the offline bound says

Each true interaction contributes to exactly two incident costs. For any order with positions \(t_i\),

\[
 C/B\ \ge\ C_0/B+\sum_i h_i(t_i)/(2B).
\]

The first assignment matches each agent to a distinct slot at cost \(f_i(t)/(2B)\). Take feasible row and column duals of that assignment. The sum of dual prices is fixed across permutations. Split each cell's remaining reduced cost equally over the incoming and outgoing arc of that agent. For each directed pair, minimize the two endpoint shares over adjacent slots. Include a dummy node with the appropriate shares for the first and last slots. Every complete route is a directed assignment in this expanded graph. Dropping connectivity and allowing different arcs to choose inconsistent slots enlarges the feasible set.

Use the tangent \(\log x\le\log z+(x-z)/z\) at the measured positive quality z. Minimize the remaining link costs, including risk and negative linearized gain, by a second assignment. The result gives a numerical upper estimate on the objective. The standalone checker computes this with floating point and checks dual feasibility by minimizing each row against the computed column prices. It is separate from the submission.

The bound covered all 200 v22 scores in the first fresh set to tolerance. On the main 100 proxies, eight were within 0.01 point. The median gap was 4.55 points **per case**. Allowing incompatible slots and disconnected cycles makes that gap too wide to infer a reachable improvement on the remaining tests. The bound does not certify anything about unseen judge instances.

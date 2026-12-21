# Second set of experiments from original v38

## Five simultaneous cuts

A cut i has a tail at position i−1 and a head at position i. Choose five distinct interior cuts c0,…,c4 using the preferred arcs and nearby group boundaries of the current order. The proposed join out of the tail of ci ends at the head of the next chosen cut, returning to c0 at the end. If this does not create one path, reject it. No other trajectory contributes any part of the proposal.

There are 120 possible relative orders. A table indexed by the successive insertion ranks gives the four output intervals, or marks the relative order invalid. Follow the transition from the smallest cut and then the unchanged block to the next higher cut. If the path encounters the right exterior early it leaves at least one disconnected part. All other internal pieces are consumed once because each has exactly one predecessor. The table is built locally.

Internal charges in a block remain unchanged. If a block originally spans [l,r) and its new prefix contains o output tokens, the change in cost for this block is (o−PO[l]) times (PP[r]−PP[l]). Sum this over the four blocks and check all five joins. For every interval, evaluate the window charges at its new offset. Check precedence on the affected interval, reusing the fact that every agent outside retains its order relative to every agent inside. The same acceptance draw covers the whole proposal. The regular v38 steps and their repair routine still run.

[Generation code](penta.py) · [Move implementation](penta.inc) · [Direct delta checks](../../results/v44/penta.transitions)

## Other experiments

* [Four-cut repair](fourgate.py) starts an ordinary continuation after a four-cut score miss. The leading setting gained 0.101 per 25 over original v38 across [50 development cases](../../results/v44/gate1.csv), with a v38 instrumentation control up 0.118. The difference was inconclusive.
* [Two-block placement](bridge.inc) places two blocks together in a third gap. All [300,000 direct comparisons](../../results/v44/bridge.transitions) matched recomputed cost, gain and risk. All four settings lost to original v38 on the [timed panel](../../results/v44/bridge1.csv).
* [Recent connections](ripple.py) stores jobs at the receiving ends of new links and occasionally starts the next proposal there. This tests locality after an accepted edit. The idea of redirecting attention to changed endpoints was prompted by [the sequential ordering study](https://arxiv.org/pdf/1705.01076). The rolling sample and its use in this search are specific to this solver.
* [Local temperature](local_heat.py) responds to how often individual jobs change their successor. The compact thermal variant raises the acceptance temperature for above-average turnover, using a moving average with weight 0.24.
* [Nested block reordering](chart.inc) uses a dynamic program over the two composition rules of [separable permutations](https://arxiv.org/pdf/1007.1014). Its state includes both endpoints and the allowable interval of shifts. The untrimmed recurrence agreed with [exhaustive enumeration](../../results/v44/chartExact1.csv) on 960 small subproblems covering 1,733,760 permutations, 331,979 of them legal. It rarely improved late [saved routes](../../results/v44/chartFr1.csv).

[Compact build parity](../../results/v44/parity2.parity) used 25 cases and a fixed proposal budget. [Fresh validation](../../results/v44/fresh2study.csv) uses generator seed 440629589. [Default-time validation](../../results/v44/idle_second.csv) reuses the 25 archived cases. These totals are local measurements.

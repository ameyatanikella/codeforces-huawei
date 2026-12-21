# v37 experiments

## Question

Does choosing a strong directed link first and then optimizing where its endpoints meet help v36d escape a placement that is locally optimal for short shifts? Can both neighbor lists estimate the unavoidable bill of a link more accurately by requiring both endpoints to share a set of earlier agents? Test those two changes separately, together, and against the smaller timing change alone.

## Controls and timing

Use the hash-checked v36d that scored 912.7236441376 with G++20 and 912.0719447229 with G++23. Its G++20 gap to 914 is 1.2763558624. The matched difference of v36d minus v36c is +0.39867 in G++20 and −0.46222 in G++23. The two runs of v36d differ by 0.6517, of which one case accounts for 0.4982. Treat a single compiler result as a trial. Use both releases as direct controls. Include v20, v27b and, on the wider panels, v36 and v36b.

The v36d wall guard was 4.92 seconds under load. One parallel release check hit 5.0056 seconds. Cap the v37 wall component at 4.80 seconds while retaining 4.75 seconds of process CPU. Save all failures with zero points. The earlier arm has this change alone. Record the separate serial v36d rerun. Report simulator and unmodified execution separately.

## Shared bill

For a consecutive pair u,v any outside agent i that appears before u also appears before v. The charge incident to these two agents from i is O[i] times the sum of their input prices when i is earlier, or their total output tokens times P[i] otherwise. Count the internal interaction twice to compare against the sum of two independent incident bills. Force sides where precedence or disjoint windows do so, then take cheaper sides for all free choices. The number assigned to the left must be consistent with the pair start window. If correction is necessary, select the smallest losses needed by partition. This relaxation ignores interactions between outsiders. Only use the excess over the old penalty for ranking. No bound from it can discard a route during acceptance.

The first 24 outgoing and 12 incoming candidates under the old key bound the work needed for exact new lists. Reprice these, record the weakest new key, and reprice only other candidates whose old key can reach this cutoff. Each correction can only reduce a key. Resolve ties by agent index. Cache each surcharge for this input. The development study on recorded changes used 11 held-out families. The 0.4 weight reduced log loss by 0.07581 with standard error 0.02338. The first choice improved by 0.00556, or 0.00939 for links that changed. These are prediction metrics. The matched timing panels measure route quality.

## Meeting search

v36d holds a separator h fixed and explores endpoints within 12 positions on either side. Keep this operation. On one eighth of its scheduled calls also sample a preferred pair u, v, currently at x, y with x+1 < y. For every eligible h from x+1 through y, move the block ending at u up to h−1 and the block beginning with v back to h. Each moving block has length 1 through 5. A side can stay when the endpoint is already there. Intersect the range with the relaxed windows and exclude direct precedence crossings before enumerating. All positions and lengths for one pair share one acceptance draw. Compare each surviving combination by the nonlinear quality change, token cost, directed risk and window penalty. With no acceptable meeting, try the original fixed separator. A displaced endpoint may now travel much more than 12 positions.

The exhaustive oracle uses full orders and independent scoring for each candidate. It verifies the restricted best change for a given pair, including precedence, budget, windows, both endpoint positions, cache consistency and whether the operation moves farther than v36d allowed. The pair selection is heuristic.

## Evaluation

- Run from research/experiments/v36 with D set to bin/v36_study under the project and S set to ../../sources/solver_v27b.cpp. Match the hashes in records before timing.
- Run bash first37.sh for the candidate named match37. It calls the independent reference, sanitizers, compact and readable builds, exact tiny cases, memory check, and one 25-family simulator panel. The first screen is exploratory.
- Use python3 matched37.py confirm37 --freeze v37 then python3 matched37.py confirm37 --run after freezing the release. This fixes independent input seeds, rejects overlaps with all registered input hashes, and compares 4 panels of 100 fresh cases each. Use a paired slowdown check with a CPU share of 0.55 and 25 unmodified default-time runs per release on the older holdout.
- Run bash work37.sh to study iterations, repair work, successful meetings, long moves, and separate stage contributions with instrumentation. Keep this diagnostic separate from compact release estimates.
- Report differences per 25 cases, paired intervals with 25 family clusters, totals across draws from each family, and contributions of quality, money, risk and failures. No test IDs, family identities or score offsets enter the search. The user runs the judge.

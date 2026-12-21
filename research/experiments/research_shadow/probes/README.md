# Judge speed probes (Custom Invocation)

These check whether the judge is about 2.2× slower than this Mac for every instance type. The shadow set assumes that ratio when it picks each version's local time budget.

Each probe is the submitted V17 (dense gate) with three changes:
- **Instance:** a built-in generator replaces reading stdin, so the instance is generated in memory.
- **Time target:** 2.0 s instead of 4.55 s.
- **Output:** one summary line instead of the route.

The annealing code itself is unchanged. Build them with `../make_probe.py`.

## Running them

Paste each file into Codeforces **Custom Invocation**, choosing the same GNU G++20 compiler as your submissions and leaving the **input empty**. Each run takes about 2.2 s. Paste the printed line back here.

| File | Matched test | Instance type |
|---|---|---|
| `p1_dense.cpp` | 18 | dense precedence (3,824 arcs, about 8 per agent), N 478 |
| `p2_planted.cpp` | 23 | planted gain chains, N 497 |
| `p3_sparse.cpp` | 2 | no precedence, N 406 |
| `p4_small240.cpp` | 11 | small, N 240 |
| `p5_small87.cpp` | 24 | small and dense, N 87 |

Output fields:
- `chk`: input checksum; it must match the local run, or the instance differs.
- `N`, `M`: size and arc count.
- `gen`: CPU seconds spent generating the instance.
- `it1`/`a1`: main-pass annealing iterations and the process CPU seconds they took. **`it1/a1` is the speed measure.**
- `it2`/`a2`: the same for the reheat pass.
- `F`, `pts`: objective and approximate points.
- `cpu`, `wall`: total process CPU and wall time.

The speed ratio for each type is the local `it1/a1` divided by the judge's. Compare `pts` too: if the judge's is clearly lower, the solver also does less useful search per iteration there.

## Local reference

Run each probe 5 times, one at a time, with nothing else using the CPU: `for r in 1 2 3 4 5; do ./p1_dense < /dev/null; done`, and so on. The first attempt (2026-12-13, `reference_local.txt`) was ruined by other apps pushing the load average above 200; rerun it on a quiet machine before comparing.

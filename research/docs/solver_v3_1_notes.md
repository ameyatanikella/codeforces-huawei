# Routing solver v3.1 (built 2026-12-09)

`solver_v3_1.cpp` is v3 with five speed changes aimed at the Codeforces Windows judge. The search
logic, schedule and timer are unchanged.

Official results (submitted 2026-12-09, per-test rows in `official_results.csv`):
- G++20: **888.1460**, against 882.8770 for v3: +5.27, with 20 wins, 4 losses and 1 tie. The paired
  standard deviation is 0.22 per test, so the total gain is about 4.8 standard errors.
- G++23: tests 1-24 total 859.6256, +4.01 over v3 on the same tests (20 wins, 3 losses, 1 tie). Test 25
  was missing from the pasted result.
- G++20 minus G++23 on tests 1-24 is +1.03 (10 wins, 13 losses), within noise.
- Longest run was 4.437 s (G++23, test 15).
One of these two is now the last positive submission and therefore the final.

SHA-256: `ba40a8e9270ca02fc467da65551ee33659e3e5d6b3218b867cd4d4e55ff5752d`, 64,865 bytes. The source
limit is 65,536 bytes, so only 671 bytes are spare.

## Why

Judge probes (Custom Invocation, `calib/probe_*.cpp`) showed v3 doing 4.2-5.7 M annealing iterations in
2 s, against about 22 M on the development Mac. On the judge, `exp` costs 52-65 ns and 64-bit division
12-16 ns on every compiler offered (G++17 32-bit, G++20 and G++23 64-bit). `clock()` measures wall time
there.

## Changes

1. Metropolis tests call `fastAccept(z)`. It returns 0 for NaN or z < -20 (true value below 2.1e-9) and
   1 for z >= 0; in between it uses Schraudolph's bit-trick exp, with at most 3.0% relative error.
2. A move's change in log(Q+G) uses x - x^2/2 + x^3/3 - x^4/4 with x = dG/(Q+G) when |x| < 0.05
   (error at most 6.5e-8; at most 5.4e-13 for |x| < 0.005), and the exact log difference otherwise.
   The incumbent, seeds and every absolute score use the exact `log`.
3. `RNG::range(n)` uses Lemire's `((next() >> 32) * n) >> 32` instead of `next() % n`.
4. `1/B` is computed once and `1/T` once per temperature update, so the move loop has no divisions.
5. Gain and risk are parsed exactly as thousandths. The statement guarantees at most 3 decimals, so
   S <= 100000 and R <= 1000. Each pair is packed as `S | R << 17` in one `uint32_t`, so the tables
   shrink from 4 MB to 1 MB and each lookup is one memory read.

## Checks

- Encoding: all 100,001 gain values and 1,001 risk values round-trip exactly. Lemire's range stayed
  inside [0, n) over 6 M draws.
- AddressSanitizer and UndefinedBehaviorSanitizer: 30 instances with no reports and all outputs valid.
  These were the 25 local tests, both published examples (14.0714859355 and 0.1836316438, identical to
  v3), two N=1 cases and a maximum-values N=500 instance.
- Compiles with no warnings as C++17, C++20 and C++23 with `-pedantic -Wall -Wextra` (Apple Clang).
  GCC and MinGW are untested locally.
- Paired local runs against v3 used the same 37 cases (25 local tests and 12 calibration instances,
  N=500) and the same seed. At ROUTE_TL=1.0, v3.1 - v3 = -0.16 (se 1.15), 12 wins, 12 losses, 13 ties.
  At ROUTE_TL=4.3 it was +0.24 (se 1.19), 12 wins, 13 losses, 12 ties. That is neutral locally, as
  expected, since `exp` and `log` are cheap on the Mac.
- Local probe: 25.45 M iterations in 2 s, against 22.3-22.6 M for v3 (+13%).

## Still to do before any submission

Run `calib/probe_v3_1.cpp` and `calib/probe_v3.cpp` in Custom Invocation, three runs each with G++20
and G++23, and compare `it1`. Submit v3.1 only if it is clearly faster on the judge. Submit with the
compiler that wins, and time a maximum-size instance on the judge first.

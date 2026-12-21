# Quarter-time judge probe (2026-12-13)

Purpose: measure, on the hidden judge tests, how much each test still responds to search time. Local benches say 64× more time adds only about 0.4%, but they can't say which official tests have headroom. A V17 run at a quarter of the time costs one submission. Its per-test drop shows where more search, or a better search, would pay.

## Files to submit (GNU C++20, in this order)

1. **`solver_v17_quarter_submit.cpp`**: the probe. It is the V17 submission with one change: the default time target `"4.55"` becomes `"1.1375"`. Every phase boundary is a fraction of `TL`, and the wall-clock safety cap is `TL × 5.8/4.55`, so the whole schedule shrinks to a quarter. The CPU target is 1.1375 s and the wall cap 1.45 s.
2. **`solver_v17_restore_submit.cpp`**: submit this right after the probe's result is in. It is V17 plus a trailing comment `// v17 restore`. Codeforces rejects identical source, and only the last positive submission goes to system testing. Confirm it scores positive on all 25.

| File | LF bytes | Lines | CRLF bytes | Headroom |
|---|---:|---:|---:|---:|
| `solver_v17_quarter_submit.cpp` | 62,111 | 2,236 | 64,347 | 1,189 |
| `solver_v17_restore_submit.cpp` | 62,124 | 2,237 | 64,361 | 1,175 |

## Checks

- **Text diff against `../solver_v17_submit.cpp`:** exactly one changed line (quarter), and one added comment line (restore).
- **Assembly:** compared with Clang C++20 `-O2 -S`, with and without `-DMOCK_WIN` (the judge's process-CPU timer path). The restore build is identical to V17's. The quarter build differs only in the string literal `"4.55"` → `"1.1375"`.
- **Windows branch:** passes `clang++ -fsyntax-only -DMOCK_WIN -fms-extensions -fdeclspec` with `#ifdef _WIN32` forced on, for both files.
- **Smoke test on the mock-judge timer:** 53 runs (`ex1`, `ex2`, all 52 `tests/` inputs, 12 dev inputs). All valid under the independent scorer; process CPU at most 1.141 s, wall at most 1.55 s including harness overhead. Full V17 on the same path stops at 4.54 s CPU.

## Local calibration: what the probe can and cannot tell you

V17 (`research_v19/release17`, wall-time `ROUTE_TL`) ran at 0.5, 2.0 and 8.0 s on the 48 dev inputs with seeds 1 and 2, with nothing else running (`dose.csv`). Locally, 2.0 s matches the judge's full budget, 0.5 s the probe and 8.0 s four times the judge's time. All 288 routes were valid.

| Family | Drop, quarter vs full | Gain, 4× vs full | Gain / drop | Drop–gain correlation across inputs |
|---|---:|---:|---:|---:|
| Hard | 0.655% | 0.244% | 0.375 | −0.03 |
| Planted | 0.333% | 0.126% | 0.395 | +0.14 |
| All | 0.494% | 0.185% | 0.382 | +0.16 |

- **The aggregate transfers.** In both families, 4× more time is worth about 0.38× what quarter time costs. So the judge's total drop, times 0.38, estimates what 4× more search would add on the hidden tests.
- **Individual tests mostly do not.** Inputs differ only a little in how much they gain from more time (true spread about 0.12–0.15% after removing noise), and an input's quarter-time drop barely predicts its own gain. On the judge, one run per test has noise of 0.21% of the score, so a single test's drop is significant only beyond about 0.48%. Expect only the most time-sensitive tests to stand out.

**Expected judge result if the hidden tests behave like the local ones:** a total drop of about 4.5 points (3.1 if they're planted-like, 5.9 if hard-like), with a standard error of about 0.44. That projects about +1.7 points (≈ 909.2) for 4× more search. For more search alone to reach 914, the drop would have to be about 17 points.

- **About 3–6 points:** the hidden tests respond to time as the local ones do. Search speed is worth what the local curve says.
- **Well above 6:** they are more search-limited than the local benches show, which points back to search efficiency.
- **Well below 3:** the hidden tests are close to saturated for this search, and any remaining gap needs different structure.

## After the judge run

Append the 25 probe rows to `routing/official_results.csv` as version `v17_quarter`, then:

```sh
python3 routing/research_time/analyze_probe.py
```

The script reports:
- **Per-test drop and z-score:** each test's drop against the mean of the V15, V16 and V17 official runs, whose searches are essentially the same. The run-to-run noise comes from two pairs of official runs of the same search (V13 with its repeat, and V15 with V16).
- **Responsive and flat tests:** which tests respond to time, and whether those are the tests that algorithm changes have moved since v4.
- **Projection:** what 4× more search time would add on the hidden tests, using the local ratio below.

## Replay of the local check

```sh
cd routing/research_time
python3 dose.py dose.csv ../research_v19/release17 0.5,2.0,8.0 1,2 5 ../research_v19/dev/hard/*.in ../research_v19/dev/fp/*.in
python3 smoke.py ./quarter_mockwin 5 ../ex/ex1.in ../ex/ex2.in ../tests/*.in     # build: clang++ -std=c++20 -O2 -DMOCK_WIN solver_v17_quarter_submit.cpp -o quarter_mockwin
```

## Judge result (2026-12-13)

The probe ran on the judge and all 25 tests were positive. Its rows are in `routing/official_results.csv` as `v17_quarter`, and `analyze_probe.py` reproduces everything below. **The final submission is now the probe: submit `solver_v17_restore_submit.cpp` next.**

- **Total:** 902.037 against a full-time mean of 907.144 (V15, V16, V17), a drop of **5.11 ± 0.44 points (0.56%)**. The local calibration predicted 3.1–5.9. On average the hidden tests are about as time-sensitive as the local hard and planted mix (local: 0.49% overall, 0.66% hard, 0.33% planted).
- **Starved tests:** five got less CPU than the 1.14 s target because of judge load (4: 656 ms, 12: 953, 13: 593, 14: 546, 24: 703). Scaling every test's drop to exactly two halvings of time gives 4.80 points.
- **What 4× more search is worth on the hidden tests:** 0.38 × the drop ≈ **+1.8 to +1.95 points** (≈ 909.4). For 914 the drop would have needed to be about 17 points. Faster or longer search of the current kind cannot close the gap.
- **Which tests respond:** 12 tests drop significantly (z > 2): 2, 3, 4, 5, 10, 12, 14, 15, 17, 18, 23, 25. Six are flat (z < 1): 7, 16, 20, 21, 22, 24. Test 13 dropped only 0.29% (0.20% normalized) on about an eighth of the time, so it looks saturated. Test 24 didn't drop at all.
- **Time sensitivity tracks algorithmic progress:** the correlation with each test's v4 → v17 gain is +0.63. Tests 10, 23, 17 and 14 lead both.
- **Exceptions worth following up:** tests 5, 18 and 25 (N ≈ 434–478, scores 27–30) are among the most time-sensitive, at about 0.95% per two halvings at full CPU. Yet thirteen versions of algorithm changes moved them only +0.46%, +1.31% and +0.61%. Test 12 is similar (0.63% normalized, +0.41% progress). These tests still respond to search, but not to the changes screened on the local hard and planted benches. That suggests a family the local benches don't represent.

**Update (2026-12-13):** the dense-gate fix (`../research_family`) was submitted after the probe and scored 908.5497. It is now the final submission, so the restore file is no longer needed.

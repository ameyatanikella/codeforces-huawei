# v39b and v39c · December 18, 2026

## Judge result and target

[Submission 402669914](https://codeforces.com/contest/2291/submission/402669914) on G++23 14.2 scored **912.951** on Codeforces, at rank 251 at the 00:30 PT check. [Rank 100](https://codeforces.com/contest/2291/standings/page/5) was 913.903, a gap of 0.952. This cutoff is 0.029 above the original v38 +1 target. Judge times peaked at 4,718 ms and memory at 45 MB. The 25 rows in the [ledger](../official_results.csv) match the [reported results](../../experiments/quarry/user39b.csv) exactly.

| Measure | Original v38 G++23 | v39b G++23 | Change |
|---|---:|---:|---:|
| Displayed | 912.874 | 912.951 | +0.077 |
| Sum before rounding | 912.8716971530 | 912.9523304974 | +0.0806333444 |

v39b won 11 tests, lost 10 and tied four. Its gain was smaller than the paired standard error of 0.203. The [earlier local comparison](../../experiments/quarry/v39b_local.log) gave −0.0041 per 25 relative to the v38 mean, with some overlapping CPU load. v39b uses the same 3,840-route generation as original v38. It adds a narrow-window DP, changes the final Band search using edge frequencies, and can repeat prefix reconstruction over the last 960 rows after a Band improvement.

## Wider dynamic program

[Packed v39c](../../versions/v39c_width26.cpp) and [readable v39c](../../sources/unreleased/solver_v39c_width26.cpp) change only the window solver relative to their v39b counterparts. The tested build is preserved as v39c_width26 because the shared file named v39c.cpp was subsequently changed to a width-28 version. The [builder](../../experiments/window39/build.py) checks the input hash and preserves the rest of the packed file. While benchmarking, the v39b source received an extra space. The report checks the original build hash after removing that one duplicate space in memory. It leaves the shared source unchanged.

* v39c raises the active-job limit to 26 and expands the bit mapping to match. The DP key is the set of live jobs already used and the last job. When no deadline forces a job, any chosen job must remain live at the next boundary. At most 26 times 24,000 transitions can reach the hash table with 1,048,576 slots.
* Merge equivalent states first. When more than 24,000 unique states remain, retain the incumbent's prefix key and the highest-ranked 4,095 others. A first attempt keeping 24,000 dropped every viable continuation on a width-26 case. The new rule retains a suffix compatible with the windows and precedence. The usual complete-route cost and objective checks still apply.
* Subtract constant charges from the prefix objective to reduce the bias against placing expensive jobs early. Incoming and outgoing link prices also sum to constants over complete orders. Store only two layers of full states plus compact backpointers. The capped search is approximate.

## Results

The [100-case screen](../../experiments/window39/screen.log) used matched native C++23 builds at 2 seconds, nine workers, the s1217a inputs, and the average of two original v38 runs. All 500 outputs passed.

| Build | Per 25 | Change versus v38 mean | Paired SE |
|---|---:|---:|---:|
| v38 mean | 900.1571 | 0 | |
| v36d | 899.9228 | −0.2342 | 0.1021 |
| v39b | 900.0735 | −0.0836 | 0.0910 |
| v39c | 900.1332 | −0.0239 | 0.0880 |

The [paired comparison](../../experiments/window39/summary.log) gives v39c +0.0597 per 25 relative to v39b. All changes occurred on the 90 inputs that skip both window solvers. The two newly eligible inputs and the eight where both could run ended in ties. Timing variation is sufficient to explain the difference. The requested +1 threshold was missed. No candidate was submitted or sent to Custom Invocation.

### Why the expected Test 13 gain did not appear

The observed Test 13 gap to v47 was 0.0188810013. Across two sets of 100 inputs, widths 21 through 26 occurred on five cases drawn from profiles 7 and 24. The [diagnostic](../../experiments/window39/probev39c.log) found a valid route on all five. All eight modeled profile 13 cases had peak width 13 through 18. v39b completed without beam pruning on every one.

The [upper-bound check](../../experiments/window39/tangent.py) used v39b's unpruned DP with the original full cost. For positive quality x, log(x) is at most log(a) + (x − a)/a at any positive a. Keeping token cost and risk unchanged gives an upper bound when the linearized expression is maximized over permutations satisfying windows and precedence, even if budget is relaxed. At price 1 the DP found a budget-feasible maximizing route with x equal to a on each modeled case. The [computed bound](../../experiments/window39/tangent.log) and feasible score agree to numerical precision. The check reuses v39b's transition code and assumes its correctness. The official input is unavailable, so the result only applies to the local examples.

## Build checks

* 65,363 bytes with CRLF, leaving 173 bytes. SHA-256 of the LF build is 14e44063c7a4818d45347aea695a21a870bae5c97799d7f91d8cf3ae2d8c87fa.
* GCC 13.2 and 14.2 compiled the file in both C++20 and C++23 using the [offline compiler check](../../experiments/window39/gcc.sh).
* All [43 fixed-clock pairs](../../experiments/window39/valid.log) were byte-identical and all 43 sanitizer runs passed. Synthetic cases triggered pruning at widths 16 through 26 and skipped it at 27.
* Three default-time native checks took 4.67 to 4.88 seconds and passed the scorer. The [width-26 repeat](../../experiments/window39/p24_s01_N87.rss) took 4.68 seconds and used 31,997,952 resident bytes. The full screen peaked at 42.27 MiB for v39c. Local timing cannot guarantee Codeforces timing.

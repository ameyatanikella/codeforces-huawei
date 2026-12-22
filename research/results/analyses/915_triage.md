# Where to look after repair23

I recorded the latest user protocol as repair23_g23 based on the last file handed off. The source and compiler of that particular run are unconfirmed. All 25 passed, with peaks of 4,656 ms and 155 MB. Its raw total was 914.1275272079, down 0.1320606769 against hyb3b2_g23. Seven gains, nine losses and nine ties. Tests 10 and 24 together lost 0.13672. The other 23 netted +0.00466. A single run cannot establish the cause.

## Historical opportunity

Among 389 complete positive protocols, the sum of the best score ever observed on each test is 915.024207. Reaching 915 from 914.259588 requires 96.8% of that historical gap. Those best outputs come from different runs and depend on hindsight. This is neither a forecast nor an upper bound for new search.

| Test | Best observed gain | 90th percentile gain among top 50 runs | Runs above hyb3b2 in top 50 |
|---|---:|---:|---:|
| 23 | .22629 | .14461 | 47 |
| 10 | .14410 | .11947 | 43 |
| 6 | .08472 | .02536 | 14 |
| 4 | .05679 | .03233 | 26 |
| 1 | .04189 | .02664 | 35 |

The top 50 are selected by total and include related solvers. Counts indicate where to investigate, without estimating independent win probabilities. Even matching the records on 23 and 10 leaves 0.370 points to find. Preserve performance on 3, 7, 12, 16, 20 and 24, where hyb3b2 already matches the ledger maximum. Generated profile IDs are proxies and may behave differently on the judge.

## Next experiments in priority order

1. **Shorten repair chains on wide windows with precedence constraints.** In opus915/runs/d2.csv, compare lay=7 to 12 within each generated p23 input and average across inputs. Nine of 11 comparable inputs favored 7, mean +0.0660, SE 0.0277. Other parameters and random seeds varied. This is an exploratory signal after screening 24 knobs. The same check for P1=1.2 vs 2 gave −0.0002, so leave it alone. First isolate depth alone. Count successful closures by depth and gain per CPU second. If long chains rarely close, try starting shallow and extending only after stagnation.
2. **Test a small beam budget for wide windows without precedence constraints.** In opus915/runs/h2.csv, s45w3 beat the mean of base and rep on 7/8 p06 inputs (+0.0584) but 2/8 p10 (−0.0350). Both generated families have 497 jobs, no arcs and similar spans. A size or span threshold alone looks risky. Test s2w3 first (+0.0411 and +0.0074 respectively, 5/8 and 4/8 wins). Compare a short construction against the existing start using the same objective and keep the better feasible route. Charge both to the clock. The CSV labels alone do not verify the exact baseline binary or flags.
3. **Require independent confirmation.** Freeze each change separately. Use GNU G++23, identical optimization and CPU clock, matched fresh inputs and seeds, two interleaved runs each against hyb3b2. Check all outputs with the scorer. Require positive repeats and a paired 95% interval above zero before a full 25-family confirmation. Audit worst regressions, runtime, peak memory and packed source separately.

## Remove from the active shortlist

| Tested approach | Reason |
|---|---|
| Five-cut repair23 | Fresh eight-family interval [−0.08988, +0.14937], then a lower judge total |
| Two-way beam, interval restart, frequent five-cut bridge | Follow-up sums −0.009, −0.084, −0.023 on their respective panels |
| Unrestricted wide beam | kmx.csv shows a roughly 22-point p23 loss, including the longer arm. Diagnose the bad starts before revisiting |
| Assignment prices for ranking joins | +0.270 initially, −0.071 on fresh inputs, 913.725 on judge |
| Exhaustive late reconnection and edge assembly | Exact sweeps recovered zero. Hindsight selection of crossover children recovered only +0.0053 over 25 |
| Summit22 as a public-score strategy | Local gain concentrated on p03, judge test 3 tied and total was lower. Keep separately for unseen distributions |

These decisions apply to the implementations tested. Preserve the underlying repair chains in hyb3b2. No new candidate has cleared confirmation.

Run `python3 research/results/triage915.py` from the workspace root to refresh the ledger and local contrasts. Sources include [REPORT23](../../experiments/915_throughput/REPORT23.md), [REPORT22](../../experiments/915_throughput/REPORT22.md), [earlier search tests](915_internet_followup.md) and [opus915](../../experiments/opus915/).

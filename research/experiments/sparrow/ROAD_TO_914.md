# From 913.059 to 914.101

**Start future work from [Dunlin](../../sources/solver_v207.cpp).** It captured 0.906 of the 1.042 displayed points. The last 0.136 came from a single Kagu run and did not hold up on repeat.

## How the search changed

1. **Try moving the problem elsewhere in the route.** [Spinnaker](../../sources/solver_v91.cpp) was the 913.059 baseline. [Sparrow](../../sources/solver_v168.cpp) added GapWalk. It could fill a gap with a block from another route and defer one new connection. The score reached 913.092. That small lead disappeared when we removed the three biggest wins. The useful idea was to keep working on a weak connection across several moves.
2. **Make repair part of the search.** By Dunlin, a three-cut rotation could leave a costly join that became the next repair target. Relief temporarily softened that cost while exploring. The chain shared one acceptance allowance and rolled back failed continuations. The incumbent still used the real score and feasibility checks. Reply remembered successful repairs by endpoints so they could be reconstructed after the route changed. Memo skipped previously failed continuations under tighter budgets. A learned filter prioritized which repairs deserved time.
3. **Measure which choices matter together.** Around Vireo, [gradient.py](gradient.py) varied 32 settings in opposite directions on matched inputs. Across 1,200 pairs, [the first panel analysis](gradient_report.txt) favored more history reuse (+0.201 points per 25), more rescue attempts (+0.087) and a lower target change rate (raising it cost 0.148). These are local estimates with overlapping effects. We tested combinations on fresh cases using [gradient_holdout.py](gradient_holdout.py) and [gradient_conditional.py](gradient_conditional.py). The [official record](runs.tsv) climbed through Harrier 913.489, Falcon 913.786, Ruff 913.806 and Dunlin 913.965. These were successive highs across branches. The scores alone cannot isolate each feature's contribution.
4. **Test the remaining margin separately.** [Kagu](kagu.py) changed only Dunlin's `limitR` from 0.34 to 0.50, loosening the bound for extending an existing chain. It hit 914.101, then 913.524. Dunlin repeated at 913.742. Clock-based stopping changes how much search fits even with a fixed seed.

## What held up on Codeforces

Each row compares the same 25 preliminary test IDs against Spinnaker G++23 in [official_results.csv](../../results/official_results.csv). Scores use displayed rounding. Deltas use raw points. The last column removes that run's three largest gains without rescaling.

| Run | Score | Wins / losses / ties | Gain | Gain without top 3 |
|---|---:|---:|---:|---:|
| [Sparrow](https://codeforces.com/contest/2291/submission/402876734) | 913.092 | 13 / 9 / 3 | +0.035 | −0.184 |
| [Dunlin](https://codeforces.com/contest/2291/submission/402914362) | 913.965 | 21 / 1 / 3 | +0.907 | +0.516 |
| [Kagu](https://codeforces.com/contest/2291/submission/402942182) | 914.101 | 20 / 3 / 2 | +1.043 | +0.496 |
| [Kagu repeat](https://codeforces.com/contest/2291/submission/402987961) | 913.524 | 17 / 5 / 3 | +0.469 | +0.268 |

## How to repeat the discovery process

- Copy Dunlin. Pick one failure mode, such as a promising repair rejected before its second move. Log attempts, completed repairs, real score gains and time spent. Keep a switch to disable the change.
- Run both versions on identical generated inputs, compiler settings and time budgets. Repeat the control to estimate timing noise. Report 25 × mean paired gain, uncertainty, wins and losses, and the gain after dropping the largest wins. Keep synthetic and official test IDs separate.
- Retest promising combinations on untouched case families and several time budgets. Check the compact G++23 build with the scorer and the 65,536-byte CRLF limit. For a new official high, repeat before promoting it. Record both runs.

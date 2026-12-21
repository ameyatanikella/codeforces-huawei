# V18 routing solver

Use `solver_v18_submit.cpp` for GNU C++20. V18 is an experimental candidate. V17 remains the best recorded official submission at 907.4861095249. A 0.4% increase would reach 911.116054. The target of 914 requires +6.513890 points, or +0.717795%. There is no V18 judge result.

## What changed

V17 uses past routes to suggest which agent should come next. V18 also uses them to decide how many agents to move together. After four snapshots are available, every 8,192 proposals the search compares the current order with a random one of the last 16 snapshots. It records the forward and backward lengths of contiguous chains that both orders share. Each internal link has a 1 in 12 chance of being treated as a break. This lets the search rearrange part of a stable chain.

For half the directed proposals in the shortlisted search, V18 tries that chain length at one endpoint of the proposed join. It falls back to V17's short random length for runs over 18 agents and before the cache is ready. Cached lengths can go stale. They serve only to propose moves, whose costs, precedence and window checks use the current order. V18 keeps V17's soft windows during exploration, strict eligibility for the incumbent and original nonlinear objective. The new operator is active for N at least 100 and fewer than 3N precedence arcs.

## Local evidence

| Comparison | Cases | V17 total | V18 total | Change in sum | Paired 95% interval | W / L / T |
|---|---:|---:|---:|---:|---:|---:|
| Four families, 2 process CPU seconds | 97 | 3852.8699 | 3853.1460 | +0.0072% | −0.0458% to +0.0610% | 40 / 39 / 18 |
| Hard and planted, 1.35 process CPU seconds | 48 | 1954.3371 | 1956.3321 | +0.1021% | +0.0116% to +0.1983% | 24 / 24 / 0 |
| Fresh hard and planted, default timing | 48 | 1960.1057 | 1960.3896 | +0.0145% | −0.0484% to +0.0784% | 23 / 25 / 0 |

On the fresh set, hard gained 0.0741% and planted lost 0.0429%. The two families largely canceled each other out. Keep V17 as the official reference.

The 97-case set includes 24 hard, 24 planted, 25 mixed and 24 varied inputs. Relative changes were −0.0981%, +0.0487%, +0.0752% and −0.0031%, respectively. The shorter 48-case comparison reused a development suite with a different solver seed and gained +0.2064% on hard and +0.0013% on planted. The fresh set was generated after selecting the chain rule using seed offset 81185103. It uses the compact sources directly and the default 4.55-second target on Apple Silicon with five concurrent workers. V17 and V18 ran on the same input files with solver seed 12345. All completed output checks used the independent local scorer.

Intervals resample matched instances 10,000 times within each family. They describe the synthetic inputs only. They exclude uncertainty from hidden generators, judge hardware and repeated timing noise. Some exploratory screens ran alongside other experiments and used a single seed. The experiments cannot establish a 0.4% uplift. A score of 914 is unverified.

## Other directions tested

* Capping the loss of poor edges and changing how window violations are priced gave inconsistent results. Cooling according to the number of genuinely changed links never improved the aggregate in the first 24-case screen.
* Reconnecting the gap left by a moved block cheaply helped planted instances but cost points on hard ones. Biasing cuts toward disagreement between routes worked better. Random chains with geometric lengths lost 0.057% on the 24-case control, while the selected history-based variant gained 0.094%.
* Pricing historical link frequency directly in the objective hurt every tested setting. Using a heavier tail for acceptance reached +0.051% in a 48-case recheck, below the chain rule alone at +0.102%. These alternatives are excluded from the submission.

## Verification and replay

The compact submission is 62,584 bytes with LF and 64,836 bytes with CRLF. Clang C++20 at -O3 produced matching assembly for the readable and compact builds on both the local timer and mock Windows process timer after filename and whitespace normalization. The Windows-specific branch passed a Clang syntax check. The native Codeforces compiler was unavailable. Both the compact build and an AddressSanitizer plus UndefinedBehaviorSanitizer build passed 60 scoring checks each, covering examples, existing tests and generated sizes from 1 to 500. Timing varies across machines.

From the extracted folder, run `sh replay.sh` with Python 3.10+ and clang++ to regenerate the submission, generate the fresh inputs and run the default comparison. The replay writes a new CSV in research_v18. To summarize the archived results without rerunning the solver, change into research_v18 and use the following commands.

```sh
python3 summary.py solver_v17_submit solver_v18_submit actual
python3 summary.py ref trial confirm
python3 summary.py ref trial verifyenergy
```

The compact and readable files are in the archive root. In research_v18, comparisons.csv contains every paired screen, checks.csv records validation and the other CSVs contain per-run results. The scripts for earlier exploratory screens reference existing project inputs outside this archive. The fresh comparison is self-contained. The CPU-only experiments changed the clock in both builds via cpu.py. The release retains V17's original timer. No submission was made.

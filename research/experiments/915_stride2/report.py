from pathlib import Path
import subprocess as sp,sys
d=Path(__file__).parent
panels=[n for n in 'screen confirm learn check paired reprice history phase final survive cover hold bill twice restartcheck'.split() if (d/(n+'.csv')).exists() and (d/(n+'.csv')).stat().st_size]
table=sp.check_output([sys.executable,d/'combined.py',*panels],text=True)
header="""# Memo1024 search experiments

All experiments start from the readable PathLK65 memo1024. The original is unchanged.

## Decision

Keep [memo1024](../../../versions/compact/pathlk65_memo1024.cpp) as the control. Five [official trials](official.md) produced 125 positive scores. Miss led these trials at 914.035, below the earlier PathLK65 high of 914.157. Duet was last at 913.874. None of the trials raised the retrospective sum of the best recorded score on each test, 914.9662 across 362 complete protocols. This statistic is neither a feasible route selection strategy nor an upper bound on future scores.

The audit covers 2,625 scored runs on 575 distinct generated inputs. No repeated profile comparison established a reliable gain. For example, Rank raised median accepted moves by 9.1% on 250 cases but scored −0.008 per 25, with a profile bootstrap interval of −0.079 to +0.062. No change was made to the baseline. Several panels ran concurrently. CPU timing reduces scheduling effects but cannot remove variation in processor frequency, cache pressure or differences from the judge.

## What takes time

On 25 fresh cases a timer around one in 256 outermost chain calls estimated a median 52% of the 1.10-second budget spent inside chainStep. This includes nested calls once. Sampling uses elapsed time inside a CPU-budgeted process and is sensitive to scheduling. Treat the share as approximate. The separate counters recorded 7.51 million recursive entries, 147.93 million proposals and 46.39 million calls to check window penalties. A separate 25-case trace of trial positions recorded 4.66% closures or successful first continuations per archived proposal versus 0.56% for the last ten ordinary trials. Backup continuations are excluded from those two percentages.

## Benchmarks

Each case uses two original solver runs with RNG seeds 12345 and 8675309. Each candidate uses 12345. Rates below are medians of per-case ratios to the mean of both controls. The iteration and acceptance counters are from the main walk. Score changes are points per 25, with standard errors computed over the 25 profile means after grouping siblings. Screening multiple variants introduces selection bias. Throughput alone does not establish better scores.

| Variant | Cases | Wins | Ties | Change | SE | Iterations | Accepted |
|---|---:|---:|---:|---:|---:|---:|---:|
"""
for line in table.splitlines():
 name,n,w,t,delta,se,it,ac,_=line.split()
 if name in ('twice','warm','twinrank'):
  header+=f'| {name} | {n} | {w} | {t} | {float(delta):+.3f} | {float(se):.3f} | — | — |\n'
  continue
 header+=f'| {name} | {n} | {w} | {t} | {float(delta):+.3f} | {float(se):.3f} | {float(it):.3f}× | {float(ac):.3f}× |\n'
header+="""
## Reproduction

From the workspace root, the scripts in research/experiments/915_stride2 generate the variants and record scores. The profiles come from research/tools/cf_local.py generate with four siblings per profile. The directories under bin/cf_local/cases use seeds 7218193 (stride2915), 991874631 (stride3915) 627114359 (stride4915), 36255773 (stride5915) 573811663 (stride6915) and 299786769 (stride7915).

| Script | Panel and siblings | CPU seconds | Change |
|---|---|---:|---|
| build.py | screen 2915/0, confirm 2915/1–2 | 1.30, 2.15 | Reuse computed window charges and stop probing when a continuation is available. Echo also reuses repairs by endpoint. |
| learn.py | learn 2915/3, check 3915/2–3 | 1.65, 2.15 | Miss remembers failed endpoint pairs. Rank decays per-agent rewards for successful trial positions and samples less promising trials. |
| pair.py | paired 3915/0 | 1.65 | Couple incoming and outgoing directed joins, or reconnect two archived edges. |
| reprice.py | reprice 3915/1 | 1.65 | Refresh incoming candidates as positions and opportunity costs change. |
| history.py | history 4915/0, final 4915/2–3 | 1.65, 2.15 | Change how trial history transfers across orientation and endpoints. |
| phase.py | phase 4915/1 | 1.80 | Limit learning to part of the search or replay the last productive trial first. |
| survive.py | survive 5915/0 | 1.65 | Reward a trial if the link is still present after later successful repairs. |
| coverage.py | cover 5915/3, hold 6915/0–1 | 1.75, 2.15 | Separate probes for previously seen and seldom seen links. |
| bill.py | bill 6915/2 | 1.75 | Vary probe depth or continuation rank using combined risk and token cost. |
| restart.py | twice 7915/0, restartcheck 7915/1–2 | 2.15 | Split the budget for large mobile routes. Iteration counters are omitted since they cover only the last walk. |

## Other validation

Duet is the submitted build of Twice. Its additional guard requires a valid incumbent and less than 35% of the time spent at the split decision. The CPU screens use the prototype. The packed builds were tested independently on 7915/3 with the default time budget and a common seed. Duet won 9, tied 7 and lost 9, gaining +0.061 ± 0.079 points across 25 cases with a maximum measured wall time of 4.821 seconds. The prototype shifted from +0.272 on the 25-case screen to −0.215 per 25 on the 50-case holdout. See duel.csv. The two-pass code preserves the current route orientation and response table, starts the second search from the best feasible route and resets the cooling statistics and the archive of route prefixes.

The input hashes and seeds for the paired comparisons are in [audit.csv](audit.csv). The same inputs were used for some additional diagnostic runs, including split.csv, so those are excluded from the distinct case count.

At the default time limit, the packed Known build scored 0.055 points below the packed memo1024 across 25 fresh 6915/3 cases, with a paired standard error of 0.130. It won 11 cases, tied 8 and lost 6. Its longest measured wall time was 4.837 s. All outputs were valid. See nominal.py and nominal.csv.

On 50 randomly selected cases with two 2.15-second baseline runs, a new 4.30-second run gained 0.112 ± 0.117 points per 25 compared with their mean. The better of the two short runs beat the long run by 0.123 ± 0.126. Both figures use paired standard errors. The short runs came from separate processes. The restart variants test the same idea with shared state and the original solver deadline. See split.py and split.csv.

## How much new ground did the search cover?

An independent instrumented run on 25 cases from 5915/1 sampled every 16,384 iterations, mapping mirrored links back to the input orientation. Across cases, memo1024 accepted 2,867,993 moves, Rank 3,095,543 and Lean 3,308,897. The sum of distinct directed links in sampled routes was 102,526, 102,416 and 102,724 respectively. At those checkpoints the incumbent improved 207, 193 and 192 times. This samples snapshots and misses changes between observations. It explains why faster acceptance is a weak selection criterion here. See novelty.csv and novstats.py.

The extra linear gain table in gate.py preserved all 12 fixed-clock routes on 5915/2. Its geometric mean throughput was 0.952×, so it was discarded.

[Official runs](official.md) and [ledger](../../results/official_results.csv)

## Where the score goes

In the first 200 Rank comparisons (learn, check, history, phase, final and survive), the quality factor gained 0.329 points per 25. Token cost lost 0.151 and risk lost 0.163. The corresponding Lean figures across screen and confirm were +0.319, −0.403 and +0.114. This decomposition uses the logarithmic mean of each pair of scores to convert changes in log factors back to additive point differences. It only measures the outputs that the local solver found. See factors.py and factors.txt.

The profile bootstrap in review.py uses 5,000 resamples of the 25 profile means. It prints the pooled change, 2.5% and 97.5% quantiles, and a sensitivity check dropping the most favorable profile. These are descriptive intervals without a correction for selecting among multiple candidates.

## Example using existing generated sources and inputs

```sh
D=research/experiments/915_stride2
for arm in memo rank miss; do
  g++-16 -O3 -march=native -std=c++23 "$D/${arm}_cpu.cpp" -o "$D/$arm"
done
PANEL=stride3915 python3 "$D/run.py" replay 2.15 23 memo repeat rank miss
python3 "$D/combined.py" replay
python3 "$D/profile_summary.py"
python3 "$D/oracle.py"
```

The *_cpu.cpp sources are for local timing only. The versions directory contains the packed judge files. The packing step checks preprocessed tokens after reversing the name map. Each submitted build also passed a 25-case short smoke run and a full-budget local case.
"""
(d/'README.md').write_text(header)

"""Recompute the tables and render the audited December snapshot."""
from analyze import *
from pathlib import Path

def signed(x,n=4):
    return (format(x,f'+.{n}f').replace('-','−') if x else format(0,f'.{n}f'))
def wlt(row):return '/'.join(str(row[x])for x in ['wins','losses','ties'])
def table(head, rows):
    cols=head.split('|')
    lines=['| '+ ' | '.join(cols)+' |','|:---|'+'---:|'*(len(cols)-1)]
    for row in rows:
        assert len(row)==len(cols)
        lines.append('| '+' | '.join(map(str,row))+' |')
    return '\n'.join(lines)
def band(q):return f"[{signed(q['lo'],5)}, {signed(q['hi'],5)}]"
results={q['contrast']:q for q in paired}
ranktab=table('Run|Points|Δ total|W/L/T|95% interval per test|Flip p|Holm p',
    [(k,format(val(total(k)),'.4f'),signed(q['delta']),wlt(q),band(q),format(q['p_flip'],'.4f'),format(q['p_flip_holm'],'.4f'))
    for k in ranking if k in results for q in [results[k]]])
def winner(q):
    s=q['best_versions'].split()
    return str(len(s))+' tied' if len(s)>1 else s[0]
testtab=table('Test|v27b|v34 Δ|Later mean Δ|Later W/L/T|Recent SD|Best − v27b|Best run',
    [(q['test'],format(q['reference'],'.4f'),signed(q['v34_delta']),signed(q['post_delta']),wlt(q),format(q['recent_sd'],'.4f'),signed(q['all_gap']),winner(q))for q in bytest])
checktab=table('Budget|Run|Local Δ|Judge Δ|Error|MAE|MAE if Δ = 0|Pearson r',
    [('2 s' if b['panel']=='trial_fair' else 'Default',b['arm'],signed(b['local_total']),signed(b['observed']),signed(b['error']),
      format(b['mae'],'.4f'),format(b['mae_no_change'],'.4f'),signed(b['r'],3))for b in bench])
othertab=table('First run minus second|Tests|Δ total|W/L/T|95% interval per test',
    [(q['contrast'].replace(' vs ',' − '),q['n'],signed(q['delta']),wlt(q),band(q))for q in special])
history=table('Run|Tests|Points|Rank|Mean ms|Max ms|Peak MB',
    [(q['run'],q['n'],format(q['points'],'.4f'),q['rank'] or '—',format(q['mean_ms'],'.0f'),q['max_ms'],q['max_MB'])for q in runs])
subtable=table('Run or average|Five largest Δ|Other 20 Δ|All 25 Δ',
    [(label, signed(effect(large,ks,base)),signed(effect(rest,ks,base)),signed(effect(T,ks,base)))for label,ks in
    [(k,[k])for k in ['v26b','v28','v33b','v33c','v34']]+[('Nine later runs',post)]])
q=results['v34']
report=f"""# Multi-Agent Collaboration Routing · Judge results through v34

**Keep v27b as the reference.** Its {val(total(base)):.10f} points lead v26b by 0.1900 and leave **{914-val(total(base)):.4f} points to reach 914**. That takes an average gain of 0.0909 per test. The highest recorded run after v27b was **v28 at 911.4238**. The latest run, v34 on GNU G++20, scored **{val(total('v34')):.10f}**, placing 12th of 40 complete runs.

The strongest reason to change the benchmark is a specific failure. At default time it predicted that v34 would improve on all five profiles with the largest estimated agent counts. **v34 lost on all five corresponding judge tests.** Those tests accounted for 83.0% of its net deficit.

## Where the points went

All changes below use the same test IDs. Positive values favor the named run over v27b unless another reference is specified.

**v34 lost 0.8971 points.** It won 7 tests, lost 16 and tied 2. Its median change was {signed(q['median'],5)} per test, far smaller than its mean change of {signed(q['mean'],5)}. Tests 10 (−0.3445), 3 (−0.1566) and 23 (−0.1390) cost 0.6401 together, or 71.4% of the net loss. Removing test 10 still leaves v34 behind by 0.5526. Its best gains came on tests 15 (+0.0977), 12 (+0.0540) and 2 (+0.0473).

Two different groups of five tests help explain the pattern. They overlap on tests 3, 10 and 23, so their contributions cannot be added.

- **Grouped by observed results.** All nine later runs lost to v27b on tests **3, 4, 5, 10 and 23**. Together these cost 0.6415 of the average 0.7002 deficit (91.6%). The other 20 tests cost only 0.0587 on average. This grouping was chosen after seeing the results. Against v26b the same five cost 0.3279. On tests **15 and 22**, all nine runs beat v27b, yet their combined average gain of 0.0971 becomes a loss of 0.0040 against v26b. The reference matters.
- **Grouped by estimated size.** The project assigns tests **3, 6, 10, 13 and 23** an estimated 497 agents each, with a recorded range of 494–500. Each of the nine later runs lost on their combined score against **both** v27b and v26b. The average loss there was 0.5411 against v27b and 0.4286 against v26b. The hidden sizes are unverified, so this identifies a group worth investigating without establishing size as the cause.

{subtable}

## How stable is the lead?

v27b beat v26b on 12 tests, lost 11 and tied 2. Its median difference was zero. Two gains, on tests 10 and 17, added 0.2721. Without both, v26b leads by 0.0820. The paired t statistic for v27b minus v26b is **+0.685**, with a 95% interval of **[−0.01530, +0.03050]** points per test. The lead on these 25 tests is exact. Evidence about fresh instances is much weaker.

To measure sensitivity to the test mix, I recomputed the winner among all 40 complete runs after omitting every possible single test and every possible set of five tests.

- v27b won **all 25** panels of 24 tests.
- On the **53,130** panels of 20 tests, v27b won **46,688 (87.88%)**, v26b won 4,429 (8.34%) and v28 won 1,062 (2.00%). Four other runs split the remaining 951. These overlapping panels measure sensitivity to omissions. They give no probability of winning on new seeds.

**How much can past results explain?** Summing the best recorded score on each test yields **{val(B(allv)):.4f}** across the whole history, or **{val(B(modern)):.4f}** using only the 18 runs from v20 onward. The difference comes entirely from v17_densegate on test 19. Even perfect hindsight across all recorded scores would recover only {val(B(allv)-total(base)):.4f} points and leave **{914-val(B(allv)):.4f}** to reach 914. New runs can exceed those individual records.

## Did the local benchmark predict the judge?

I matched the saved local comparisons to the judge by profile number. The two-second panel has 100 synthetic cases and the default-time panel has 50. Each of the 25 profiles gets equal weight. The input manifests list 150 distinct hashes. These are synthetic approximations of hidden tests. The earlier controls are retrospective checks.

Error is the local total change minus the judge change. MAE is the mean absolute error across the 25 profile changes. The comparison column shows the error from simply predicting zero change on every test. Pearson r measures whether profiles with larger local gains also tended to show larger judge gains.

{checktab}

- **The benchmark was optimistic in all six comparisons.** The comparisons reuse builds, profiles and v27b, so six errors cannot justify subtracting a fixed correction. Both v34 panels predicted a loss overall. On individual profiles, predicting zero change was more accurate than either panel for v34.
- **The largest group explains the default-time miss.** Its local estimate was +0.0597 against a judge result of −0.7446, an error of +0.8043. The remaining profiles offset 0.1481 of that error. Among the 22 profiles with nonzero changes on both sides, default time got 6 directions right and two seconds got 14.
- **The baseline seed changed the local verdict.** At default time v34 scored −0.2409 against the original v27b seed, +0.1051 against its alternate seed and −0.0679 against their mean. These are local comparisons on identical inputs. They do not estimate the judge variance of v27b.
- **Local scoring components suggest a tradeoff to test.** At default time v34 gained 0.3238 points from lower cost and 0.6653 from lower risk but lost 1.2301 from collaboration. The audit splits the score change using the logarithmic mean of the two scores times each change in log score. Judge totals alone cannot tell us which component changed there.

## Paired results and uncertainty

The ledger has **1,024 rows** across **41 run labels**. Forty have all 25 tests. v3.1_g23 lacks test 25 and is excluded from the ranking. No separate v31 or v32 scores appear in this ledger. I checked the per-test scores against the v13 repeat, v27b, v33 and v34 scorecards. The recent comparison covers the 14 recorded runs from v24 through v34, including the reference. W/L/T means wins, losses and exact ties.

{ranktab}

**Why the earlier analysis overstated the evidence.** The nine later runs produced 79 wins, 129 losses and 17 ties across 225 comparisons. Each judge test and its v27b score appear nine times. Averaging the nine differences within each test gives **10 positive, 14 negative and 1 tied**. The two-sided sign test gives **p = 0.5413**. The magnitude-sensitive sign-flip test gives **p = 0.0298**. Large losses on a few tests explain why the two summaries differ. Against v26b the average deficit falls to 0.5102 and the flip p rises to 0.0658. Excluding the four v28 variants leaves five later runs averaging −0.5412 against v27b (flip p = 0.0794).

**v34 is a borderline example.** The unadjusted paired t test gives p = 0.05008, with the upper endpoint just above zero. Its sign test gives p = 0.0931. The flip test gives p = 0.0360 before adjustment and 0.3598 afterward. Only v28c remains below 0.05 after Holm adjustment of the 13 flip tests. This provides limited evidence for ranking algorithms on fresh seeds.

**How to read the statistics.** Intervals use the paired mean ± the 97.5th percentile of Student’s t with 24 degrees of freedom times the sample standard error (23 degrees for the 24-test comparison). The sign test counts non-ties with equally likely directions under the null. The exact flip test counts independent sign assignments at least as extreme in absolute total change, assuming symmetric differences under the null. Holm adjusts for testing 13 runs against one reference. The aggregate sensitivity checks are exploratory. The fixed test mix, possible shared families, repeated tuning and selection of the best reference limit inference. These intervals describe variation across test differences under a sampling model. They cannot measure repeatability on the same inputs or predict the final score.

## Compiler, repeatability and time

{othertab}

The v3.1 comparison uses tests 1–24 on both sides. Both compiler contrasts favor G++20 in total, but neither establishes a repeatable advantage. There is no matched G++17 comparison here. The one labeled v13 repeat changed by 0.3966. Its per-test difference SD of 0.0760 cannot establish a universal threshold for promoting a new build.

v27b used 4,570 ms on average and at most 4,750 ms. v34 averaged 4,307 ms and peaked at 4,734 ms. The recent maximum was 4,765 ms, only 235 ms below the limit. Recent peak memory was 19 MB of 256 MB. The quarter-time v17 run illustrates the cost of a large time cut for that build. It cannot predict the return on an extra 100 ms for v27b.

## What to check before the next submission

1. Keep v27b as the primary baseline and v26b as a second check. Freeze the candidate and evaluation plan before opening a new set of generated cases.
2. Give each profile equal weight. Use fresh instances per profile, run every build on the same inputs with matched seed sets, and randomize execution order. Repeat identical build, seed and input combinations separately to measure timing variability.
3. Report the overall change, the largest estimated size group and its complement. Track collaboration, cost and risk separately. Check whether the result survives a second baseline seed and omission of the most favorable profile. Preserve the contest weights and avoid rules tied to hidden test IDs.
4. Compare future local predictions against the zero-change baseline and the next actual judge results. A local gain alone gives too little evidence to forecast 914.

## Per-test reference

Later columns cover the nine recorded runs after v27b. Recent SD measures spread across 14 builds and runs, including v27b. Best uses the full history. Test 7 tied across all 18 runs from v20 onward. Test 20 has a previous best 0.0866 above v27b. A stable score alone cannot establish optimality.

{testtab}

## Full judge history

{history}

The accompanying `stats_audit.zip` contains the input snapshots, calculations and verification checks. Run `python3 report.py` and then `python3 verify.py` in the extracted folder. The primary input is the project ledger `research/results/official_results.csv`. Calculations retain the supplied ten decimal places for score sums, ties and exact sign flips. Displayed results are rounded.
"""
Path('stats.md').write_text(report,encoding='utf-8')

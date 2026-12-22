"""Extend the existing judge dashboard with verified user reports."""
from pathlib import Path
from decimal import Decimal as D
from collections import defaultdict
import csv,re
from statistics36 import RESEARCH,keys,label
from judge36d import paired as recent_judge
base=RESEARCH.parent/'stats.md'
d=defaultdict(dict)
for r in csv.DictReader((RESEARCH/'results/official_results.csv').open()):
    t=int(r['test']); ver=r['version']
    assert t not in d[ver]
    d[ver][t]=D(r['points'])
totals={k:sum(v.values())for k,v in d.items()if set(v)==set(keys)}
record=max(totals,key=totals.get)
left=915-totals[record]
oracle=sum(max(a[x]for a in d.values()if x in a)for x in keys)
q=base.read_text()
intro=f"The best reported run is **{label(record)} at {totals[record]:.10f}**. "
intro+=(f"That leaves {left:.10f} points to reach 915, or {left/25:.5f} per case."if left>0 else f"It cleared 915 by {-left:.10f}.")
q=re.sub(r'(?s)## Primary comparison against v36d.*?## Historical comparisons against v27b\n\n','',q,count=1)
q=re.sub(r'(?m)^The best reported run is .*$',intro,q,count=1)
q=re.sub('Taking the highest reported score separately on each case gives [0-9.]+ ',f'Taking the highest reported score separately on each case gives {oracle:.10f}. ',q,count=1)
rows=[]
for r in csv.DictReader((RESEARCH/'results/v37/judge_summary.csv').open()):
    k=r['run']
    if r['baseline']!='v27b':continue
    assert totals[k]==D(r['points'])
    line=f"| {label(k)} | {totals[k]:.10f} | {D(r['delta']):+.5f} | {r['wins']} / {r['losses']} / {r['ties']} | {float(r['se']):.4f} | {r['max_ms']} ms | {r['peak_mb']} |"
    rows.append(line)
q=re.sub(r'(?m)^\| v37[a-z]? G\+\+.*\n','',q)
next_runs=[]
for folder in sorted((RESEARCH/'results').glob('v37?')):
    if not (folder/'judge_summary.csv').exists():continue
    for r in csv.DictReader((folder/'judge_summary.csv').open()):
        k=r['name']+'_g'+r['compiler']
        if r['baseline']=='v36d':
            next_runs.append(r)
        if r['baseline']!='v27b' or k not in totals:continue
        assert totals[k]==D(r['score'])
        import statistics as st,math
        se=st.stdev([float(d[k][i]-d['v27b'][i]) for i in keys])*math.sqrt(len(keys))
        rows.append(f"| {label(k)} | {totals[k]:.10f} | {D(r['delta']):+.5f} | {r['wlt'].replace('/',' / ')} | {se:.4f} | {int(float(r['max_ms']))} ms | {int(float(r['max_mb']))} |")
target='\n\nThe pair of unlabeled runs'
assert target in q
q=q.replace(target,'\n'+'\n'.join(sorted(rows))+target)
q=re.sub(r'(?s)## v37 test release\n.*?(?=## v36d test release)','',q)
assert len(rows)>=2
part="""## v37 test release

The [v37 file](versions/compact/v37.cpp) adds a search over the positions where two agents can meet and recalculates candidate costs using their shared predecessors. The two compiler runs averaged 912.4800310653, gaining 0.75239 over v27b. Compared with v36d on the same compiler, G++23 gained 0.54258 and G++20 lost 0.37811. The mean gain of 0.08224 has a 95% paired interval of −0.21749 to +0.38019. Cases 4, 6 and 10 still trailed v27b on both runs. See [the v37 report](research/results/analyses/v37_analysis.md), [paired judge data](research/results/v37/judge_summary.csv) and [local measurements](research/results/v37/comparisons.csv).

"""
q=q.replace('## v36d test release',part+'## v36d test release',1)
table="| Reported run | Total | Change vs v27b"
assert table in q
primary=["## Primary comparison against v36d","",
  "[Gap to 915](research/results/v37/headroom.md) · [Experimental changes](research/results/v37/exploration.md) · [Papers and tests](research/experiments/v37/literature.md)","",
  "Use the [exact v36d file](versions/compact/v36d.cpp) as the main reference. Compare like compilers and identical inputs. The best single v36d run used G++20. Its two runs averaged 912.3977944303.","",
  "| Run | v36d | v37 | Change | W / L / T |",
  "|---|---:|---:|---:|---:|"]
for r in sorted(csv.DictReader((RESEARCH/'results/v37/judge_summary.csv').open()),key=lambda row:row['run']):
    if not r['baseline'].startswith('v36d_'):continue
    primary.append(f"| G++{r['run'][-2:]} | {totals[r['baseline']]:.5f} | {D(r['points']):.5f} | {D(r['delta']):+.5f} | {r['wins']} / {r['losses']} / {r['ties']} |")
primary+=["","The compiler-averaged change on the judge is **+0.08224**, with a 95% paired interval of −0.21749 to +0.38019. The data do not establish an improvement. [Judge and local evidence](research/results/analyses/v37_analysis.md).",""]
for r in csv.DictReader((RESEARCH/'results/v37/comparisons.csv').open()):
    if r['vs']=='v36d' and (r['series'].startswith('Fresh') or r['series']=='Default time'):
        primary+=['{} across {} inputs, **{:+.4f} per 25** against v36d, with a 95% family interval of {:+.4f} to {:+.4f} and {} wins/losses/ties.'.format(r['series'],r['n'],float(r['delta']),float(r['low']),float(r['high']),r['WLT']),'']
        if int(r['fails']):
            primary+=['The v37 total includes {} failed run(s) scored as zero. These account for {:+.4f} of the change. See [the timing analysis](research/results/analyses/v37_analysis.md).'.format(r['fails'],float(r['failure'])),'']
primary+=["## Recent submissions against v36d","",
    "Pair by case and compiler, then average the two differences for each case. The 95% interval resamples 25 cases together with both compiler observations. W/L/T counts the signs of these 25 averages. The v36b labels are provisional.","",*recent_judge(),"",
    "[Per-case differences](research/results/v37/judge_against_v36d_by_case.csv) · [Intervals and adjusted tests](research/results/v37/judge_against_v36d.csv)","",
    "## Historical comparisons against v27b","",""]
directions=RESEARCH/'results/analyses/v37b_analysis.md'
if directions.exists():
    primary[2]+=' · [v37b test build](research/results/analyses/v37b_analysis.md)'
    primary[2]+=' · [Best observed cases](research/results/v37/hindsight.md)'
    if (RESEARCH/'results/analyses/v37c_analysis.md').is_file():
        primary[2]+=' · [v37c results](research/results/analyses/v37c_analysis.md)'
    if next_runs:
        p=['### New results','',
          '| Run | v36d | Candidate | Change | W/L/T | 95% paired interval |',
          '|---|---:|---:|---:|---:|---:|']
        for x in next_runs:
            c='mean' if x['compiler']=='mean' else 'G++'+x['compiler']
            p.append(f"| {x['name']} {c} | {D(x['control']):.5f} | {D(x['score']):.5f} | {D(x['delta']):+.5f} | {x['wlt']} | {float(x['lo']):+.5f} to {float(x['hi']):+.5f} |")
        p+=['','The mean row averages the two differences within each test before counting wins, losses and ties. v37b passed all 50 runs. Its change from v36d drops to +0.05000 over the other 23 cases when cases 10 and 23 are excluded. See [v37b results](research/results/analyses/v37b_analysis.md) and [regional search tests](research/results/v37/frozen.md).','','### Original v37','']
        if 'v37c_g20' in totals and 'v37c_g23' in totals:
            p[-2:-2]=['v37c also passed all 50 tests. Its compiler average gained 0.06119 against v36d. Cases 10 and 23 provided 0.17734 and the other 23 lost 0.11615. [Judge results and compact checks](research/results/analyses/v37c_analysis.md).','']
        primary[6:6]=p
q=q.replace(table,'\n'.join(primary)+table,1)
if q!=base.read_text():base.write_text(q)
print(record,totals[record],left,'hindsight',oracle)

import csv,statistics as st
from pathlib import Path
from decimal import Decimal as D
data=list(csv.DictReader(open('language.csv')))
assert len(data)==100
def vals(k):return sorted([r for r in data if r['arm']==k],key=lambda r:r['file'])
def total(k):return sum(D(r['points'])for r in vals(k))
def diff(a,b):return [D(x['points'])-D(y['points'])for x,y in zip(vals(a),vals(b))]
def wlt(d):return ' / '.join(str(sum(z for z in group))for group in [[v>0 for v in d],[v<0 for v in d],[v==0 for v in d]])
def m(k):return max(float(r['time'])for r in vals(k))
d=diff('v25','v24');l=diff('v24','legacy24')
z=Path('research.md').read_text()
insert='''## C++23 comparison on new cases

Each of 170 fresh inputs was run once on each C++23 solver at a two-second limit, with eight workers and the order shuffled within each case. All 510 outputs passed. Deltas are scaled to a set of 25. The 95% bootstrap intervals group the four seeds of a modeled scenario together. They measure variability in the synthetic set and exclude errors in the generator and machine-to-machine differences.

| Inputs | Count | Δ vs v20 | Δ vs v24 | 95% interval vs v24 | Wins / losses / ties vs v24 |
|---|---:|---:|---:|---:|---:|
| Four new seeds per modeled scenario | 100 | +1.633 | +0.105 | −0.077 to +0.299 | 37 / 35 / 28 |
| No planted links | 40 | +2.818 | +0.067 | −0.376 to +0.557 | 15 / 25 / 0 |
| Cost, gain, risk, ties and roles | 30 | +1.989 | −0.055 | −0.627 to +0.513 | 15 / 12 / 3 |
| Combined | 170 | +1.974 | +0.068 | | 67 / 72 / 31 |

In the 100 modeled cases, the additive contributions were +0.1402 points from collaboration, +0.0393 from cost, and −0.0747 from risk. They are the changes in the three log-score terms scaled by the logarithmic mean of the scores, expressed per 25. The overall difference of +0.0676 is smaller than the estimated standard error of 0.0952. These results do not establish a reliable improvement over v24.

## Default time and compiler control

I ran four single-threaded executables on each of the 25 previously used local holdout inputs, with six workers, no seed or time override and order shuffled within each case. Wall time includes process launch and exit. CPU time and resident memory come from each process. Scores are raw scorer totals. Wall time is reported separately from score.

| Solver | Standard | Valid | Under 5 s | Mean wall s | Max wall s | Peak MiB | Local points |
|---|---|---:|---:|---:|---:|---:|---:|
'''
for a in ['v20','v24','v25','legacy24']:
 r=vals(a)
 insert+=f"| {a if a!='legacy24' else 'v24'} | {'C++23' if a!='legacy24' else 'C++20'} | {sum(int(t['valid']) for t in r)} | {sum(int(t['under_5s']) for t in r)} | {st.mean(float(t['time'])for t in r):.4f} | {m(a):.4f} | {max(float(t['peak_mib'])for t in r):.2f} | {total(a):.10f} |\n"
insert+=f"""
v25 changed the local 25-case score by **{sum(d):+.6f}** against C++23 v24, with {wlt(d)} wins / losses / ties. All 100 archived orders were rescored. The local C++23 change for identical v24 source relative to C++20 was {sum(l):+.6f} raw points with {wlt(l)} wins / losses / ties. A single time-driven comparison mixes code generation, startup and run-to-run variation. All five recent official scores use C++23. The compiler experiment cannot explain their differences.

@TIME@

"""
z=z.replace('## How I selected',insert+'## How I selected')
z=z.replace('## What the judge measured','**Recommendation. Keep v24 as the current submission.** v25 is a tested research candidate. Its measured differences from v24 are too small to support a change based on these results. There is no official score for v25.\n\n## What the judge measured')
z=z.replace('@TIME@',Path('timing.md').read_text().strip())
Path('../../results/analyses/v25_analysis.md').write_text(z)

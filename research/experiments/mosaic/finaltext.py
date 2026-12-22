from pathlib import Path
import re,csv,statistics as st,collections
d=Path(__file__).parent
s=(d/'start.md').read_text()
b=(d/'body.md').read_text().replace('each of 17','each of 18')
b=b.replace('These experiments reused', '''| [Position-specific choices](../experiments/mosaic/timedchoice.log) | For each possible change of endpoint, look up the graph value at its proposed time. Charge the lost value relative to the best possible time. Peak pilot improvement of 0.04053 on 12 wide cases, with 10 wins. |
 
These experiments reused''').replace('0.0110. |\n\n|','0.0110. |\n|')
r=collections.defaultdict(dict)
for x in csv.DictReader(open('bin/cf_local/runs/choice100/scores.csv')):
 assert x['status']=='OK'
 r[x['file']][x['arm']]=float(x['points'])
assert len(r)==100
m=lambda a:25*st.mean(z[a]for z in r.values())
a0=.5*(m('v38_original')+m('repeat38'))
rows=[]
for arm,title in [('chronochoice','ChronoChoice'),('chronos','Chronos repeat')]:
 v=[row[arm]-.5*(row['v38_original']+row['repeat38']) for row in r.values()]
 t=sum(x>0 for x in v),sum(x<0 for x in v),sum(x==0 for x in v)
 rows.append(f"| [{title}](../experiments/mosaic/choice100.log) | {a0:.4f} | {m('v36d'):.4f} | {m(arm):.4f} | {st.mean(v)*25:+.4f} ± {st.stdev(v)*2.5:.4f} | {t[0]} / {t[1]} / {t[2]} |")
s=s.replace('\n\nThe [paired summary]', '\n'+'\n'.join(rows)+'\n\nThe [paired summary]')
s=s.replace('The strongest change after accounting for the repeat of ArcMarket was +0.0695 per 25 for [Chronos](../../versions/compact/chronos.cpp), with a paired standard error of 0.0905.',(d/'conclusion.txt').read_text().strip())
s=s.replace('On the packed comparison','On the first packed comparison')
s=s.replace('The local scorer [independently validated](../experiments/mosaic/rescored.log) all 1,400 outputs','The local scorer [independently validated](../experiments/mosaic/rescored_final.log) all 1,900 outputs')
s=s.replace('The maximum across the three candidate panels','The maximum across the first three candidate panels')
s=s.replace('The [paired summary]', 'The [four comparisons](../experiments/mosaic/final.log) used the same 100 inputs. [Repeated measurements](../experiments/mosaic/pooled.log) are averaged within input before computing SE. [ChronoChoice](../../versions/compact/chronochoice.cpp) is a [time-specific extension](../sources/former_names/solver_chronochoice.cpp) of Chronos.\n\nThe [paired summary]')
end=(d/'end.md').read_text().replace('The three archived comparisons','The four archived comparisons').replace('market100 chronos100\n','market100 chronos100 choice100\n')
end=end.replace('Run from the workspace', 'ChronoChoice uses 64,925 bytes including CRLF. Its checks are in the [fixed-clock log](../experiments/mosaic/parity3.log) and [source hashes](../experiments/mosaic/choice_sha256.log).\n\nRun from the workspace')
Path('research/results/analyses/mosaic.md').write_text(s+(d/'shadow.md').read_text()+b+end)
out=Path('research/results/analyses/mosaic.md')
t=out.read_text().replace('all 14 outputs per case from the three comparisons, including six v38 outputs, would gain only 0.808 per 25 over the mean of those six v38 results','all 19 outputs per case from the four comparisons, including eight v38 outputs, would gain only 0.877 per 25 over the mean of those eight v38 results')
t=t.replace('The maximum across the first three candidate panels was 2.492 seconds.','The maximum across all four panels was 2.492 seconds.').replace('The [paired summary](../experiments/mosaic/total.log)','The [paired summary](../experiments/mosaic/final.log)')
t=t.replace('from a feasible schedule ordered by input price per output token','from a feasible schedule that prioritizes high input price per output token')
out.write_text(t)
out.write_text(out.read_text().replace("ChronoChoice uses 64,925 bytes including CRLF.", "ChronoChoice uses 64,925 bytes including CRLF and passed the same four GCC builds."))

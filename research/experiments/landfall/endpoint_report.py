import csv,statistics as st
from pathlib import Path
d=Path(__file__).parent
a=[]
for q in csv.DictReader((d/'land_replay.csv').open()):
 f=Path('bin/stride/land_replay')/('_'.join(q[k]for k in ('case','seed','arm'))+'.log')
 n,ok,same,x,y,delta,slack=map(float,f.read_text().split())
 a.append((q['case'],q['seed'],int(n),int(ok),int(same),x,y,delta,slack))
assert len(a)==200
with (d/'direct_endpoint.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('case seed snapshots eligible previously_stored original_gain endpoint_gain delta_logscore relative_budget_slack'.split());w.writerows(a)
for k,j in [(0,2),(1,3),(1,4),(1e-10,5),(1e-10,6),(1e-10,7)]:
 print(j,sum(v[j]>=k for v in a),'min',min(v[j]for v in a),'max',max(v[j]for v in a))
print('capacity',sum(v[2]==3840 for v in a),'worse',sum(v[7]<-1e-10 for v in a),'budget < 2%',sum(v[8]<.02 for v in a))

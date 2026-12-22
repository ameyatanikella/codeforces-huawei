"""Recheck each saved permutation with the supplied scorer and compare recorded fields."""
import csv,hashlib,statistics as st,sys,subprocess,os
from decimal import Decimal
from pathlib import Path
from collections import defaultdict
arms=['v20','v25','v26','v26b'];root=Path('../research_v20/bench_shadow_holdout')
b=Path(os.environ['BINDIR']);orders=b/'orders_b' if len(sys.argv)<2 else Path(sys.argv[1])
r=list(csv.DictReader(open('standard_b.csv')));assert len(r)==100
d=defaultdict(dict)
for x in r:
 f,a=x['file'],x['arm']
 assert a in arms and a not in d[f] and x['valid']=='1' and x['exit']=='0' and x['log']==''
 o=orders/(Path(f).stem+'_'+a+'.out')
 assert hashlib.sha256(o.read_bytes()).hexdigest()==x['sha256_order']
 t=subprocess.check_output([b/'score',root/f,o],text=True)
 v=dict(y.split(': ',1)for y in t.splitlines()if ': ' in y)
 assert v['valid']=='yes' and v['points']==x['points'] and v['cost']==x['cost']+' / '+x['B']
 assert v['risk']==x['E'] and v['gain']==x['G']
 assert (float(x['time'])<5)==(int(x['under_5s'])==1)
 d[f][a]=x
assert len(d)==25 and set(d)=={p.name for p in root.glob('*.in')}
with open('../../results/scorecards/v26b_default_time.csv','w')as f:
 w=csv.writer(f)
 w.writerow(['local_instance']+[a+'_'+k for a in arms for k in ['points','wall_s','cpu_s','peak_mib']]+['v26b_minus_v20','v26b_minus_v25','v26b_minus_v26','v26b_cost','budget','v26b_valid','v26b_under_5s'])
 for key in sorted(d):
  q=d[key];x=q['v26b']
  w.writerow([key]+[q[a][k]for a in arms for k in ['points','time','cpu_s','peak_mib']]+[Decimal(x['points'])-Decimal(q[a]['points'])for a in arms[:3]]+[x[k]for k in ['cost','B','valid','under_5s']])
print('All 100 outputs independently rescored.')
for a in arms:
 z=[q[a]for q in d.values()]
 ts=[float(x['time'])for x in z];peak=max(z,key=lambda x:float(x['peak_mib']))
 print(a,'total',sum(Decimal(x['points'])for x in z),'wall min mean max',min(ts),round(st.mean(ts),6),max(ts),'slowest',z[ts.index(max(ts))]['file'],'CPU max',max(float(x['cpu_s'])for x in z),'peak MiB',peak['peak_mib'],peak['file'],'under 5s',sum(int(x['under_5s'])for x in z))
for a in arms[:3]:
 diff=[Decimal(q['v26b']['points'])-Decimal(q[a]['points'])for q in d.values()]
 print('v26b vs',a,sum(diff),'W/L/T',sum(x>0 for x in diff),sum(x<0 for x in diff),sum(x==0 for x in diff))

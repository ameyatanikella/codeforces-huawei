import csv,random,statistics as st,math,sys
from collections import defaultdict
from pathlib import Path
d=Path(__file__).parent
def compile_result(label):
 rows=list(csv.DictReader((d/(label+'.csv')).open()))
 results=defaultdict(lambda:defaultdict(dict))
 for r in rows:
  k,s,arm=r['case'],int(r['seed']),r['arm']
  assert s not in results[arm][k]
  results[arm][k][s]=float(r['points'])
 seeds=sorted(set(int(r['seed'])for r in rows))
 groups=sorted(set(r['case']for r in rows))
 assert len(seeds)==4 and len(groups)*len(seeds)*len(results)==len(rows)
 controls=[name for name in ['summit','repeat']if name in results]
 by=lambda arm,f:[results[arm][f][s]for s in seeds]
 base={f:st.mean(st.mean(by(name,f))for name in controls)for f in groups}
 low={f:st.mean(min(by(name,f))for name in controls)for f in groups}
 for arm in sorted(results):
  cluster=defaultdict(list)
  for f in groups:cluster[f[:3]].append(st.mean(by(arm,f))-base[f])
  x=[st.mean(vals)for vals in cluster.values()]
  mu=25*st.mean(x);se=25*st.stdev(x)/math.sqrt(len(x))
  z=[st.mean(by(arm,f))for f in groups]
  t=[float(r['time'])for r in rows if r['arm']==arm]
  bad=sum(int(r['cost'])<0 or int(r['cost'])>int(r['budget'])for r in rows if r['arm']==arm)
  gain=[25*st.mean(results[arm][f][s]-st.mean(results[c][f][s]for c in controls)for f in groups)for s in seeds]
  yield [label,arm,len(groups),bad,round(max(t),4),round(st.mean(z)*25,6),round(25*st.mean(min(by(arm,f))for f in groups),6),round(mu,6),round(se,6),round(25*st.mean(min(by(arm,f))-low[f]for f in groups),6),round(min(st.mean(by(arm,f))-base[f]for f in groups),6),sum(a>1e-7 for a in x),sum(a< -1e-7 for a in x),*[round(v,6)for v in gain]]
if __name__=='__main__':
 with (d/'validation.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow('suite arm cases invalid max_wall mean25 min_seed_per_case25 delta25 family_se25 worst_seed_per_case_delta25 worst_single_mean_delta family_wins family_losses seed_12345 seed_87643 seed_236639 seed_731509'.split())
  for run in sys.argv[1:]:
   for row in compile_result(run):
    w.writerow(row)
    print(row[0],row[1],*row[7:10],row[13:])

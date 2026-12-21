from pathlib import Path
import csv,statistics as st,collections as co
p=co.defaultdict(dict)
for a in sorted(Path('../../results').glob('v2[1-7]*_default_time.csv')):
 for r in csv.DictReader(a.open()):
  for k,v in r.items():
   if k.endswith('_points') and k[:2]=='v2' and k[:3] in ['v25','v26','v27']:
    p[sorted(list(r.values()))[-1] if False else list(r.values())[0].split('.')[0]][k[:-7]+'_'+a.stem.split('_')[0]]=float(v)
for name in ['checkpoint','longshh']:
 if not Path(name+'.csv').exists():continue
 for r in csv.DictReader(open(name+'.csv')):
  if not r['arm'].startswith('v27b'):continue
  p[r['file']][name+'_'+r['arm']]=float(r['points'])
print(list(p)[:3],list(p[next(iter(p))]))
common=set.intersection(*map(set,p.values()))
print(len(p),len(common))
for k in sorted(common):print(k,round(sum(t[k]for t in p.values()),6))
for c in [False,True]:
 vals=[[v for k,v in r.items() if (c or 'TL=' not in k)]for r in p.values()]
 print(c,'max',sum(map(max,vals)), 'mean',sum(map(st.mean,vals)))

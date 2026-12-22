from pathlib import Path
import csv,statistics as st,sys,math,collections
by=collections.defaultdict(list)
for name,arm in zip(sys.argv[1::2],sys.argv[2::2]):
 d=collections.defaultdict(dict)
 for r in csv.DictReader(open(name+'.csv')):
  q=float(r['points']);assert q>0
  d[r['case'],r['seed']][r['arm']]=q
 for (case,seed),v in d.items():
  if arm in v and 'base' in v:
   by[case.split('/')[1][:3]].append(v[arm]-st.mean([v[k] for k in ('base','rep') if k in v]))
print(' '.join(f'{p} {st.mean(a):+.3f}({len(a)})' for p,a in sorted(by.items())))
print('Sum %+.4f SE %.4f'%(sum(st.mean(a) for a in by.values()),math.sqrt(sum(st.variance(a)/len(a) for a in by.values() if len(a)>1))))

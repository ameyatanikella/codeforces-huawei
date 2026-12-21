import sys,statistics as st,csv,math,random
from collections import defaultdict
from pathlib import Path
def report(tag):
 a={}
 r=list(csv.DictReader(Path(__file__).with_name(tag+'.csv').open()))
 for v in r:a.setdefault(v['arm'],{})[v['case'],int(v['seed'])]=float(v['points'])
 keys=sorted(set.intersection(*(set(b)for b in a.values())))
 if not keys:return
 seeds=sorted({i for f,i in keys})
 base=[k for k in ('summit','repeat')if k in a]
 f0={key:st.mean(a[k][key]for k in base)for key in keys}
 print(tag,len(keys),'orders per arm. invalid',sum(int(v['cost'])<0 or int(v['cost'])>int(v['budget'])for v in r),'slowest',max(float(v['time'])for v in r))
 for arm in sorted(a):
  d={i:a[arm][i]-f0[i]for i in keys}
  groups=defaultdict(list)
  for (f,i),v in d.items():groups[f].append(v)
  mu=25*st.mean(d.values());values=[st.mean(v)for v in groups.values()]
  se=25*st.stdev(values)/math.sqrt(len(values))if len(values)>1 else 0
  mins=[min(a[arm][f,i]for i in seeds)-st.mean(min(a[b][f,i]for i in seeds)for b in base) for f in groups if len(groups[f])==len(seeds)]
  print('%-9s %+.4f ± %.4f  worstΔ %+.4f   per-seed'%(arm,mu,se,25*st.mean(mins)if mins else 0.),' '.join('%+.3f'%(25*st.mean(v for (f,j),v in d.items() if i==j))for i in seeds))
if __name__=='__main__':
 for tag in sys.argv[1:]:report(tag)

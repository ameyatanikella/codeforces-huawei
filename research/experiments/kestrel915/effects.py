from pathlib import Path
import csv,statistics as st,collections
root=Path('research/experiments/sparrow')
agg=collections.defaultdict(list); features={}
for row in csv.DictReader((root/'hemlock100.csv').open()):
 group=row['panel'][-1];stem=row['case']
 if (group,stem) not in features:
  f=Path('bin/sparrow',dict(W='willow',A='aspen',S='spruce',B='birch')[group],stem+'.in')
  lines=f.read_bytes().splitlines();n=int(lines[0].split()[0]);m=int(lines[3*n+1])
  mob=st.mean(int(r)-int(l)for l,r in (x.split()for x in lines[-n:]))/n
  features[group,stem]=[n,m/n,mob,mob/(1+m/n)]
 agg[row['factor']].append((group,features[group,stem],float(row['points'])))
for j,k in enumerate(['size','density','mobility','mobility/density']):
 cut=st.median(x[j]for x in features.values())
 print(k,round(cut,3),'low/high effects from WA and SB')
 for fac,r in agg.items():
  vals=[st.mean(x for a,b,x in r if a in t and (b[j]>cut)==h)for t in ('WA','SB')for h in (0,1)]
  if (vals[0]-vals[1])*(vals[2]-vals[3])>.009:print(fac,*['%+.3f'%u for u in vals])

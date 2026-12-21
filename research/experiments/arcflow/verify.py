"""Rescore archived native solutions and attribute the actual points differences."""
import subprocess as sp,math,csv,statistics as st,sys
from collections import defaultdict
from pathlib import Path
for label in sys.argv[1:]:
 d=Path('bin')/label
 data=defaultdict(dict); src=Path('bin/cf_local/cases/s1217a') if 'holdout' not in label else Path('research/experiments/research_v20/bench_shadow_holdout')
 for r in csv.DictReader((d/'scores.csv').open()):
  file=r['file'];name=r['arm']
  f=src/((file.rsplit('_',1)[0] if file.startswith('p') else file)+'.in')
  route=d/(name+'_'+file+'.out')
  b=sp.check_output(['bin/scorer',f,route],text=True).splitlines()
  assert b[0]=='valid: yes' and float(b[-1].split()[-1])==float(r['points'])
  x=b[1].split()
  data[file][name]=float(r['points']),float(x[1])/float(x[3]),float(b[3].split()[-1])*.002
 print(label, len(data),'cases',sum(map(len,data.values())),'verified')
 for k in sorted(next(iter(data.values()))):
  delta=[];cost=[];risk=[];scores=[]
  for t in data.values():
   assert k in t and 'base' in t and 'repeat' in t
   p,c,e=t[k];scores.append(p)
   dc=dr=0.
   for j in ('base','repeat'):
    q,b,a=t[j];m=(p-q)/math.log(p/q) if p!=q else q
    dc+=.5*m*(b-c);dr+=.5*m*(a-e)
   delta.append(p-.5*(t['base'][0]+t['repeat'][0]));cost.append(dc);risk.append(dr)
  print('%10s total %.4f delta %+.4f se %.4f quality %+.4f cost %+.4f risk %+.4f WLT %d/%d/%d'%(k,sum(scores),sum(delta),st.stdev(delta)*len(delta)**.5,sum(delta)-sum(cost)-sum(risk),sum(cost),sum(risk),sum(v>0 for v in delta),sum(v<0 for v in delta),sum(v==0 for v in delta)))

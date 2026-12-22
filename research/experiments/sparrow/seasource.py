"""Gather repeated original controls by generator parameters.
Use only old completed panels. Keys include raw budget and case name."""
import json,csv,hashlib,math,statistics as st
from pathlib import Path
from collections import defaultdict,Counter
d=Path(__file__).parent;b=Path('bin/sparrow')
def manifest():
 f=defaultdict(list);configs={}
 for p in sorted(b.glob('*/manifest.json')):
  name=p.parent.name
  if name.startswith(('band','foreshore')):continue
  j=d/(name+'.json')
  if not j.exists():continue
  h=json.load(open(j));items=h.get('profiles',[])
  if len(items)!=25:continue
  for v in json.load(open(p))['cases']:
   slot=v.get('profile')
   if not slot or not v.get('budget'):continue
   sp=items[slot-1]
   if sp.get('family')!=v['family']or sp.get('n')!=v['n']:continue
   configs[name,slot]=sp
   f[v['id'],int(v['budget'])].append((name,v))
 return {k:v[0]for k,v in f.items()if len(v)==1},configs
def source():
 F,C=manifest();R=defaultdict(lambda:defaultdict(dict));cnt=Counter()
 want={'dunlin_min','dunlin_min:r','kagu_min','kagu_min:r'}
 for path in sorted(d.glob('*.csv')):
  if path.name.startswith(('solstice','cord','inlay','skein','timeCoast0','freight','firstFlight','lattice')):continue
  with path.open(errors='ignore')as inp:
   if inp.readline().strip()!='case,name,points,time,cost,budget,gain,risk':continue
   for line in inp:
    fields=line.strip().split(',')
    if len(fields)!=8:continue
    p,a,y,t,cost,budget,gain,risk=fields
    if a not in want or not int(budget):continue
    key=p,int(budget)
    if key not in F or float(y)<=0:continue
    name,v=F[key]
    R[name,v['profile']][p,path.stem][a]=(float(y),float(t))
 out=defaultdict(lambda:defaultdict(list))
 for k in R:
  for (p,tag),group in R[k].items():
   if set(group)!=want:continue
   y,t=zip(*group.values())
   if max(t)-min(t)>.28:continue
   sec=st.median(t)
   out[k][p].append((tag,round(sec,2),st.mean(y),st.stdev(y)))
 return C,out
if __name__=='__main__':
 C,V=source()
 print('profiles',len(C),len(V))
 for f in sorted(set(n for n,_ in V)):
  v=[t for (a,h),t in V.items()if a==f]
  ws=[s for t in v for q in t.values()for s in q]
  print(f,len(v),sum(map(len,v)),len(ws),*map(lambda k:round(k,3),[st.median(q[1]for q in ws),max(q[-1]for q in ws),max(st.mean(r[-1]for s in t.values()for r in s)for t in v)]))

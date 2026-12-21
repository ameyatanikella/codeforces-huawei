"""Compare .50 versus .34 at fixed source and time, averaging a
synthetic profile once. Separate comparisons to the anchor from
the effect of the allowance. Include complete campaigns only."""
from release_pairs import *
import json
b=Path('bin/sparrow')
def campaigns():
 meta={}
 by=defaultdict(list)
 used=[]
 for sh in sorted(d.glob('b*.sh')):
  for l in sh.read_text().splitlines():
   if 'bench.py 'not in l:continue
   t,folder,seed,tl=l.split('bench.py ')[1].split()[:4]
   if t in used or tl=='default'or not 1.5<=float(tl)<=2.1 or not (d/(t+'.csv')).exists():continue
   p=folder.split('/')[-1]
   if not (b/p/'manifest.json').exists():continue
   with (d/(t+'.csv')).open()as f:r=list(csv.DictReader(f))
   if not r or 'kagu_min' not in {u['name']for u in r}:continue
   cases={z['case']for z in r};arms={z['name']for z in r}
   if len(cases)*len(arms)!=len(r)or not {'kagu_min','dunlin_min','spinnaker'}<=arms:continue
   if not p in meta:meta[p]={x['id']:x for x in json.loads((b/p/'manifest.json').read_text())['cases']}
   used.append(t)
   for (_,c),u in load([t]).items():
    z=meta[p][c];n=z['n']
    if not {'kagu_min','dunlin_min','spinnaker'}<=set(u):continue
    diff=compare_pair(u['kagu_min'],u['dunlin_min'])
    old=compare_pair(u['kagu_min'],u['spinnaker'])[0]
    by[p,z['profile']].append([*diff,old,n,z['arcs']/n,z['mean_span']/n,z['anchors']/z['budget'],z['qsum']/n])
 print(' '.join(used))
 return [list(map(st.mean,zip(*v)))for v in by.values()]
def brief(tag,q):
 v,c,e,g,s,*_=zip(*q)
 print('%-13s %3d %+.4f %.4f %3d/%3d %+.3f %+.3f %+.3f %+.3f'%(tag,len(q),st.mean(v),st.stdev(v)/len(v)**.5,sum(x>1e-7 for x in v),sum(x< -1e-7 for x in v),st.mean(c),st.mean(e),st.mean(g),st.mean(s)))
def analyze():
 q=campaigns()
 print('Kagu minus Dunlin  n  delta   SE   W/L  bill risk quality  vs Spinnaker')
 brief('all',q)
 for j,(k,p)in enumerate([('N',400),('arcs/N',1),('span/N',.5),('anchor/B',.8),('Q/N',40)],5):
  for b in [False,True]:
   v=[r for r in q if (r[j]>p)==b]
   if len(v)>3:brief(k+('>'if b else '<=')+str(p),v)
if __name__=='__main__':analyze()

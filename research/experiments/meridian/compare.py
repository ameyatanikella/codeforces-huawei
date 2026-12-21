from panel import *
from functools import lru_cache
import json
@lru_cache(maxsize=48)
def load(name):
 root=next(p/name for p in [B,Path('bin/kestrel915'),Path('bin/sparrow')] if (p/name/'manifest.json').is_file())
 meta=json.load((root/'manifest.json').open())['cases']
 return {x['id']:x for x in meta}
def fingerprint(case,points):
 f,c=case.split('/')
 q=load(f)[c];n=q['n']
 rate=q['arcs']/n;w=q['mean_span']/n
 return dict(n=n,width=w,density=rate,bill=float(points['cost'])/float(points['budget']),quality=float(points['gain'])/n,risk=float(points['risk'])/n,level=float(points['points']),q=q['qsum']/n)
def speed(tag):
 data=read(tag)
 sub=[]
 for case,d in data.items():
  try:m=fingerprint(case,d['kagu'])
  except (KeyError,StopIteration):continue
  cols=['mr01','kagu','mr01:r','kagu:r','dunlin','pricing:0']
  if not all(c in d for c in cols+['mr01@6','kagu@6']):continue
  scores=[float(d[t]['points'])for t in cols]
  full=[float(d[t+'@6']['points'])for t in cols[0:2]]
  s0=st.mean(scores);s1=st.mean(full)
  sub.append((m,s1-s0,st.stdev(scores),s1-float(d['v38_original']['points'])))
 def line(rows):
  v=[st.mean(x) for x in list(zip(*rows))[1:]]
  return ' '.join(f'{k*25:.2f}'for k in v)
 print('3x time | within-case sd | vs old')
 print(len(sub),line(sub))
 for k in sub[0][0]:
  order=sorted(sub,key=lambda p:p[0][k]);cnt=len(order)//4
  print(k,' | '.join(f'{a[0][0][k]:.3g} '+line(a)for a in [order[i*cnt:(i+1)*cnt]for i in range(4)]))
def pool(tags,*solvers):
 diffs=defaultdict(list)
 for tag in tags.split(','):
  for case,d in read(tag).items():
   if 'kagu:r' not in d or 'kagu' not in d:continue
   y=st.mean(float(d[k]['points'])for k in ['kagu','kagu:r'])
   try:m=fingerprint(case,d['kagu'])
   except (StopIteration,KeyError):continue
   for s in solvers:
    if s in d:
     a=st.mean(float(d[k]['points'])for k in [s,s+':r']if k in d)
     diffs[s].append([m,25*(a-y)])
 for s,rows in diffs.items():
  def stat(v):
   v=list(v)
   return f'{st.mean(v):+.2f} ({st.stdev(v)/len(v)**.5:.2f})' if len(v)>1 else '-'
  print(s,len(rows),stat(v for m,v in rows))
  if 'DETAIL' in os.environ:
   for k,t in [('density',1.5),('width',.5),('quality',70),('risk',.23),('bill',.8),('n',410)]:
    print(k,t,stat(v for m,v in rows if m[k]<=t),stat(v for m,v in rows if m[k]>t))
if __name__=='__main__':
 if len(sys.argv)>1:pool(*sys.argv[1:])
 else:speed('time2ok')

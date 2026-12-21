"""Matched scores over many reruns. Treat siblings, repeat runs, and
other uses of the same generator family as one cluster for uncertainty."""
from aggregate import *
import math
tags=['diveB','diveX','radarB','radarX','guidingB','guidingX','laneB','laneX','gateX','gateB2','fiscalB','fiscalX','sieveB','sieveX','twinB','twinX','replyB','replyX','indigo1','cirrusB','cirrusX','bendB','bendX','flareB','flareX','dartB','dartX','jointB','jointX']
def table(tags,base,names=None):
 T=defaultdict(lambda:defaultdict(list));norm=defaultdict(lambda:defaultdict(list)); wins=defaultdict(int)
 for tag in tags:
  if not (d/(tag+'.csv')).exists():continue
  rows=read([tag],base)
  for k,v in rows.items():
   if min(v.values())<=0.:continue
   if names and not set(names)<=set(v):continue
   med=st.median(v.values());spread=max(.004,1.48*st.median(abs(a-med) for a in v.values()))
   group='broad' if tag.rstrip('2').endswith('B') else 'mixed' if tag.endswith('X') else tag
   for name in v:
    if name==base or (not names and ':' in name) or (names and name not in names):continue
    u=25*(v[name]-v[base])
    T[name][group,k[:3]].append(u)
    norm[name][group,k[:3]].append(max(-3.,min(3.,(v[name]-v[base])/spread)))
    wins[name]+=u>1e-5
 print(f'control={base}    pairs families   gain   err     z  win%  sparse B / mixed X')
 for a in sorted(T):
  v=[st.mean(h)for h in T[a].values()]
  z=[st.mean(h)for h in norm[a].values()]
  if len(v)<5:continue
  n=sum(map(len,T[a].values()))
  out=[]
  for group in ['broad','mixed']:
   sub=[st.mean(h)for (p,_),h in T[a].items()if p==group]
   out.append('%+.3f'%st.mean(sub)if sub else '-')
  print('%-18s%4d   %2d   %+.3f %.3f %+.2f %5.1f'%(a,n,len(v),st.mean(v),st.stdev(v)/math.sqrt(len(v)),st.mean(z),wins[a]*100/n),*out)
if __name__=='__main__':table(os.getenv('TAGS',' '.join(tags)).split(),os.getenv('BASE','spinnaker'),sys.argv[1:])

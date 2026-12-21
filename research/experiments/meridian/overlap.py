from panel import *
import json,functools
@functools.lru_cache()
def manifest(group):
 return {y['id']:y for y in json.load((B/group/'manifest.json').open())['cases']}
def route(tag,case,name):
 a=B/tag/(case.replace('/','_')+'_'+name+'.out')
 if tag.endswith('ok'):
  for t in [tag[:-2]+'retry',tag[:-2]]:
   a=B/t/a.name
   if a.exists():break
 return [int(x)-1 for x in a.read_text().split()]
def outgoing(p):
 n=len(p)
 out=[None]*(n+1)
 for u,v in zip([n]+p,p+[n]):out[u]=v
 return out
def inv(p):
 q=[0]*len(p)
 for j,i in enumerate(p):q[i]=j
 return q
def stats(p,q,refs):
 n=len(p)
 pic=inv(p);nxt=outgoing(p)
 x=outgoing(q)
 db=list(map(outgoing,refs))
 rem=inv(nxt)
 switches=[i for i in range(n+1)if x[i]!=nxt[i]]
 used=set();cycles=[]
 for v in switches:
  if v in used:continue
  k=0
  while v not in used:used.add(v);k+=1;v=rem[x[v]]
  cycles.append(k)
 changes=[abs(i-pic[v])for i,v in enumerate(q)]
 dist=sorted(abs(pic[u]-pic[v]) for u,v in zip(q,q[1:]) if nxt[u]!=v)
 denom=max(len(dist),1)
 old=0
 for j in range(n-1):
  u=q[j];v=q[j+1]
  if v!=nxt[u]and any(d[u]==v for d in db):old+=1
 nd=max(len(switches),1)
 common=sum(all(d[i]==nxt[i]for d in db) for i in range(n+1))
 lost=sum(all(d[i]==nxt[i]for d in db) for i in switches)
 return [100*len(switches)/(n+1),sum(changes)/n,sum(d>10 for d in changes)*100/n,
     (sum(dist)/denom),100*sum(d>n*.15 for d in dist)/denom,100*max(cycles,default=0)/nd,100*old/denom,common*100/(n+1),100*lost/max(common,1)]
def gather(tag):
 data=read(tag)
 groups=defaultdict(list)
 for case,v in data.items():
  if 'kagu@6' not in v or 'mr01@6' not in v:continue
  group,k=case.split('/')
  m=manifest(group)[k]
  X=[route(tag,case,a)for a in ['kagu','kagu:r','dunlin','mr01','mr01:r','pricing:0']]
  Y=[route(tag,case,a)for a in ['kagu@6','mr01@6']]
  diff=25*(st.mean(float(v[j]['points'])for j in ('kagu@6','mr01@6'))-st.mean(float(v[j]['points'])for j in ('kagu','kagu:r','dunlin','mr01','mr01:r','pricing:0')))
  a=stats(X[0],Y[0],X[1:]);b=stats(X[4],Y[1],X[:4]+X[5:])
  t=[diff]+list(map(st.mean,zip(a,b)))
  groups[group].append(t)
  groups['wideDAG'if m['mean_span']/m['n']>.45 and m['arcs']>m['n']else 'wide'if m['mean_span']/m['n']>.45 else 'narrow'].append(t)
  groups['fast repeat'].append([0]+stats(X[0],X[1],X[2:]+Y[:1]))
  groups['slow repeat'].append([0]+stats(Y[0],Y[1],X[1:]))
  groups['all'].append(t)
 print('panel n gain changed% moved distance>10% jump jump>15% maxcycle% recovered% stable% lost%')
 for g,d in groups.items():print(f'{g:13}',len(d),*(f'{st.mean(x):.2f}'for x in zip(*d)))
if __name__=='__main__':gather('time2ok')

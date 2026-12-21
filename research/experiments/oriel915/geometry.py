"""Compare two independently reached local optima through their relative permutations."""
from bench import *
def succs(p):
 n=len(p);r=[-1]*(n+1)
 for a,b in zip([n]+p,p+[n]):r[a]=b
 return r
def geometry(p,q):
 n=len(p)
 if n<40:return
 nextp,nextq=succs(p),succs(q)
 inv=[0]*(n+1);pos=[0]*(n+1)
 for i,u in enumerate(p):pos[u]=i
 for i,u in enumerate(nextp):inv[u]=i
 depth=[0]*(n+1);disp=[];mis=[];cross=[]
 last=-1;current=0;far=0
 for i,u in enumerate(q):
  j=pos[u];d=abs(j-i)
  if nextp[u]!=nextq[u]:mis.append(d)
  disp.append(d)
  depth[min(i,j)]+=1;depth[max(i,j)]-=1
  far=max(far,j)
  if far==i:cross.append(i-last);last=i
 cumul=[];y=0
 for t in depth:y+=t;cumul.append(y//2)
 loops=[];seen=set()
 for i in range(n+1):
  if i in seen or nextp[i]==nextq[i]:continue
  j=i;cycle=[]
  while j not in seen:
   cycle.append(pos[j]);seen.add(j);j=inv[nextq[j]]
  loops.append((len(cycle),max(cycle)-min(cycle)))
 changed=len(seen)
 if changed==0:return [1]+[0]*13
 return [1-changed/(1+n),st.mean(d>0 for d in disp),st.mean(disp),st.median(mis or [0]),st.mean(d>25 for d in disp),st.mean(cumul),max(cumul),len(loops),max(cross)/n,len(cross),max(l for l,t in loops)/changed,sum(l for l,t in loops if l<=8)/changed,sum(l for l,t in loops if t<=35)/changed,sum(l for l,t in loops if t>n*.5)/changed]
def study(tag,ref,other):
 vals=collections.defaultdict(list)
 for p in sorted((B/tag).glob('*_'+ref+'.out')):
  other0=p.with_name(p.name[:-len(ref)-4]+other+'.out')
  if not other0.exists():continue
  pp,qq=([int(a)-1 for a in x.read_text().split()]for x in [p,other0])
  if len(pp)<100:continue
  v=geometry(pp,qq)
  for key in [p.name.split('-')[0],'~all']:vals[key].append(v)
 print(tag,ref,other,'n agree% moved% mean median far25% avgX maxX loops longest% breaks bigcycle% short% local35% far50%')
 for k,t in sorted(vals.items()):
  print('%-14s %3d'%(k,len(t)),*['%5.1f'%(st.mean(x)*(100 if j in[0,1,4,8,10,11,12,13]else 1)) for j,x in enumerate(zip(*t))])
if __name__=='__main__':study(*sys.argv[1:])

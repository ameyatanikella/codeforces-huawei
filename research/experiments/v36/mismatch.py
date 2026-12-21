from pathlib import Path
import csv,os,sys,collections as co,math,itertools
D=Path(os.environ['D'])
def delta(name,k,arm=None,base='v27b',n=8):
 p=D/k.split('_')[0]/(k+'.in') if not k.startswith('shh')else Path('../research_v20/bench_shadow_holdout')/(k+'.in')
 f=p.open();N,L,B=map(int,next(f).split())
 q,o,p,z=zip(*[list(map(float,next(f).split()))for _ in range(N)])
 G=[list(map(float,next(f).split()))for _ in range(N)]
 R=[list(map(float,next(f).split()))for _ in range(N)]
 edges=int(next(f));pred=co.defaultdict(list);suc=co.defaultdict(list)
 for _ in range(edges):
  u,v=map(int,next(f).split());pred[v-1].append(u-1);suc[u-1].append(v-1)
 lo,hi=zip(*[[int(t)-1 for t in next(f).split()]for _ in range(N)])
 row={r['arm']:r for r in csv.DictReader(open(name+'.csv')) if r['file']==k}
 if arm is None:arm=max(row,key=lambda z:float(row[z]['points']))
 def get(a):
  s=[int(t)-1 for t in (D/name/(k+'_'+a+'.out')).read_text().split()]
  return s,{v:i for i,v in enumerate(s)}
 A,a=get(base);C,c=get(arm)
 score=float(row[base]['points'])
 inv=1./(sum(q)+float(row[base]['G']))
 net=[0.]*N;cnt=[0]*N
 for i,u in enumerate(A):
  for v in A[i+1:]:
   if c[u]<c[v]:continue
   d=score*(o[u]*p[v]-o[v]*p[u])/B
   net[u]+=d;net[v]+=d;cnt[u]+=1;cnt[v]+=1
 def con(H,h,x):
  a=h[x];v0=H[a-1]if a>0 else -1;v1=H[a+1]if a<N-1 else -1
  def w(u,v):return 0 if min(u,v)<0 else score*(G[u][v]*inv-.002*R[u][v])
  return w(v0,x)+w(x,v1),v0,v1
 print(k,base,arm,'delta',round(float(row[arm]['points'])-score,4),'token',round(sum(net)*.5,4),'inversions',sum(cnt)//2,'nmove',sum(a[u]!=c[u]for u in A))
 print('u output p window a→b pins movable range token link +- changed')
 for x in sorted(A,key=lambda i:-abs(net[i]))[:n]:
  g,pr,fr=con(A,a,x);t,nr,nf=con(C,c,x)
  print(x,int(o[x]),int(p[x]),(lo[x],hi[x]),a[x],c[x],(len(pred[x]),len(suc[x])),(max([lo[x]]+[a[u]+1 for u in pred[x]]),min([hi[x]]+[a[u]-1 for u in suc[x]])),round(net[x],4),round(t-g,4),int(pr!=nr)+int(fr!=nf))
if __name__=='__main__':delta(*sys.argv[1:])

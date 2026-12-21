import csv,math,os,statistics as st,collections as co
from pathlib import Path
D=Path(os.environ["D"])
def split(q):
 a=next(i for i,x in enumerate(q)if i!=x);b=max(i for i,x in enumerate(q)if i!=x)+1
 q=q[a:b];p=[v for i,v in enumerate(q)if not i or v!=q[i-1]+1]
 ln=len(p);s={v:i for i,v in enumerate(sorted(p))};p=[s[v]for v in p]
 return len(q),ln,reduce(p),frontier(p),max(abs(i-x+a) for i,x in enumerate(q))
def reduce(p):
 t=1
 while len(p)>1:
  best=len(p);u=0;l=0
  for i in range(len(p)):
   x=y=p[i]
   for j in range(i+1,min(len(p),i+best-1)):
    x=min(x,p[j]);y=max(y,p[j])
    if y-x==j-i:best=j-i+1;u=i;l=x;break
   if best==2:break
  t=max(t,best)
  if best==len(p):break
  p=[z-(best-1 if z>l else 0)for z in p[:u]+[l]+p[u+best:]]
 return t
def frontier(p):
 a=set(range(len(p)));g=1
 for x in p:
  a.remove(x);g=max(g,sum(z-1 not in a for z in a))
 return g
if __name__=='__main__':
 group=co.defaultdict(list)
 with open('arity.csv','w')as f:
  w=csv.writer(f);w.writerow('file delta span pieces arity gaps maxshift'.split())
  for p in sorted((D/'traces').glob('*.log')):
   for l in p.read_text().splitlines():
    a=l.split()
    if not a or a[0]!='WIN':continue
    t=list(map(int,a[6:]));n=len(t)//2
    loc={x:i for i,x in enumerate(t[:n])}
    b=split([loc[x]for x in t[n:]])
    w.writerow([p.stem,float(a[5])]+list(b));group[p.stem.split('_')[-1]].append((float(a[5]),*b))
 for key,z in group.items():
  print(key,len(z),'score median arity, maxgap',*[round(st.median(t),2)for t in zip(*z)])
  for i in [2,4,6,8,12,15]:print(i,'share order, points',round(st.mean(t[3]<=i for t in z),3),round(sum(t[0]for t in z if t[3]<=i)/sum(t[0]for t in z),3))

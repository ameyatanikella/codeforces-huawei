# Learn only across independently generated instances. Comparing within an
# instance removes its score level and any fixed (constant) features.
import sys,os,math,csv,statistics as st,collections
from pathlib import Path
b=Path('bin/sparrow');d=Path(__file__).parent
names='F Best Live Bill G Risk Debt Pressure Temp Novel Turn Active Accepted Steps Freedom Block Edge Slack RegClip Reg Loss Loss2 Owe Tail Earn Tax TaxClip Trust Strong Reward2 Agree Top Other Lock GapReg StableTax StableReg Worst P94 P05'.split()
assert len(names)==40
# During soft-window exploration a vertex with no legal neighbor
# can have a sentinel price. Keep every trajectory. Exclude just the
# three unbounded statistics of negative residuals on every case.
usable=[i for i in range(40) if i not in (20,21,24)]
def get(tags):
 groups=collections.defaultdict(list)
 for tag in tags:
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if not r['name'].startswith('outlook:')or float(r['points'])<=0.:continue
   p=b/tag/(r['case']+'_'+r['name']+'.log')
   if not p.exists():continue
   for row in csv.reader(p.open()):
    if row[0]!='outlook':continue
    v=list(map(float,row[2:]))
    if len(v)!=len(names)or not all(map(math.isfinite,v)):continue
    groups[tag,r['case'],int(row[1])].append(v+[math.log(float(r['points']))])
 return groups
def center(groups):
 z=collections.defaultdict(list)
 for (tag,c,t),pts in groups.items():
  if len(pts)<6:continue
  p=list(zip(*pts));y=st.stdev(p[-1])
  if y<.00002:continue
  avg=list(map(st.mean,p))
  for r in pts:z[tag,c[:3],t].append([x-m for x,m in zip(r,avg)])
 return z
def mean(v):return sum(v)/len(v)
def scale(data):
 a=list(zip(*data))
 return [max(1.e-10,math.sqrt(mean([q*q for q in t])))for t in a]
def dot(x,y):return sum(a*b for a,b in zip(x,y))
def ridge(cols,rows,reg):
 w=scale(rows);A=[[r[j]/w[j]for r in rows]for j in list(cols)+[-1]]
 n=len(cols);m=[[dot(X,Y)for Y in A]for X in A[:-1]]
 for i in range(n):m[i][i]+=reg*len(rows)
 for i in range(n):
  inv=1./m[i][i]
  for j in range(n+1):m[i][j]*=inv
  for k in range(n):
   if k==i:continue
   x=m[k][i]
   for j in range(n+1):m[k][j]-=x*m[i][j]
 return [m[i][-1]*w[-1]/w[j]for i,j in enumerate(cols)]
def cor(x,y):return dot(x,y)/max(1e-30,math.sqrt(dot(x,x)*dot(y,y)))
def analyze(z):
 print('step  n    F   Best Live Bill    G    E   past mix  all    weights')
 J=[0,1,2,3,6,9,10,15,18,22,23,25,27,30,32]
 for t in range(1,20):
  valid=[[],[],[]];actual=[]
  for parity in (0,1):
   train=[r for (tag,c,time),v in z.items()if time==t and int(c[1:])%2!=parity for r in v]
   test=[r for (tag,c,time),v in z.items()if time==t and int(c[1:])%2==parity for r in v]
   if not test or not train:continue
   for j,L in enumerate(([0,1,2],J,usable)):
    coef=ridge(L,train,.078)
    for r in test:valid[j].append(sum(r[k]*a for k,a in zip(L,coef)))
   actual.extend(test)
  if len(actual)<20:continue
  y=[r[-1]for r in actual];coef=ridge(J,actual,.078);w=scale(actual)
  effects=sorted([(a*w[k]/w[-1],names[k])for k,a in zip(J,coef)],key=lambda x:-abs(x[0]))
  print('%3d%5d'%(t*5,len(actual)),*['%+.2f'%cor([r[k]for r in actual],y)for k in range(6)],*['%+.2f'%cor(q,y) for q in valid],' '.join('%s%+.2f'%(name,a)for a,name in effects[:6]),flush=True)
if __name__=='__main__':
 analyze(center(get(sys.argv[1:]or ['outlookB','outlookX'])))
 if len(sys.argv)>1:
  from tournament import getall,display
  cases=getall(sys.argv[1:])
  for key in sys.argv[1:]+['both']:
   group={k:v for k,v in cases.items() if k[0]==key or key=='both'}
   print(key,len(group),'eligible cases')
   display(group,[1,2,4,6,8,10,12,15,18,19])

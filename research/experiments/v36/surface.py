"""Paired effects by instance. External analytic libraries are unnecessary."""
import csv,sys,os,math,statistics as st,collections as co,random
from pathlib import Path
from math import sqrt
names='active memory target final price persist onset warm gate hard pressure pref crossed fan beam live prior gap block glue width degree'.split()
obs='N arcs slack tight reach stable sharp avg norm large sum cap cost quality risk'.split()
def data(g):
 d=co.defaultdict(dict);root=Path(os.environ['D'])/g
 for r in csv.DictReader(open(g+'.csv')):
  d[r['file']][r['arm']]=r
 center='policy:GRID='+'1'*len(names)
 n=max(map(len,d.values()))
 for k,v in d.items():
  if center not in v or len(v)<n:continue
  path=root/(k+'_'+center+'.err')
  feat=[list(map(float,s.split()[1:])) for s in path.read_text().splitlines()if s.startswith('FACT ')]
  if not feat:continue
  def get(a):return float(v[a]['points'])
  def net(a):
   q=v[a];x=v['v27b'];a=get(a);t=get('v27b');w=(a-t)/math.log(a/t)if a!=t and a*t>0 else t
   c=(int(x['cost'])-int(q['cost']))/int(q['B'])*w;e=.002*(float(x['E'])-float(q['E']))*w
   return [a-t,a-t-c-e,c,e]
  pts=[]
  for a in v:
   if a==center or not a.startswith('policy:GRID='):continue
   code=a.split('=')[1];reg=[int(c)-1 for c in code]
   b='policy:GRID='+''.join(str(1-x)for x in reg)
   if a>=b:continue
   yt=net(a);yz=net(b);yc=net(center)
   pts.append((reg,[(x-y)*.5 for x,y in zip(yt,yz)],[(x+y)*.5-u for x,y,u in zip(yt,yz,yc)]))
  fam='model' if '_N' in k else 'shift' if k.startswith('g') else 'axes'
  yield k,fam,feat[0],pts,[net(a)[0]for a in [center,'fullhist','v20']]+[st.mean(net(a)[0]for a in v if a.startswith('policy'))]
def slope(rows,key=0):
 xs=[];ys=[];b=[]
 for k,f,feat,p,ctrl in rows:
  for d,odd,even in p:
   ys.append(odd[key]);b.append(even[key]);xs.append(d)
 n=len(xs);col=list(zip(*xs));u=[sum(x*x for x in z) for z in col]
 m=st.mean(b);z=[[t*t for t in x]for x in col]
 return [[25*sum(t*y for t,y in zip(c,ys))/max(1,v),25*sum(t*(y-m)for t,y in zip(h,b))/max(1,v*(1-v/n))] for c,h,v in zip(col,z,u)]
def split(rows):
 out=slope(rows)
 partitions=[[j for j in rows if j[1]==f]for f in ['model','shift','axes']]
 groups=[slope(z) if z else [(0,0)]*len(names) for z in partitions]
 same=co.defaultdict(list)
 for k,r in enumerate(rows):same[r[0].split('_')[1] if '_N' in r[0] else r[0]].append(r)
 batches=list(same.values())
 # Cluster influence of the odd contrasts, linearized at the sample ratio.
 odds,curves=[],[]
 for g in batches:
  q=[];e=[]
  for i,t in enumerate(names):
   v=0;t=0
   for k,f,feat,p,ctrl in g:
    for d,o,c in p:
     v+=d[i]*(25*o[0]-d[i]*out[i][0]);t+=d[i]**2
   q.append(v);e.append(t)
  odds.append(q);curves.append(e)
 print('rows',len(rows),'fitted, altered, single-factor',*[len(z)for z in partitions])
 print('center fullhist v20 policyavg vs v27b (per25)',*[round(25*st.mean(t),4)for t in zip(*(r[4]for r in rows))])
 print('name slope SE curve then by broad stratum')
 for i,t in enumerate(names):
  s=sqrt(sum(v[i]*v[i]for v in odds))/max(1,sum(v[i] for v in curves))
  print('%10s'%t,*['%+.3f'%a for a in [out[i][0],s,out[i][1],*[g[i][0] for g in groups]]])
if __name__=='__main__':
 rows=[r for g in sys.argv[1:]for r in data(g)]
 split(rows)

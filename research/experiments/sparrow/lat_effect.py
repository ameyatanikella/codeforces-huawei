"""Ridge estimates from randomized paired experiments. Group errors by
generator family. Negative and positive draws share a search seed."""
from latitude import axes
from collections import defaultdict
from pathlib import Path
import statistics as st,sys,csv,math
b=Path('bin/sparrow');d=Path(__file__).parent
def dot(a,b):return sum(x*y for x,y in zip(a,b))
names=[x[0]for x in axes]
def load(tags):
 rows=[]
 for tag in tags:
  v=defaultdict(dict)
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if not r['name'].startswith('latitude:')or float(r['points'])<=0:continue
   j=int(r['name'].split(':')[1]);c=r['case']
   p=b/tag/(c+'_'+r['name']+'.log')
   h={ss[0]:list(map(float,ss[1:]))for line in p.read_text().splitlines()if (ss:=line.split())}
   if 'lat' not in h or 'metric'not in h:continue
   v[c][j]=(h['lat'],float(r['points']),*h['metric'])
  for c,g in v.items():
   if len(g)<12:continue
   spread=max(.25,25*st.stdev(r[1]for r in g.values()))
   for j,(x,h,it,ac) in g.items():
    if j%2 or j+1 not in g:continue
    q,w,steps,acc=g[j+1]
    assert len(x)==len(names)and all(a==-b for a,b in zip(x,q))
    dz=12.5*(h-w)
    rows.append(((tag,c[:3]),x,dz,dz/spread,.5*math.log(it/steps),.5*math.log((ac+1)/(acc+1))))
 return rows

def inverse(X,ridge):
 n=len(X)
 m=[[dot(x,y) for y in X]+[float(i==j)for j in range(n)]for i,x in enumerate(X)]
 for i in range(n):m[i][i]+=ridge*len(X[0])
 for i in range(n):
  inv=1./m[i][i];m[i]=[x*inv for x in m[i]]
  for j in range(n):
   if i!=j:
    a=m[j][i];m[j]=[x-a*y for x,y in zip(m[j],m[i])]
 return [row[n:]for row in m]
def fit(rows,variable=3,ridge=.035):
 X=list(zip(*(r[1]for r in rows)));y=[r[variable]for r in rows]
 A=inverse(X,ridge);g=[dot(x,y)for x in X]
 v=[dot(g,t)for t in A]
 clusters=defaultdict(lambda:[0.]*len(X))
 for r in rows:
  residual=r[variable]-dot(v,r[1]);u=clusters[r[0]]
  for j,t in enumerate(r[1]):u[j]+=residual*t
 se=[math.sqrt(sum(dot(t,c)**2 for c in clusters.values())) for t in A]
 return list(zip(v,se))
def report(tags):
 rows=load(tags)
 g=fit(rows);raw=fit(rows,2);steps=fit(rows,4);acc=fit(rows,5)
 tagfits=[fit([r for r in rows if r[0][0]==tag]) for tag in tags]
 print(len(rows),'matched pairs',len(set(r[0]for r in rows)),'families')
 print('axis            scaled    se   t    raw    se  steps%    ok%   coefficients on',*tags)
 for i in sorted(range(len(g)),key=lambda j:-abs(g[j][0])/g[j][1]):
  v,se=g[i]
  print('%-14s %+.3f %.3f %+4.1f %+.3f %.3f %+5.1f %+5.1f'%(names[i],v,se,v/se,*raw[i],steps[i][0]*100,acc[i][0]*100),*['%+.3f'%a[i][0]for a in tagfits])
if __name__=='__main__':report(sys.argv[1:])

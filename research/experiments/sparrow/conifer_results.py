"""Contrast signs within opposite pairs. A stage cannot affect an earlier
checkpoint, which provides a built-in noise measurement. For each treatment,
use the final score effect on the first 50 as discovery. Recheck on the final
50 without changing thresholds. Ratios among work counts are on a log scale."""
from conifer import phaseNames
from release_pairs import *
b=Path('bin/sparrow')
def read(tags):
 data=load(tags);rows=[]
 for (tag,c),g in data.items():
  signs=[];scores=[]
  for i in range(33):
   n='conifer:'+str(i)
   assert len(g[n])==1
   f=(b/tag/(c+'_'+n+'.log')).read_text().splitlines()
   a=next(l for l in f if l.startswith('conifer '))
   j,mask=map(int,a.split()[1:]);assert i==j
   s=[list(map(float,l.split()[1:])) for l in f if l.startswith('stage ')]
   assert [v[0]for v in s]==[0,1,2],(tag,c,n,s)
   assert all(v[1]>v[2]>0 for v in s)
   assert s[0][4]<=s[1][4]<=s[2][4]<=g[n][0][0]+1.e-6
   it=[v[1]for v in s];ac=[v[2]for v in s]
   work=[100*math.log(q-p) for h in [it,ac]for p,q in zip([0]+h,h)]
   scores.append([25*g[n][0][0]]+[25*v[4] for v in s]+[25*v[5] for v in s]+work)
   signs.append(tuple(1 if mask>>k&1 else -1 for k in range(16)))
  assert len(set(signs[:32]))==32
  assert all(all(x==-y for x,y in zip(signs[j],signs[j+1])) for j in range(0,32,2))
  xx=list(zip(*signs[:32]))
  assert all(sum(x*y for x,y in zip(a,h))==32*(i==j) for i,a in enumerate(xx) for j,h in enumerate(xx))
  y=list(zip(*scores[:32]))
  out=[[sum(a*c for a,c in zip(s,q))/16 for q in y]for s in xx]
  ctrl=compare_pair(g['conifer:32'],g['dunlin_min'])[0]
  rows.append((tag,c,out,ctrl))
 assert len(rows)==25*len(tags)
 return rows
def ss(x):
 x=list(x);return st.mean(x),st.stdev(x)/len(x)**.5
def report(tags):
 rows=read(tags)
 print('n',len(rows),'center vs Dunlin %+.4f %.4f'%ss(r[3]for r in rows))
 print('axis       final SE | incumbent at 32%,72%,98% | live | log steps% | log accepted%')
 with (d/('conifer%d.csv'%len(rows))).open('w')as f:
  w=csv.writer(f);w.writerow('panel case axis gain inc0 inc1 inc2 live0 live1 live2 work0 work1 work2 accepted0 accepted1 accepted2'.split())
  for t,c,o,g in rows:
   for a,u in zip(phaseNames,o):w.writerow([t,c,a]+u)
 for i,a in enumerate(phaseNames):
  y=list(zip(*(r[2][i]for r in rows)))
  print('%-9s %+.3f %.3f'%(a,*ss(y[0])),*['%+.3f'%st.mean(v) for v in y[1:7]],*['%+.1f'%st.mean(v)for v in y[7:]])
 signs=[]
 for i,a in enumerate(phaseNames):
  m,e=ss(r[2][i][0]for r in rows[:50]);signs.append((abs(m)/(e+1e-8),i,1 if m>0 else -1))
 for k in [3,6,10]:
  top=sorted(signs,reverse=True)[:k]
  print('directions',*[phaseNames[i]+('+'if x>0 else '-')for t,i,x in top])
  for name,sub in [('discovery',rows[:50]),('confirmation',rows[50:])]:
   if sub:print(name,'sum of contrasts %+.4f %.4f'%ss(sum(v*r[2][j][0]for t,j,v in top)for r in sub))
 assess(tags,['kagu_min','spoonbill_min','dunlin_min','v36d','v38_original','spinnaker','falcon_min','courser_min','sunbird_min','kinglet_min','nene_min','kea_min','puffbird_min'])
if __name__=='__main__':report(sys.argv[1:])

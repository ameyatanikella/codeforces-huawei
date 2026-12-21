"""Crossed randomized effects, measured within cases. Freeze discovery
on the first two generators. Compare on the other two independently."""
from hemlock import factorNames
from release_pairs import *
b=Path('bin/sparrow')
def experiments(tags):
 rows=load(tags);by=[]
 for (t,c),v in rows.items():
  u={};q=[]
  for j in range(33):
   nm='hemlock:'+str(j)
   assert nm in v and len(v[nm])==1
   lines=(b/t/(c+'_'+nm+'.log')).read_text().splitlines()
   val={l.split()[0]:l.split()[1:]for l in lines if l}
   arm,mask=map(int,val['hemlock'])
   it,ac=map(int,val['counts'])
   assert j==arm and it>=ac>0
   u[mask]=v[nm],it,ac
   q.append((mask,v[nm],it,ac))
  assert len({e[0]for e in q[:32]})==32
  assert all(q[j][0]^q[j+1][0]==65535 for j in range(0,32,2))
  out=[];xs=[]
  for j in range(0,32,2):
   mask,w,it,ac=q[j];other,q0,it0,ac0=q[j+1]
   xs.append([1 if mask>>z&1 else -1 for z in range(16)])
   out.append([*compare_pair(w,q0),100*math.log(it/it0),100*math.log(ac/ac0)])
  cross=list(zip(*xs))
  assert all(sum(x*y for x,y in zip(l,h))==16*(i==j) for i,l in enumerate(cross)for j,h in enumerate(cross))
  effects=[[sum(y*z for y,z in zip(x,v))/16. for v in zip(*out)]for x in cross]
  ctrl=compare_pair(v['hemlock:32'],v['kagu_min'])[0]
  by.append((t,c,effects,ctrl))
 return by
def brief(q):
 x=list(q)
 return st.mean(x),st.stdev(x)/len(x)**.5
def metrics(rows):
 return [list(zip(*(x[i]for t,c,x,m in rows)))for i in range(16)]
def report(tags):
 rows=experiments(tags);assert len(rows)==25*len(tags)
 pick=metrics(rows)
 print('inputs',len(rows),'unchanged implementation vs release %+.3f (%.3f)'%brief(v[-1] for v in rows))
 print('variable         points  SE    bill    risk  quality  log steps% log accepts%   contributions by set')
 for i,nm in enumerate(factorNames):
  x,bc,r,q,t,a=pick[i]
  print('%-15s %+.3f %.3f %+.3f %+.3f %+.3f     %+5.1f    %+5.1f    '%(nm,*brief(x),*map(st.mean,[bc,r,q,t,a]))+' '.join('%+.3f'%st.mean(h[i][0]for g,c,h,m in rows if g==v)for v in tags))
 with (d/('hemlock'+str(len(rows))+'.csv')).open('w')as f:
  w=csv.writer(f);w.writerow('panel case factor points bill risk quality work accepted'.split())
  for t,c,x,m in rows:
   for nm,r in zip(factorNames,x):w.writerow([t,c,nm,*r])
 if len(tags)<2:return
 train=metrics([v for v in rows if v[0]in tags[:2]])
 feature=[]
 for j,q in enumerate(train):
  v,se=brief(q[0])
  feature.append((abs(v)/max(se,1.e-6),j,1 if v>0 else -1))
 chosen=sorted(feature,reverse=True)[:4]
 print('first half',[(factorNames[j],k)for _,j,k in chosen])
 prior={'quick_archive':1,'fan_archive':1,'rescue':1,'movement':-1,'relief':1,'coal':1}
 def apply(f):
  for tag in [tags[:2],tags[2:],tags]:
   trials=[sum(sign*x[j][0]for _,j,sign in f)for t,c,x,m in rows if t in tag]
   if trials:print(','.join(tag),'sum %+.3f (%.3f)'%brief(trials))
 print('prior archive rescue movement relief coal')
 apply([(0,factorNames.index(k),v)for k,v in prior.items()])
 print('four estimated')
 apply(chosen)
if __name__=='__main__':report(sys.argv[1:])

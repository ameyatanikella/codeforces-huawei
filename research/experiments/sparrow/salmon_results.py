"""Full-factorial means, estimable within each independently drawn family."""
from paired import *
from salmon import parameters
from pathlib import Path
b=Path('bin/sparrow')
def read_all(tags):
 obj=stack(tags,'skua_min')
 obs=[]
 for (tag,case),rec in obj.items():
  if not all('salmon:'+str(i)in rec for i in range(49)):continue
  cols=[]
  for i in range(49):
   h='salmon:'+str(i)
   l=next(z for z in (b/tag/(case+'_'+h+'.log')).read_text().splitlines()if z.startswith('salmon '))
   _,j,it,ac,a,rate,c,p,mem,factor,count=l.split()
   assert int(j)==i==int(a)+4*int(rate)+16*int(c)
   q=parameters(i)
   assert float(q['rate'])==float(p)and int(q.get('expiry',6))==int(mem)and float(q.get('aversion',.6))==float(factor)and int(q.get('shortlist',5))==int(count)
   cols.append([25*(rec[h]-rec['skua_min']),math.log(int(it)),math.log(1+int(ac))])
  obs.append(cols)
 return obs
def choose(j):return [j%4,j//4%4,j//16]
def draw(v,cond):
 return [st.mean(z)for z in zip(*(u for i,u in enumerate(v[:48])if all(choose(i)[j]==x for j,x in cond.items())))]
def diff(x,y):return [a-b for a,b in zip(x,y)]
def report(q):
 v,it,ac=zip(*q)
 return '%+.3f (%5.3f), %d/%d, steps %+.1f%% accepted %+.1f%%'%(st.mean(v),st.stdev(v)/len(v)**.5,sum(h>1e-7 for h in v),len(v),100*st.mean(it),100*st.mean(ac))
def main(tags):
 rows=read_all(tags)
 print(len(rows),'families, effects relative to level 0')
 assert len(rows)>1
 for i,(k,m)in enumerate([('archive',4),('rescue',4),('failure',3)]):
  for j in range(1,m):print(k,j,report([diff(draw(v,{i:j}),draw(v,{i:0}))for v in rows]))
 for j in [6,10,22,26,47,48]:print(j,'vs 0',report([diff(v[j],v[0])for v in rows]))
 print('steps in log percentage points. archive means vs 0 for each rescue rate')
 for i in range(4):
  print(i,*['%+.3f'%st.mean(draw(v,{0:i,1:j})[0]-v[0][0] for v in rows)for j in range(4)])
if __name__=='__main__':main(sys.argv[1:])

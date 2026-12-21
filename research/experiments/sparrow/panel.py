"""Matched order quality. Average repetitions, then siblings, before
estimating uncertainty. Eligible strata depend only on the inputs."""
from aggregate import *
from math import sqrt,exp,log,comb
from functools import lru_cache
b=Path('bin/sparrow')
@lru_cache(None)
def feature(p):
 with p.open()as f:
  n=int(f.readline().split()[0])
  for j in range(3*n):f.readline()
  m=int(f.readline().strip())
  for j in range(m):f.readline()
  w=[tuple(map(int,f.readline().split()))for j in range(n)]
  mob=st.mean(y-x for x,y in w)/n
  fixed=sum(x==y for x,y in w)/n
 return (n,m/n,mob,fixed)
def classify(k):
 n,m,mob,fixed=k
 return [0,1+(m>=.2)+(m>=2),4+(mob>=.35)+(mob>=.75),7+(n>=390),9+(fixed>=.01)]
def table(tags,names,base):
 rows=defaultdict(lambda:defaultdict(lambda:defaultdict(list)))
 labels='all sparse medium dense rigid moderate loose compact large flexible fixed'.split()
 for tag in tags:
  pa,folder=tag.split(':')
  matched=read([pa],base)
  for case,v in matched.items():
   if min(v.values())<=0 or not set(names)<=set(v):continue
   f=feature(b/folder/(case+'.in'))
   for i in classify(f):
    for name in names:
     delta=v[name]-v[base]
     rows[i][folder,case[:3]][name].append(25*delta)
 print('base',base)
 print('%-11s %3s %3s '%('condition','fam','n'),*['%9s'%s.replace('_min','')[:9] for s in names])
 for i,groups in sorted(rows.items()):
  avg={name:[st.mean(row[name])for row in groups.values()]for name in names}
  n=sum(len(row[names[0]])for row in groups.values())
  print('%-11s %3d %3d '%(labels[i],len(groups),n),*['%+9.3f'%st.mean(avg[name])for name in names])
  if not i and len(groups)>2:
   print('%-19s '%('family SE'),*['%9.3f'%(st.stdev(avg[name])/sqrt(len(groups)))for name in names])
   print('%-19s '%('families positive'),*['%9d'%sum(x>1e-6 for x in avg[name])for name in names])
   print('%-19s '%('families negative'),*['%9d'%sum(x< -1e-6 for x in avg[name])for name in names])
   print('%-19s '%('median family'),*['%+9.3f'%st.median(avg[name])for name in names])
   trim=len(groups)//10
   if trim:print('%-19s '%('trim 10% each end'),*['%+9.3f'%st.mean(sorted(avg[name])[trim:-trim])for name in names])
if __name__=='__main__':
 tags=sys.argv[1].split(',')
 names=sys.argv[2:]or 'osprey_min kestrel_min hawk_min shrike_min goshawk_min peregrine_min'.split()
 table(tags,names,os.getenv('BASE','spinnaker'))

"""Common-panel evaluation with one observation per independently generated family."""
from common import *
from collections import defaultdict
def compare(arms,tags,permit_missing=False):
 d=read(tags)
 samples=defaultdict(lambda:defaultdict(list))
 for (tag,c),r in d.items():
  def score(n):return float(r[n]['points'])
  group=r['dunlin']['family']
  q=score('dunlin');u=score('dunlin~');v=score('spoonbill')
  ext=score('judge403035776')if 'judge403035776'in r else v
  for arm in arms:
   if permit_missing and arm not in r:continue
   a=score(arm)
   samples[arm][group].append([25*(a-k)for k in ((q+u)*.5,v,ext,q,u,.25*(q+u+v+ext))])
 def present(A):
  return f'{st.mean(A):+.3f}({st.stdev(A)/math.sqrt(len(A)):.3f})'
 print('solver   groups dunlin(SE) spoonbill(SE) 914.008(SE)  combined(SE)  w/l w/l  loss without top 2%  90% CI for paired gain vs combined control')
 for arm in arms:
  grouped=[tuple(map(st.mean,zip(*r)))for r in samples[arm].values()]
  if len(grouped)<3:continue
  md,sp,ext,x,y,allref=map(list,zip(*grouped))
  win=lambda z:str(sum(a>1e-6 for a in z))+'/'+str(sum(a< -1e-6 for a in z))
  cut=max(1,len(grouped)//50)
  rng=random.Random(1247181)
  b=sorted(sum(rng.choices(allref,k=len(allref)))/len(allref)for i in range(4000))
  print('%12s %3d'%(arm,len(grouped)),*[present(s)for s in [md,sp,ext,allref]],win(x),win(y),'%+.3f [%+.3f,%+.3f]'%(st.mean(sorted(allref)[:-cut]),b[199],b[3799]))
if __name__=='__main__':compare(sys.argv[1].split(','),sys.argv[2:])

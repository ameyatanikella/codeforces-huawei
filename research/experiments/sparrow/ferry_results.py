from pathlib import Path
from collections import defaultdict
from paired import stack
import statistics as st,sys
b=Path('bin/sparrow')
def summary(tags):
 obj=stack(tags,'skua_min')
 modes=defaultdict(list)
 for (tag,c),r in obj.items():
  for a in r:
   if not a.startswith('ferry:'):continue
   k=int(a.split(':')[1]);f=b/tag/(c+'_'+a+'.log')
   q=next(s for s in f.read_text().splitlines() if s.startswith('ferry '))
   it,ok,asked,swaps,agree,eligible,unique,away,toward,ac,other=map(int,q.split()[1:])
   assert ac<=toward and other<=away and away+toward==asked and ac+other<=ok
   modes[k].append((it,ok,asked,swaps,agree,eligible,unique,away,toward,ac,other))
 print('mode cases trials(M) eligible% swapped% requestedK following% ac-follow% ac-against%')
 for k in sorted(modes):
  q=modes[k];it,ok,asked,swaps,agree,eligible,unique,away,toward,ac,other=map(sum,zip(*q))
  print('%8d %3d %.2f %5.2f %5.2f %.2f %5.2f %5.2f %5.2f'%(k,len(q),it/1e6/len(q),100*eligible/max(1,asked),100*swaps/max(1,asked),asked/1000/len(q),100*toward/max(1,asked),100*ac/max(1,toward),100*other/max(1,away)))
 def comp(h,l):
  arr=[25*(r['ferry:'+str(h)]-r['ferry:'+str(l)]) for r in obj.values()if all('ferry:'+str(j)in r for j in [h,l])]
  if len(arr)>1:print(h,'vs',l,'%.3f (%.3f)'%(st.mean(arr),st.stdev(arr)/len(arr)**.5),sum(a>1.e-7 for a in arr),len(arr))
 for r in [0,131072,262144,524288,1048576,2097152]:
  comp(r,r+4);comp(r,r+2048)
if __name__=='__main__':summary(sys.argv[1:])

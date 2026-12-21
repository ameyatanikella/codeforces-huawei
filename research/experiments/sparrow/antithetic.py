"""Contrast paired positive and negative interventions. Cluster together
effects from several settings on the same inputs before computing error.
The neutral control includes the measurement code in the binary.
"""
from paired import *
def analyze(prefix,tags):
 d=stack(tags,prefix+':15')
 if not d:raise ValueError('No neutral control')
 def arms(row):return {int(k.split(':')[1])for k in row if k.startswith(prefix+':')}
 common=set.intersection(*(arms(v)for v in d.values()))
 pairs=[i for i in common if not i&16 and i+16 in common]
 names=sorted({(k&15)for k in pairs})
 print(prefix,len(pairs),'complete pairs on',len(d),'cases')
 def f(sel,name):
  by=defaultdict(list);positive=negative=0
  for (t,g),obs in d.items():
   def y(k):return 25*obs[prefix+':'+str(k)]
   x=y(15)
   for k in sel:
    l=y(k)-x;r=y(k+16)-x
    positive+=l>1.e-7;negative+=r>1.e-7
    by[t,g[:3]].append((l,r,(l-r)*.5,(l+r)*.5))
  if len(by)<4:return
  row=[list(map(st.mean,zip(*q)))for q in by.values()]
  avg=list(map(st.mean,zip(*row)))
  se=[st.stdev(y)/len(row)**.5 for y in zip(*row)]
  print('%-10s %5d  %+6.3f %+6.3f    %+6.3f %.3f   %+6.3f %.3f'%(name,len(sel),*avg[:2],avg[2],se[2],avg[3],se[3]))
 print('family     pairs  positive negative  gradient SE   midpoint SE')
 f(pairs,'all')
 for k in names:f([i for i in pairs if i&15==k],'method'+str(k))
 for k in sorted(set(i&~31 for i in pairs)):
  test=[i for i in pairs if i&~31==k]
  if len(test)>=2:f(test,'option'+str(k))
if __name__=='__main__':analyze(sys.argv[1],sys.argv[2:])

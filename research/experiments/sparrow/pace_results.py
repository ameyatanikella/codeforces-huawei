"""How much is real search speed worth? Matched, factor-four budgets
at a common solver seed within each case. Group reports are descriptive."""
from release_pairs import compare_pair
from pathlib import Path
from collections import defaultdict
import statistics as st, math,csv,sys
d=Path(__file__).parent
def process(series):
 data=defaultdict(lambda:defaultdict(list))
 for i in series:
  for r in csv.DictReader((d/('pace'+str(i)+'.csv')).open()):
   label,_,t=r['name'].partition('@')
   k=label.removesuffix(':r').removesuffix('_min')
   stage={'0.47':0,'':1,'7.52':2}[t]
   p=float(r['points']);assert p>0
   c=-float(r['cost'])/float(r['budget']);v=-float(r['risk'])*.002
   data[i,r['case']][k,stage].append((p,c,v,math.log(p)-c-v))
 return data
def explore(data):
 cases=list(data.values())
 alln=sorted(set(k for v in cases for k,j in v))
 def compare(x,y,cases):
  ds=[compare_pair(v[x],v[y])for v in cases if x in v and y in v]
  if len(ds)<3:return
  a=[w[0]for w in ds];d,c,r,g=map(st.mean,zip(*ds))
  print('%-17s  %3d %+.3f (%.3f)  %+.3f %+.3f %+.3f %d+'%((x[0]+' '+str(x[1])+'-'+str(y[1])if x[0]==y[0]else x[0]+' v D '+str(x[1])),len(a),d,st.stdev(a)/len(a)**.5,c,r,g,sum(q>1e-7 for q in a)))
 print('stage 0 .47s, 1 1.88s, 2 7.52s. Means and SE per 25. D Dunlin')
 print('program gain by time    N  total  SE     bill   risk  quality')
 for k in alln:
  for x,y in [(1,0),(2,1)]:compare((k,x),(k,y),cases)
 print('same time vs Dunlin')
 for k in alln:
  if k=='dunlin':continue
  for j in range(3):compare((k,j),('dunlin',j),cases)
 for i in sorted({t for t,c in data}):
  print('set',i,end=' ')
  compare(('dunlin',2),('dunlin',1),[v for (j,c),v in data.items()if j==i])
if __name__=='__main__':explore(process(list(map(int,sys.argv[1:]))or range(8)))

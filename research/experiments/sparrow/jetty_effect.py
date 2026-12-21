"""Compare paired variants changing only the share of direct draws,
5/16 vs 10/16. Summarize sampling and direct application separately."""
from paired import *
from pathlib import Path
b=Path("bin/sparrow")
def effect(tags):
 obj=stack(tags,'ruff_min')
 arms={int(a.split(':')[1])for a in next(iter(obj.values()))if a.startswith('jetty:')}
 base=sorted(j for j in arms if j&7==0 and (j|2)in arms)
 print('rate contrasts',len(base))
 v=defaultdict(list);cnt=defaultdict(list)
 for (p,k),r in obj.items():
  def agg(arms):return st.mean(r['jetty:'+str(j)]for j in arms)
  a,c=agg(base),agg([j|2 for j in base])
  for name,x,y in [('all+rate',c,a),('all vs Ruff',a,r['ruff_min']),('all vs Falcon',a,r['falcon_min']),('all vs Vireo',a,r['vireo_min']),('null',r['jetty:6'],r['jetty:2']),('both',r['jetty:100663296'],r['jetty:0'])]:
   v[name].append(25*(x-y))
  for j in [1,0,2,4,131072,262144]:
   lines=(b/p/(k+'_jetty:'+str(j)+'.log')).read_text().splitlines()
   z=next((s for s in lines if s.startswith('jetty ')),None)
   if not z:continue
   it,ac,e,q,f,s,h,d=map(float,z.split()[1:])
   cnt[j].append([it/1e6,ac/1e3,e,d*1e3,(q+f)*100/max(1,it),h*100/max(q+f,1),h*100/max(1,ac)])
 for n,arr in v.items():
  print('%-15s %+.3f (%.3f) %d/%d'%(n,st.mean(arr),st.stdev(arr)/math.sqrt(len(arr)),sum(x>0 for x in arr),len(arr)))
 print('mode cases stepsM acceptedK updates costMs sampled% seize% share%')
 for j,x in cnt.items():print(j,len(x),*[round(st.mean(z),2)for z in zip(*x)])
if __name__=='__main__':effect(sys.argv[1:])

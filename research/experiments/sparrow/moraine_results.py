from pathlib import Path
import csv,sys,statistics as st
from collections import defaultdict
b=Path('bin/sparrow');d=Path(__file__).parent
def report(tags,select=None):
 q=defaultdict(list);checks=0;count=0;empty=0
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   a,c=r['name'],r['case']
   if not a.startswith('moraine:'):continue
   j=int(a.split(':')[1]);count+=1
   assert float(r['points'])>0
   rec=[s.split()for s in (b/tag/(c+'_'+a+'.log')).read_text().splitlines()if s.startswith(('moraine ','band'))]
   head=rec[0]
   assert head[0]=='moraine' and int(head[1])==j
   checks+=int(head[-1]);empty+=int(head[-2])==0
   for z in rec[1:]:
    u=list(map(float,z[1:]))
    q[j,int(z[0][4:])].append([u[0],100*u[1],u[2],u[3],u[4],u[5],u[6],float(u[7]>0),u[8]])
 print(count,'runs,',checks,'independent slot checks,',empty,'without windows')
 print('mode part n legal% depth multiplier cost/T mean peak feasible-runs')
 for (j,k),v in sorted(q.items()):
  if select is None:
   if k not in [0,7]:continue
  elif j not in select:continue
  w=list(map(st.mean,zip(*v)))
  print('%8d %d %3d %6.2f %6.2f %6.3f %6.2f %6.1f %3d'%(j,k,len(v),w[1],w[2],w[3],w[4],w[6],round(w[7]*len(v))))
if __name__=='__main__':
 tags=[q for q in sys.argv[1:]if not q.isnumeric()]
 pick=[int(q)for q in sys.argv[1:]if q.isnumeric()]
 report(tags,pick or None)

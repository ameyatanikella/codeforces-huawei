from pathlib import Path
import csv,statistics as st,sys
from collections import defaultdict
b=Path('bin/sparrow');d=Path(__file__).parent
def report(tags):
 data=defaultdict(list)
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   a,c=r['name'],r['case']
   if not a.startswith('canopy:'):continue
   mode=int(a.split(':')[1])
   assert float(r['points'])>0
   line=next(l for l in (b/tag/(c+'_'+a+'.log')).read_text().splitlines()if l.startswith('canopy '))
   it,ac,n,kept,skip,total,coverage,age,share,fresh,delta=map(float,line.split()[1:])
   assert n==kept+skip and 0<=share<=1 and 0<=fresh<=1
   if mode&134217728:assert total==17*n
   if n:data[mode].append([n,total,coverage,age,share*100,fresh*100,skip*100/n,delta])
 print('checked',int(sum(q[1]for rows in data.values()for q in rows)))
 print('mode  cases updates   checks coverage age agreement new% decline% delta')
 for mode,rows in sorted(data.items()):
  print('%9d %3d'%(mode,len(rows)),*['%.2f'%st.mean(q)for q in zip(*rows)])
if __name__=='__main__':report(sys.argv[1:])

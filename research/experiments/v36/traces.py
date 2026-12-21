import os,csv,sys,subprocess,concurrent.futures as cf
from pathlib import Path
from collections import Counter
root=Path(os.environ['D']);base=root/'traces';base.mkdir(exist_ok=True)
def one(s):
 group,i=s
 p,order=i
 fn=base/(p.stem+'_'+group+'.log')
 with p.open('rb')as f,fn.open('w')as g:
  r=subprocess.run([root/'collectbeam',order],stdin=f,stdout=subprocess.PIPE,stderr=g,env=dict(os.environ,WIDTH='800',TOLL='.12',DEG='14',JITTER='.038',ROUTE_TL='1.1',DUMP='1',SAVE=str(fn.with_suffix('.out'))),check=True,text=True)
 t=subprocess.check_output([root/'score',p,fn.with_suffix('.out')],text=True)
 a=r.stdout.split();assert abs(float(a[-2])-float(t.split()[-1]))<1.e-7
 return [group,p.stem,a[0],a[4],a[-3],a[-2]]
alljobs=[]
for g in ['tiny','short','seeds','snapshots']:
 for x in csv.DictReader(open(g+'.csv')):
  k=x['file']
  if x['arm']!='v27b' or int(k.split('_N')[1])<180:continue
  if g=='snapshots' and not k.startswith('study2'):continue
  p=root/k.split('_')[0]/(k+'.in');q=root/g/(k+'_v27b.out')
  alljobs.append((g,(p,q)))
with cf.ThreadPoolExecutor(7)as w,open('traces.csv','w')as f:
 out=csv.writer(f);v=Counter()
 for a in w.map(one,alljobs):out.writerow(a);f.flush();v[a[0]]+=int(a[3])
print(v)

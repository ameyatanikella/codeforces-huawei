"""Rank endpoint transfers without using the target route as a feature.
One effort per solver run, paired tests clustered by family, including
alternatives outside the shared candidate set as misses for all methods.
"""
from collections import defaultdict
import subprocess as sp,csv,statistics as st,sys,os,concurrent.futures,random,math
from pathlib import Path
b=Path('bin/sparrow')
d=Path(__file__).parent
panels=dict(studyAlpine='alpine',studyIndigo='indigo')
methods=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536,33024,1280,8448,257,258]
path=d/'basinPrediction.csv'
refs=[('spinnaker','falcon_min'),('eagle_min','falcon_min:r')]
def collect():
 jobs=[]
 for tag,folder in panels.items():
  cases=sorted({r['case']for r in csv.DictReader((d/(tag+'.csv')).open())})
  for i,(source,target) in enumerate(refs):
   for c in cases:
    for arm in methods if i==0 else [0,4,256,4096,32768]:
     jobs.append((tag,c,source,target,arm))
 random.Random(5855861).shuffle(jobs)
 def run(job):
  tag,c,src,dst,arm=job
  env=dict(os.environ,START=str(b/tag/(c+'_'+src+'.out')),TARGET=str(b/tag/(c+'_'+dst+'.out')),MODE=str(arm))
  with open(b/panels[tag]/(c+'.in'))as f:
   p=sp.run([b/'basinProbe'],env=env,stdin=f,stdout=sp.DEVNULL,stderr=sp.PIPE,timeout=10)
  v=[r.split()[1:]for r in p.stderr.decode().splitlines()if r.startswith('basinTest ')]
  if p.returncode or len(v)!=8:raise ValueError((job,p.returncode,p.stderr[:200]))
  return [(tag,c,src,dst,*r)for r in v]
 with path.open('x')as f,concurrent.futures.ThreadPoolExecutor(7)as pool:
  w=csv.writer(f);w.writerow('panel case src dst mode method n found first top3 top6 top12 rank rr mass flow seconds'.split())
  for i,rows in enumerate(pool.map(run,jobs)):
   w.writerows(rows)
   if i%200==0:f.flush()
def stats(tag='',src='spinnaker',fit=0):
 records=defaultdict(dict)
 for row in csv.DictReader(path.open()):
  if (tag and row['panel']!=tag)or row['src']!=src:continue
  key=(row['panel'],row['case'])
  records[key][int(row['mode']),int(row['method'])]={k:float(row[k])for k in 'n found first top3 top6 top12 rank rr mass flow seconds'.split()}
 ready=[k for k in records if (0,0) in records[k]]
 if not ready:return
 cols='n found first top3 top6 top12 rank rr mass flow seconds'.split()
 print(tag,src,len(ready),'mode model   n hit@1    3    6   12 covered  MRR delta(SE)*100  mass   flow  ms')
 def measure(a):
  matched=[k for k in ready if a in records[k]]
  if not matched:return None
  A={t:sum(records[k][a][t]for k in matched)for t in cols}
  n=A['n']
  if not n:return None
  by=defaultdict(list)
  for k in matched:
   x,y=records[k][a],records[k][0,0]
   if x['n']>0:by[k[0],k[1][:3]].append(100*(x['rr']-y['rr'])/x['n'])
  v=[st.mean(y) for y in by.values()]
  return st.mean(v), st.stdev(v)/max(1,len(v))**.5 if len(v)>=2 else 999, A, len(matched)
 def report(a):
  r=measure(a)
  if not r:return
  d,se,m,z=r;n=m['n']
  print('%5d %4d %6d'%(*a,int(n)),*['%4.1f'%(100*m[k]/n)for k in ('first','top3','top6','top12','found','rr')],'%+.2f(%.2f)'%(d,se),'%.4f %.4f %.1f'%(m['mass']/z,m['flow']/z,1000*m['seconds']/z))
 if not fit:
  for j in range(8):report((0,j))
  if src=='spinnaker':
   for j in (4,256,4096,32768):report((j,3))
  return
 # Use held-out controls for comparisons; rank on the development panel only.
 if tag=='studyAlpine':
  ok=[]
  for a in [(m,j)for m in methods for j in (1,2,3,4,5,7)]:
   r=measure(a)
   if r and r[-1]==len(ready):ok.append((r[0]-.5*r[1],a))
  return [a for z,a in sorted(ok,reverse=True)[:6]]
 for a in fit:report(a)
if __name__=='__main__':
 if 'collect'in sys.argv:collect()
 for tag in panels:stats(tag)
 stats(src='eagle_min')
 best=stats('studyAlpine',fit=1)
 if best:stats('studyIndigo',fit=best)

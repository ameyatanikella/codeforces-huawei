"""Matched randomized component screen, with balance within every input.
No proposed combination is eligible for release on this data."""
import bench as b
from bench import *
from elements import factor_names
def experiment(tag,spec,limit,trials,rate):
 b.tag=tag;b.limit=limit;b.folder=B/tag;b.folder.mkdir(exist_ok=True)
 dest=D/(tag+'.csv')
 work=[]
 rng=random.Random(555908)
 items=list(suite(spec))
 rng.shuffle(items)
 for k,p in items:
  while True:
   masks=[0]*trials
   for j in range(len(factor_names)):
    for h in rng.sample(range(trials),rate):masks[h]|=1<<j
   if len(set(masks))==trials and min(masks)>0:break
  arms=['elements:'+str(v)for v in masks]+['elements:0','kagu','dunlin','surge']
  rng.shuffle(arms)
  work+= [(k,p,a)for a in arms]
 old=set()
 if dest.exists():old.update((r['case'],r['arm'])for r in csv.DictReader(dest.open()))
 work=[j for j in work if (j[0],j[2])not in old]
 print(tag,len(work),'jobs',flush=True)
 start=time.monotonic()
 with ThreadPoolExecutor(7)as pool,dest.open('a')as f:
  w=csv.writer(f)
  if not old:w.writerow('case arm score sec cost budget gain risk status'.split())
  for i,r in enumerate(as_completed([pool.submit(b.run,j)for j in work]),1):
   q=r.result()
   if q is not None:w.writerow(q);f.flush()
   if not i%200:print(i,'jobs',round(time.monotonic()-start,1),'s',flush=True)
 print('Complete',round(time.monotonic()-start,1),'s',flush=True)
if __name__=='__main__':experiment(*sys.argv[1:4],int(sys.argv[4]),int(sys.argv[5]))

from build import *
from panel import read
from overlap import route
import hashlib,random
def prog():
 z=kagu()
 z=z[:z.index(' vector<pair<string,vector<int>>>seeds;')]+(D/'linkcollect.inc').read_text()
 z=replace(z,'int main(){',(D/'linkmap.inc').read_text()+'\nint main(){')
 return z
def groups():
 seen=set()
 # Reserve complete generated families for validation. The training
 # binary sees only an input and orders, never the family name or id.
 held={'dag2573','traits36411','mix72913','thin37282','open4972'}
 for tag in 'time2ok sprout1ok front16 arctic1 pulse1 vac1 price1 north1 crossing1 pilot17'.split():
  for c,row in sorted(read(tag).items()):
   fam,name=c.split('/')
   if c in seen:continue
   seen.add(c)
   file=B/(c+'.in')
   if not file.is_file():continue
   candidates=[k for k in row if 'v38' not in k and k!='v36d' and float(row[k]['tl'])>=1.8]
   if len(candidates)<4:continue
   ordered=sorted(candidates,key=lambda k:-float(row[k]['points']))
   seed=int(hashlib.sha256(c.encode()).hexdigest()[:8],16)
   parent=['v38_original','kagu','v38_original:r','kagu:r','v36d'][seed%5]
   peers=[k for k in ordered if k!=parent][:max(2,min(5,len(ordered)//4))]
   used='sprout1okrest' if tag=='sprout1ok' and (B/'sprout1okrest'/(c.replace('/','_')+'_kagu.out')).exists() else tag
   paths=[route(used,c,k)for k in [parent]+peers]
   assert all(sorted(x)==list(range(len(x)))for x in paths),c
   labels=str(len(peers))+'\n'+'\n'.join(' '.join(str(t+1)for t in q)for q in paths)+'\n'
   yield int(fam in held),file,labels
def run():
 jobs=list(groups());print('tasks',len(jobs),flush=True)
 def task(job):
  held,path,extra=job
  p=sp.run([B/'linkcollect'],input=path.read_bytes()+b'\n'+extra.encode(),capture_output=True)
  assert p.returncode==0,(p.returncode,path,p.stderr[:200])
  return held,p.stdout,list(map(int,p.stderr.split()))
 with (B/'link_train.bin').open('wb')as a,(B/'link_hold.bin').open('wb')as b,concurrent.futures.ThreadPoolExecutor(4) as pool:
  seen=[0,0];kept=[0,0];instances=[0,0]
  for held,raw,(x,y) in pool.map(task,jobs):
   (b if held else a).write(raw)
   seen[held]+=x;kept[held]+=y;instances[held]+=1
  print('families',instances,'eligible',seen,'covered',kept,'bytes',a.tell(),b.tell())
if __name__=='__main__':
 if 'build' in sys.argv:compile_one('linkcollect',prog())
 if 'run' in sys.argv:run()
 if 'count' in sys.argv:print(sum(1 for t in groups()))

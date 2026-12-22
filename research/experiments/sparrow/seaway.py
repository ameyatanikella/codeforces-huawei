"""New stress tests. Select generators using repeatability only, with no
per-test targets. Estimate variability again on fresh generator seeds."""
from seasource import *
import random,sys
from coast import generate
def candidates():
 C,V=source()
 pool=[]
 for k,v in V.items():
  m=[];s=[]
  for z in v.values():
   q=[x for x in z if x[1]>=1.63 and x[1]<=5.3]
   if not q:continue
   m.append(st.median(x[2]for x in q))
   s.append(st.median(x[3]*(x[1]/3.39)**.38 for x in q))
  if len(m)<2 or not 23<=st.mean(m)<=53:continue
  # Prefer effects surviving a second independent seed, limiting
  # the contribution of the largest observed spread.
  est=.65*st.mean(s)+.35*min(s)
  cfg=C[k]
  if cfg['n']<120 or json.load(open(d/(k[0]+'.json')))['engine']!='physical':continue
  pool.append(dict(source=k,est=est,level=st.mean(m),sd=s,cfg=cfg))
 assert len(pool)>190
 return pool
seeds={'seaway':98263885,'swell':99067042}
def choose():
 rng=random.Random(820675);pool=candidates()
 # Strata for score and SD in a 25-case total. Rows are broad scores,
 # columns in increasing SD. No matching to individual hidden tests.
 target=[[2,1,2,1,0,0],[1,1,1,1,1,0],[0,1,2,1,1,1],[1,0,1,1,1,0],[0,1,1,1,0,1]]
 assert list(map(sum,target))==[6,5,6,4,4]
 selected=[];counts=Counter()
 levels=[27.5,32.5,37.5,42.5,47.5]
 sd=[.003,.012,.020,.030,.043,.077]
 def take(rank):
  x=min((u for u in pool if counts[u['source'][0]]<4),key=rank)
  counts[x['source'][0]]+=1;pool.remove(x)
  return x
 for j in reversed(range(6)):
  for k in range(5):
   for r in range(target[k][j]):
    def loss(x):
     l=(x['level']-levels[k])/(6 if j==5 else 2.7)
     h=(x['est']-sd[j])/(.008 if j==5 else .005)
     return l*l+h*h+rng.random()*.56
    selected.append(take(loss))
 counts.clear()
 high=[take(lambda u:-u['est']+rng.random()*.002)for _ in range(25)]
 for name,items in [('seaway',selected),('swell',high)]:
  rng.shuffle(items)
  cfg=dict(format=1,engine='physical',profiles=[dict(item['cfg'],profile=k+1,family=item['source'][0]+'_'+str(item['source'][1]))for k,item in enumerate(items)])
  assert len(set(x['family']for x in cfg['profiles']))==25
  est=[t['est']for t in items]
  w=sum(x*x for x in est)
  print(name,len(items),'pilot score %.2f, independent SD %.3f, top two %.3f, med %.4f'%(sum(t['level']for t in items),w**.5,sum(x*x for x in sorted(est)[-2:])/w,st.median(est)))
  for filename,data in [(name+'.json',cfg),(name+'_drawing.json',items)]:
   dst=d/filename
   if dst.exists():assert json.load(open(dst))==data
   else:
    with dst.open('x')as out:json.dump(data,out,indent=2)
def build():
 allcases=set()
 for name,h in seeds.items():
  cfg=json.load(open(d/(name+'.json')))
  if not (b/name/'manifest.json').exists():generate(cfg,h,4,str(b/name),6)
  rows=json.load(open(b/name/'manifest.json'))['cases']
  assert len(rows)==100
  for x in rows:
   assert hashlib.sha256((b/name/(x['id']+'.in')).read_bytes()).hexdigest()==x['sha'] and x['sha']not in allcases
   allcases.add(x['sha'])
 print(len(allcases),'distinct new cases')
if __name__=='__main__':
 if 'select'in sys.argv:choose()
 if 'build'in sys.argv:build()

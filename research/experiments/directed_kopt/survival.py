from matched import compare as paired_run
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
import forkwalk
n='lksurvival'
def build(mode=None,parent=None):
 z=forkwalk.build(1,parent or deepMove(32))
 v=source('survival')
 if mode is not None:
  v=v.replace(' int mode=0,slot=',f' static constexpr int mode={mode};int slot=')
  v=cut(v,' void verify(const State&',' double walk(')
  v=cut(v,' long trials=0,',' int width(')
  for a in ['if(mode&65536)verify(s,w);','++trials;','++replaced;']:
   assert a in v
   v=v.replace(a,'')
 z=cut(z,'// Use one common prefix','static void anneal(State&s',v)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('forks.schedule(wall,s,win,adj,control,ema,pressure,jump)','population.walk(wall,s,win,adj,control,ema,price,pressure,invT,jump)')
 sub('    refreshValues(s);refreshBad(s);\n    tide.record(s);','''    drift.at=0;
    for(int i=0;i<N;i++){
     int u=s.p[i];flow.prev[u]=i+1==N?N:s.p[i+1];flow.place[u]=i;
    }
    refreshValues(s);refreshBad(s);
    tide.record(s);''')
 if mode is None:
  sub(' static Pivot dual;RNG pivotRng',' population.mode=atoi(envs("STUDY","0"));\n static Pivot dual;RNG pivotRng')
  sub('purse.reset();closeWindows();',r'''auto& sel=population;
 if(sel.mode&65536)sel.verify(s,win);
 fprintf(stderr,"population %ld %ld %d %ld %ld %ld\n",iters,accepted,sel.row,sel.trials,sel.replaced,sel.verified);
 purse.reset();closeWindows();''')
 else:assert all(q not in z for q in ['abort();','STUDY','fprintf(stderr'])
 return z
def stats(tag):
 count=0
 for a in sorted(next(iter(read([tag]).values()))):
  if not a.startswith(n+':'):continue
  obs=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+a+'.log')]
  v=list(map(st.mean,zip(*obs)));count+=sum(t[-1]for t in obs)
  print(a,'steps %.2fM rounds %.1f staged %.1f replaced %.2f'%(v[0]/1.e6,v[2],v[3],v[4]))
 print('verified',int(count))
def proof():
 tag='lksurvivalproof';write(n,build());cc(n)
 trial(tag,'balance56',1,[n+':'+str(65536+q)for q in [1,2,4,8,16,64,128,256,1024,2048,4096,16384,32768,1048576]],.82,316576,include={1,3,4,5,6,7,8,10,11,12,13,15,16,17,18,20,21,23,24})
 stats(tag)
def pilot():
 assert len(read(['lksurvivalproof']))==19
 tag='lksurvival_a'
 from sixpace import use_recent
 use_recent()
 arms=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,131072,262144,524288,1048576,33,257,515,4098]
 test(tag,'balance56',0,[n+':'+str(t) for t in arms]+['judge403035776']+['pathlk'+str(v)for v in [36,47,55,61,65,68,70,72,73,74,75,76,77,78]if(g/('pathlk'+str(v))).exists()],3.6,449831)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 proof();pilot();run('afterpop')

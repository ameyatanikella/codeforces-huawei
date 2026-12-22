from matched import compare as paired_run
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkprefixpair'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 v=source('prefixpair')
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 if mode is not None:
  v=v.replace(' int plan=0;',f' static constexpr int plan={mode};')
  v=cut(v,' long calls=0,',' bool fuse(')
  v=cut(v,'  if(plan&65536){','  if(!different)return false;')
  v=cut(v,'  double prior=BEST_F;', '  if(q.F()-s.F()', '  if(!pay)offerBest(q);\n')
  for a in ['++calls;','nodes+=count;', 'double delta=0;', 'delta+=link(tail,v)-link(i?s.p[i-1]:N,u);','++won;changed+=different;', 'double start=elapsed();', 'duration+=elapsed()-start;']:
   assert a in v,a
   v=v.replace(a,'')
 sub('static void anneal(State&s',v+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',' RNG pairRand(rng.s^0xcef8da413ULL);\n static Pivot dual;RNG pivotRng')
 sub('   if(soft&&frac>=archStart','''   if(soft&&pairPrefix.plan&&frac>(pairPrefix.plan&64?.18:pairPrefix.plan&128?.68:.38)&&frac<.969&&!(iters&(pairPrefix.plan&16?8191:pairPrefix.plan&256?131071:32767))){
    accepted+=pairPrefix.draw(s,win,pairRand,price,pressure);
   }
   if(soft&&frac>=archStart''')
 if mode is None:
  sub(' RNG pairRand(rng.s',' pairPrefix.plan=atoi(envs("STUDY","0"));RNG pairRand(rng.s')
  sub('purse.reset();closeWindows();',r'''auto& ff=pairPrefix;
 fprintf(stderr,"ppx %ld %ld %ld %ld %ld %ld %ld %ld %ld %.8f\n",iters,accepted,ff.calls,ff.nodes,ff.won,ff.records,ff.audit,ff.novel,ff.changed,ff.duration);
 purse.reset();closeWindows();''')
 else:assert all(q not in z for q in ['abort();','STUDY','fprintf(stderr'])
 return z
def stats(tag):
 checks=0
 for arm in sorted(next(iter(read([tag]).values()))):
  if not arm.startswith(n+':'):continue
  obs=[list(map(float,path.read_text().split()[1:])) for path in (g/tag).glob('*_'+arm+'.log')]
  x=list(map(st.mean,zip(*obs)));checks+=sum(y[6]for y in obs)
  print(arm,'steps %.2fM calls %.1f wins %.2f new %.2f better %.2f shifts %.1f time %.2fms'%(x[0]/1e6,x[2],x[4],x[7],x[5],x[8]/max(.1,x[4]),x[9]*1000))
 print('checked',int(checks))
def proof():
 tag='lkprefixproof';write(n,build());cc(n)
 trial(tag,'balance51',1,[n+':'+str(65536+t)for t in [1,2,4,8,16,32,64,128,260]],.831,584510,include={1,3,4,5,6,7,8,10,11,12,13,15,16,17,18,20,21,23,24})
 stats(tag)
def pilot():
 assert len(read(['lkprefixproof']))==19
 tag='lkprefixpair_a'
 from sixpace import use_recent
 use_recent()
 arms=[0,1,2,4,8,16,32,64,128,256,17,18,20,24,33,48,80,144,272]
 test(tag,'balance51',0,[n+':'+str(t) for t in arms]+['judge403035776']+['pathlk'+str(v)for v in [36,47,55,61,65,68,70,72,73,74]if(g/('pathlk'+str(v))).exists()],3.6,589379)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 if not (f/'lkprefixproof.csv').exists():proof()
 pilot();run('woven')

from matched import compare as show_paired
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkcircuit'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 block=source('circuit')
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 if mode is not None:
  block=block.replace(' int plan=0,at[505]',f' static constexpr int plan={mode};int at[505]')
  block=cut(block,' long calls=0,',' State keep;')
  block=cut(block,' void validate(const State&s',' int run(State&s')
  for a in ['  double start=elapsed(),best=BEST_F;++calls;', '++tried;', '++steps;','if((plan&65536)&&!(moved&15))validate(s,w);','++saved;','if(plan&65536)validate(s,w);','++taken;','records+=BEST_F>best+1.e-13;', 'spent+=elapsed()-start;']:
   assert a in block
   block=block.replace(a,'')
 sub('static void anneal(State&s',block+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',' RNG localChain(rng.s^0xd6b88aa9476ULL);\n static Pivot dual;RNG pivotRng')
 sub('   if(soft&&frac>=archStart','''   if(soft&&circuit.plan&&frac>(circuit.plan&4096?.58:.12)&&frac<.958&&!(iters&(circuit.plan&8192?4095:circuit.plan&16384?32767:16383))){
    accepted+=circuit.run(s,win,localChain,invT,price,pressure,deadline);
   }
   if(soft&&frac>=archStart''')
 if mode is None:
  sub(' RNG localChain(rng.s',' circuit.plan=atoi(envs("STUDY","0"));RNG localChain(rng.s')
  sub('purse.reset();closeWindows();',r'''auto& cc=circuit;
 fprintf(stderr,"circuit %ld %ld %ld %ld %ld %ld %ld %ld %ld %.7f\n",iters,accepted,cc.calls,cc.tried,cc.steps,cc.taken,cc.records,cc.saved,cc.checked,cc.spent);
 purse.reset();closeWindows();''')
 else:assert all(x not in z for x in ['STUDY','abort();','fprintf(stderr'])
 return z
def stats(tag):
 total=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  a=list(map(st.mean,zip(*rows)));total+=sum(v[-2]for v in rows)
  print(q,'steps %.2fM bursts %.1f moves %.0f taken %.1f records %.1f spent %.1fms'%(a[0]*1.e-6,a[2],a[4],a[5],a[6],1000*a[-1]))
 print('verified',int(total))
def proof():
 tag='lkcircuitproof';write(n,build());cc(n)
 trial(tag,'balance43',1,[n+':'+str(65536+i) for i in [1,2,4,8,16,32,64,128,256,512,1024,2048,8192]],.602,8198222,include={1,2,4,5,7,9,10,11,12,13,14,15,16,17,18,23,24,25})
 stats(tag)
def pilot():
 assert len(read(['lkcircuitproof']))==18
 tag='lkcircuit_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,33,546,8200,8708]
 from sixpace import use_recent
 use_recent()
 test(tag,'balance45',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [36,47,51,55,60,61,62,63,64,65]if(g/('pathlk'+str(v))).exists()],3.6,5678186)
 stats(tag);report([tag])
if __name__=='__main__':pilot()

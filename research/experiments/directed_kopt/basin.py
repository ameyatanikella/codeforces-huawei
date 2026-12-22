from matched import compare as show_paired
from extensions import *
from balanced_clock import test
def design(parent=None,mode=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('basin')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',''' RNG evaluate(rng.s^0x6246908bdULL);
 basin.plan=atoi(envs("STUDY","0"));
 static Pivot dual;RNG pivotRng''')
 sub('   double t=elapsed();\n   tick=1+timeoutR+', '''   if(basin.plan&&!(iters&(basin.span()-1)))basin.close(s,win,evaluate,accepted);
   double t=elapsed();
   tick=1+timeoutR+''')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&basin.plan){
    if(!(iters&(basin.span()-1)))basin.begin(s,win,accepted,frac,invT,price,pressure);
    if(basin.live)invT/=basin.factor();
   }''')
 sub('purse.reset();closeWindows();',r'''auto&z0=basin;
 fprintf(stderr,"basins %ld %ld %ld %ld %ld %ld %ld %ld\n",iters,z0.trials,z0.admitted,z0.profitable,z0.held,z0.accepted,z0.restored,z0.checked);
 purse.reset();closeWindows();''')
 if mode is not None:
  z=cut(z,'auto&z0=basin;', ' purse.reset();closeWindows();')
  z=cut(z,' long trials=0,admitted=', ' int span()const')
  z=cut(z,' void verify(const State&s,const WindowPenalty&w){', ' void begin(const State&s,const WindowPenalty&w')
  z=cut(z,'  if(plan&65536){\n   if(dir!=mirrored)', '  if(s.Gi==anchor.Gi')
  sub(' int plan=0;\n bool live=false,dir=false;',f' static constexpr int plan={mode};\n bool live=false;')
  for t in ['++trials;','held+=n;','++admitted;accepted+=n;profitable+=delta>=0;','++restored;','verify(s,w);','dir=mirrored;','basin.plan=atoi(envs("STUDY","0"));']:sub(t,'')
  assert not any(k in z for k in ('STUDY','abort();','fprintf(stderr'))
 return z
n='lkbasin'
def stats(tag):
 checked=0
 for key in sorted(next(iter(read([tag]).values()))):
  if not key.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+key+'.log')]
  checked+=sum(z[-1]for z in rows);v=list(map(st.mean,zip(*rows)))
  print(key,'M-steps %.2f attempts %.0f accepted %.2f profitable %.2f affected %.0f kept %.2f'%(v[0]/1.e6,v[1],v[2]/max(1,v[1]),v[3]/max(1,v[1]),v[4],v[5]/max(1,v[4])))
 print('recomputed',int(checked))
def proof():
 write(n,design());cc(n)
 tag='lkbasinproof'
 trial(tag,'balance28',1,[n+':'+str(65536+x)for x in [1,2,4,32,256,2178,4225,16385,32769]],.71,264731,include={1,2,3,5,7,8,10,11,12,13,15,17,20,21,23,25})
 stats(tag)
def panel():
 assert len(read(['lkbasinproof']))==16
 tag='lkbasin_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,131072,9,17,18,129,257,514,1025,2052,8209,32800]
 test(tag,'balance28',0,[n+':'+str(i) for i in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk37','pathlk40','pathlk41','pathlk44','pathlk45','pathlk46','pathlk47'],3.6,142477)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 run('validate_contract')
 panel()
 run('first_bundle calendardata')

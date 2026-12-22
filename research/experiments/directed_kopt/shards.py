from matched import compare as show_paired
from extensions import *
from balanced_clock import test
def design(parent=None,mode=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('shards')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',''' RNG sliceR(rng.s^0x1c78b9df21ULL);
 shards.plan=atoi(envs("STUDY","0"));
 static Pivot dual;RNG pivotRng''')
 sub('   if(soft&&frac>=archStart','''   if(soft&&shards.plan&&!(iters&(shards.plan&16384?8191:shards.plan&32768?131071:32767))){
    double tick0=elapsed();
    accepted+=shards.optimize(s,win,sliceR,invT,price,pressure,frac);
    shards.spent+=elapsed()-tick0;
   }
   if(soft&&frac>=archStart''')
 sub('purse.reset();closeWindows();',r'''auto&sh=shards;
 fprintf(stderr,"shards %ld %.7f %lld %lld %lld %lld %lld %lld %lld %d %lld\n",iters,sh.spent,sh.calls,sh.visits,sh.allowed,sh.offered,sh.accepted,sh.kept,sh.changed,sh.deepest,sh.checked);
 purse.reset();closeWindows();''')
 if mode is not None:
  sub(' int plan=0,cut[R+1]',f' static constexpr int plan={mode};int cut[R+1]')
  z=cut(z,' double spent=0;\n long long calls=', ' int size[Z];')
  z=cut(z,'  if(plan&65536){\n   ++checked;', '  double gain=deltaF(s,m,1,price)+bonus')
  z=cut(z,'auto&sh=shards;', ' purse.reset();closeWindows();')
  for t in ['++calls;','++visits;','++allowed;','++offered;','++accepted;changed+=diff;deepest=max(deepest,diff);','double old=BEST_F;','if(BEST_F>old+1.e-12)++kept;','double tick0=elapsed();','shards.spent+=elapsed()-tick0;','shards.plan=atoi(envs("STUDY","0"));']:sub(t,'')
  assert not any(h in z for h in ('STUDY','abort()','fprintf(stderr'))
 return z
n='lkshards'
def stats(tag):
 checked=0
 for key in sorted(next(iter(read([tag]).values()))):
  if not key.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+key+'.log')]
  checked+=sum(z[-1]for z in rows)
  v=list(map(st.mean,zip(*rows)))
  print(key,'M-steps %.2f time %.1f ms calls %.0f reachable %.0f proposed %.1f accepted %.1f kept %.2f size %.2f deep %d'%(v[0]/1.e6,v[1]*1.e3,v[2],v[3]/max(1,v[2]),*v[5:8],v[8]/max(1,v[6]),max(p[9]for p in rows)))
 print('recomputed',int(checked))
def proof():
 write(n,design());cc(n);tag='lkshardsproof'
 trial(tag,'balance27',1,[n+':'+str(65536+x)for x in [1,2,12,16,64,128,2050,16458]],.74,783569,include={1,2,3,6,7,8,9,11,12,13,15,16,18,20,22,23,25})
 stats(tag)
def panel():
 assert len(read(['lkshardsproof']))==17
 tag='lkshards_a'
 modes=[0,1,2,4,8,10,16,32,64,128,256,512,1024,2048,4096,8192,16385,16394,32772]
 test(tag,'balance27',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk37','pathlk40','pathlk41','pathlk44','pathlk45','pathlk46','pathlk47']+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,912736)
 stats(tag);report([tag])
if __name__=='__main__':panel()

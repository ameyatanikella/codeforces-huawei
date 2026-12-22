from matched import compare as show_paired
import carrier as testing_carrier
from marchrelease import *
from balanced_clock import test
def fixedCarrier(every=512,bonus=0):
 z=testing_carrier.develop()
 z=cut(z,' int plan=0;\n long long roots=', ' int p[505],at[505]')
 z=cut(z,' void verify(const State&s){',' bool run(State&s,WindowPenalty')
 z=cut(z,'    ++accepted;network+=depth>0;', '    return true;\n   }\n   if(best<0)')
 z=cut(z,' auto&ex=shuttle;', ' purse.reset();closeWindows();')
 z=cut(z,' shuttle.plan=atoi',' for(;;iters++)')
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 z=z.replace('if(plan&65536)verify(s);','')
 for t in ['++roots;','++tested;','++expanded;','bool different=false;','different|=x.n!=out.n;','double startCall=elapsed();','shuttle.spent+=elapsed()-startCall;']:sub(t)
 sub('plan&2?6:plan&4?2:4','4')
 sub('((plan&8)?1:4)','4')
 sub('*(plan&16?.36:1.)')
 sub('(plan&32?16:8)','16')
 sub('plan&64?10:5','5')
 sub('(!depth&&!n&&(a==slot||(plan&128)))','(!depth&&!n)')
 sub('(plan&256?1.5:.54)','.54')
 sub('(plan&512?.8:.26)','.26')
 sub('if(!plan||frac<((plan&2048)?.43:.065)','if(frac<.065')
 z=cut(z,'  int v=0;\n  for(int i=0;i<((plan&1024)?6:1);i++)',' }\n} shuttle;', '  return run(s,w,r,invT,price,pressure);\n')
 sub('   if(soft&&!(iters&511)){','   if(soft&&!(iters&'+str(every-1)+')){')
 if bonus==1:z=extend(4,z)
 if bonus==2:z=deepMove(32,z)
 assert all(t not in z for t in ('abort();','STUDY','fprintf(stderr','plan&','shuttle.spent'))
 assert z.count('{')==z.count('}')
 return z
def codes():
 return {'pathlk39':fixedCarrier(),'pathlk40':fixedCarrier(2048,1),'pathlk41':fixedCarrier(1024,2)}
def issue():
 codeset=codes()
 if not all((g/q).exists()for q in codeset):publish(codeset,goal=66290)
 for name,code in codeset.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 return list(codeset)
def run():
 x=issue();tag='lkcarry_19'
 test(tag,'balance19',0,x+['judge403035776','pathlk15','pathlk26','pathlk34','pathlk36','pathlk37'],3.6,4183173)
 show_paired(x+['pathlk26','pathlk34','pathlk36'],[tag])
if __name__=='__main__':run()

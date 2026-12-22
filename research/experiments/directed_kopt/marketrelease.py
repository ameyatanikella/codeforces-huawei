"""A fixed large-neighborhood assignment pass embedded in the repair walk."""
from matched import compare as show_paired
import rematch
from marchrelease import deepMove
from splitfreeze import freeze
from extensions import *
from balanced_clock import test

def prepared(plan=1,parent=None):
 z=parent if parent is not None else extend(4)
 r=rematch.generate()
 a='// Solve a complete assignment'
 part=section(r,a,'static void anneal(State&s')
 part=cut(part,' int plan=0;', ' int place[505]',f' static constexpr int plan={plan};\n')
 part=cut(part,'  if(plan&65536){','  if(tide.at-tide.full')
 part=cut(part,'  success++;changed+=num;', '  return 1;\n }\n} market;')
 for token in ['++draws;','agents+=n;','if((plan&65536)&&wgt[i*n+i]<-1e10)abort();','partial++;','ll price2=0;','price2+=cost(a,b);','double old=BEST_F;']:
  assert part.count(token)==1,token
  part=part.replace(token,'')
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',part+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);RNG grow(rng.s^0xc0371793ULL);')
 trigger='   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))'
 period=32768 if plan&8192 else 131072
 sub(trigger,'   if(soft&&!(iters&'+str(period-1)+'))accepted+=market.run(s,win,grow,frac,invT,price,pressure);\n'+trigger)
 assert z.count('{')==z.count('}') and all(x not in z for x in ['abort();','fprintf(stderr','STUDY','market.spent'])
 return z

def commit(group):
 assert 'full checks 339' in (j/'preround.log').read_text()
 assert 0<len(group)<=3
 if not all((g/q).exists()for q in group):publish(group,goal=66290)
 for name,code in group.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 return list(group)
if __name__=='__main__':
 for n,z in [('measuremarket26',prepared(1)),('measuremarket34',prepared(8193,freeze(1040,extra=True)))]:
  print(len(z));checksize(n,z)

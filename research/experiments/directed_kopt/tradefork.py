from ninth_bundle import base65,forkwalk
from extensions import *
from balanced_clock import test
n='lktradefork'
def build(mode=None,parent=None):
 z=parent or base65()
 z=forkwalk.build(1024,z)
 block='''// Give each continuation a distinct risk price. Reduce the perturbation
// to zero before comparing the candidates on the actual objective.
struct Lanes{
 int plan=0;
 double amount=0;
 void prepare(const State&s,double f){
  amount=0;
  if(!plan||forks.lane<0||forks.lane>=forks.count())return;
  double ramp=clamp((forks.end()-f)/(forks.end()-forks.begin()),0.,1.);
  double side=forks.lane==0?1.:-1.;
  if(plan&1)side=-side;
  if((plan&2)&&!forks.lane)return;
  if((plan&4)&&forks.lane)return;
  if((plan&8)&&!BEST.p.empty())side=(s.E>BEST.E?1.:-1.)*(plan&1?-1.:1.);
  if(plan&16)side=forks.lane==0?0.:1.;
  double scale=plan&32?.055:plan&64?.23:.12;
  amount=scale*side*min(1.,ramp*(plan&128?1.25:plan&256?12.:2.34));
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)relief.rebate[u][v]-=float(amount*.000002*(junction[u][v]>>19));
 }
 double shift()const{return (plan&512?-.72:plan&1024?.65:0.)*amount;}
} laneBias;

'''
 if mode is not None:block=block.replace(' int plan=0;',f' static constexpr int plan={mode};')
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',block+'static void anneal(State&s')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);\n    else relief.strength=0.;','''if(frac>=.12&&frac<.959){
     relief.update(s,frac);laneBias.prepare(s,frac);
    }else relief.strength=laneBias.amount=0.;''')
 sub('if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd)+laneBias.shift();')
 if mode is None:
  sub(' static Pivot dual;RNG pivotRng',' laneBias.plan=atoi(envs("STUDY","0"));\n static Pivot dual;RNG pivotRng')
  sub('purse.reset();closeWindows();',r'''fprintf(stderr,"lanes %ld %ld %d %d\n",iters,accepted,forks.lane,forks.winner);
 purse.reset();closeWindows();''')
 else:assert all(q not in z for q in ['abort();','STUDY','fprintf(stderr'])
 return z
def pilot():
 from sixpace import use_recent
 tag='lktradefork_a'
 write(n,build());cc(n)
 arms=[0,1,2,3,4,5,8,9,16,32,33,34,64,65,66,128,129,256,257,512,513,1024,1025,520,1032]
 use_recent()
 test(tag,'balance55',0,[n+':'+str(t) for t in arms]+['judge403035776']+['pathlk'+str(v)for v in [36,47,55,61,65,68,70,72,73,74,75]if(g/('pathlk'+str(v))).exists()],3.6,593127)
 report([tag])
if __name__=='__main__':pilot()

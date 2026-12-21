from gap2 import *
def integrate(code,body,arm=None):
 s=code[:code.index('static void exactBitmaskDP')]+code[code.index('static bool smallSearch'):]
 s=s.replace('if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP','exactWindowDP')
 body=body[:body.index('fprintf(stderr,')]+ ' \n }\n};\n'
 body=body.replace('  scheme=atoi(envs("MODE","1"));','  scheme=cfg;').replace('void run(State&s,RNG&r,double end)','void run(State&s,RNG&r,double end,int cfg)')
 body=body.replace('  s=BEST;if(net.n)net.solve(s,end);','  s=BEST;if(net.n&&elapsed()<end)net.solve(s,end);')
 body=body.replace(' if(start>=end)return;', ' if(start>=end)return;')
 s=s.replace('int main(){',body+'\nint main(){')
 start=s.index('   anneal(cur,rng,TL*(N<50')
 end=s.index('  State s=BEST.p.empty()?cur:BEST;',start)
 routine='''   int cfg=atoi(envs("MODE","1"));
   bool deep=N>=120&&cur.cost<=B;
   double allotted=deep?((cfg/256)==0?.21:(cfg/256)==1?.38:(cfg/256)==2?.55:.13):0.;
   double pre=TL*(1-allotted);
   anneal(cur,rng,deep?pre*.975:TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;
   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(pre*(deep?.998:.945),tm+TL*0.05));
    if(deep&&elapsed()<TL*.944){
     static GapWalk walk;
     cur=BEST;
     walk.run(cur,rng,TL*.953,cfg%256);
    }
    buildNetEdges();
    static Band w;
    cur=BEST;
    w.apply(cur,rng,TL*.982);
   }
  }
'''
 if arm is not None:routine=routine.replace('int cfg=atoi(envs("MODE","1"));','constexpr int cfg='+str(arm)+';')
 s=s[:start]+routine+s[end:]
 return s
if __name__=='__main__':(b/'inter.cpp').write_text(integrate(s,w))

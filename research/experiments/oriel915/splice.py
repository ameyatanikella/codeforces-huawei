from replay import *
from thin import *
def program():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  WindowPenalty w;fill_n(w.multiplier,N,4);w.init(s);scal=.001+38*min(.01,s.invQG);
  int reach=atoi(envs("SPAN","120")),count=0;
  splice.keep=atoi(envs("K","25"));splice.length=atoi(envs("LEN","5"));
  int order[512];iota(order,order+N,0);
  bool again=true;
  while(again&&elapsed()<stop){
   again=false;
   for(int i=N-1;i>=0;i--)swap(order[i],order[rng.range(i+1)]);
   for(int t=0;t<N;t++){
    int k=order[t];if(k<2||k>N-2)continue;
    if(elapsed()>=stop)break;
    ++count;splice.begin(s,1.,1.e5,0.);
    if(splice.wide(s,w,k,reach)){
     offerBest(s);again=true;
     if(!validOrder(s.p)||s.cost!=fullCost(s.p)||fabs(s.F()-scoreF(s.p))>1.e-10)return 7;
    }
   }
  }
  fprintf(stderr,"done %d %d %lld %.7f %.9f %.10f\\n",count,splice.won,splice.probes,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
def live(z=None):
 z=z or lean()
 z=one(z,'static void anneal(',inc('splice')+'\nstatic void anneal(')
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 splice.mode=atoi(envs("MODE","1"));splice.model=splice.mode&16;splice.length=atoi(envs("LEN","4"));
 splice.keep=atoi(envs("K","5"));splice.depth=atoi(envs("DP","6"));splice.axis=atoi(envs("AX","3"));
 int cutFrequency=atoi(envs("HZ","14"));double kick=atof(envs("FROM",".16")),throttle=atof(envs("TEMP","1"));''')
 z=one(z,'  extension=recovery/invT;', '''  extension=recovery/invT;
  if(soft&&fraction>=kick&&int((rng.s>>5)&1023)<cutFrequency){
   splice.begin(s,price,pressure,throttle*coins[rng.next()&4095]/invT);
   bool paid=splice.mode&1?splice.meet(s,win,rng):splice.pivot(s,win,rng);
   if(paid){accepted++;tide.record(s);if(!win.total)offerBest(s);}
   continue;
  }''')
 z=one(z,'purse.reset();closeWindows();', '''fprintf(stderr,"splice %d %d %d %d %lld\\n",splice.scan,splice.checked,splice.won,splice.chainWon,splice.probes);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 if 'live' in sys.argv:build('splice',trial(live()))
 if 'check' in sys.argv:compile_replay(inc('splice'),program(),'splice0')

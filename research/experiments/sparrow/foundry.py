"""Band compilation, time, width, archive feedback and a zero-draw
finish. Always decide a new incumbent by feasibility and raw objective."""
from kagu import *
def finish(z,fast=True,timer=True,width=244,feedback=False,longer=False,medium=False,chains=False):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 if timer:
  sub('"ROUTE_TL","4.75"','"ROUTE_TL","4.86"')
  sub('wall*(4.75/4.82)','wall*(4.86/4.93)')
  sub('target stays at 4.75 s','target stays at 4.86 s')
 if fast:
  sub('LX\nstruct Band{','HX\nstruct Band{')
  sub('static void polish(State&','LX\nstatic void polish(State&')
 if width!=244:
  assert 1<=width<=1024
  sub('int width=244,degree','int width='+str(width)+',degree')
 if feedback:
  sub('if(scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);','''if(scoreF(p)>s.F()+1.e-12){
     s.init(p);offerBest(s);
     // Keep one scratch row for the current route in Trellis::solve.
     static int evict=0;
     int target=net.n<Trellis::M-1?net.n++:evict++%(Trellis::M-1);
     copy_n(p.data(),N,net.p[target]);
    }''')
  sub('w.apply(cur,rng,TL*.98);','w.apply(cur,rng,TL*.967);')
  sub('net.solve(cur,min(TL*.992,elapsed()+TL*0.015),max(0,net.n-960));','net.solve(cur,min(TL*.992,elapsed()+TL*.025));')
 if longer:sub('a++)for(int len=1;len<=4;len++)for(int dir','a++)for(int len=1;len<=8;len++)for(int dir')
 if medium:
  sub('if(N>=50)for(double &d:shock)', 'if(N>=25)for(double &d:shock)')
  sub('TL*(N<50?.962:cutoff)','TL*(N<25?.962:N<50?.905:cutoff)')
  sub('if(N>=50&&!BEST.p.empty()){','if(N>=25&&!BEST.p.empty()){\n    if(N<50){initQ(10);prepareIncoming();}')
 if chains:
  sub('static void polish(State&', '''static void sealGaps(State&s,double stop){
 if(N<25||elapsed()>=stop)return;
 WindowPenalty w;
 fill_n(w.multiplier,N,1);w.init(s);
 relief.strength=0;extension=0;prevDepth=4;
 // Try promising rotations deterministically with no admission coin.
 // Nothing is retained unless the entire repaired result improves.
 for(int k=0;k<10&&elapsed()<stop;k++)for(int i=0;i<N&&elapsed()<stop;i++){
  int u=s.p[i];if(k>=PREFN[u])continue;
  int j=s.pos[PREF[u*24+k]&65535],a=i+1;
  if(a==j||i==j)continue;
  for(int side=0;side<2;side++){
   int x=side?j+1:a-1;
   if(a<j?(x>=a&&x<=j):(x<=j||x>=a))continue;
   Move m;m.a=min({a,j,x});m.c=max({a,j,x})-1;m.b=a+j+x-m.a-m.c-1;
   deltaBlock(s,m);double d=deltaF(s,m,1);
   if(d< -1.35*scal||!feasibleMove(s,m))continue;
   if(d>1.e-12){turn(s,w,m,0);offerBest(s);break;}
   if(chainStep(s,w,m,d,1.,2.,prevDepth)){
    if(!w.total&&s.cost<=B&&s.F()>BEST_F+1.e-12&&validOrder(s.p))offerBest(s);
    s=BEST;w.total=0;w.init(s);break;
   }
  }
 }
}
static void polish(State&''')
  sub('  polish(s,TL*0.994);','  if(!BEST.p.empty())sealGaps(s,min(TL*.995,elapsed()+.015));\n  polish(s,TL*0.994);')
 return z
def fulvetta():return finish(kagu())
def pintail():return finish(kagu(),width=320,feedback=True)
def roller():return finish(kagu(),width=360,feedback=True,longer=True,medium=True,chains=True)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'envs("MODE"'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)

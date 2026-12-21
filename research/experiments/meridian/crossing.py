from build import *
def crossing(z):
 z=replace(z,' ll dC=0;\n}\n;\nstatic inline void deltaBlock',' ll dC=0;\n int flips=0;\n}\n;\nstatic inline void deltaBlock')
 z=replace(z,'static inline void turn(State&',r'''// For XY -> YX, only arcs with one endpoint in each block change.
// Count newly inverted arcs and restored ones on the shorter side.
static int debt,capD;
static double arcFee;
static inline int crossings(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c+1,change=0;
 bool left=b-a<=c-b;
 int l=left?a:b,h=left?b:c;
 int x=left?b:a,y=left?c:b;
 const auto&out=left?succ:pred;
 const auto&in=left?pred:succ;
 for(int k=l;k<h;k++){
  int u=s.p[k];
  for(int v:out[u])change+=unsigned(s.pos[v]-x)<unsigned(y-x);
  if(debt)for(int v:in[u])change-=unsigned(s.pos[v]-x)<unsigned(y-x);
 }
 return change;
}
static inline void turn(State&''')
 z=replace(z,' if(w.freeAll){applyMove(s,m);return;}',' debt+=m.flips;\n if(w.freeAll){applyMove(s,m);return;}')
 z=replace(z,'inv.dC=-m.dC;', 'inv.flips=-m.flips;inv.dC=-m.dC;')
 z=replace(z,'if(rem+pressure*d+.72*scal<=bound)continue;','if(rem+pressure*d+.72*scal+arcFee*debt<=bound)continue;')
 z=replace(z,'''   if(rem+pressure*d<=bound)continue;
   int p=w.delta''','''   if(rem+pressure*d+arcFee*debt<=bound)continue;
   if(capD||debt){
    h.flips=crossings(s,h);
    if(debt+h.flips>capD&&h.flips>0)continue;
    double loss=h.flips*arcFee;
    rem-=loss;bonus-=loss;
    if(rem+pressure*d<=bound)continue;
   }
   int p=w.delta''')
 z=replace(z,'||!precedenceBlock(s,h)','||(!(capD||debt)&&!precedenceBlock(s,h))',2)
 z=replace(z,'if(!win.total)return;','if(!win.total&&!debt)return;debt=0;capD=0;')
 z=replace(z,'win.total=0;\n      win.init(s);','win.total=0;debt=0;\n      win.init(s);')
 z=replace(z,'if(soft&&frac>=archStart', 'if(soft&&!debt&&frac>=archStart')
 z=replace(z,'if(soft&&dual.mode', 'if(soft&&!debt&&dual.mode')
 z=replace(z,'    net.save(s,frac);','    if(!debt||net.n)net.save(s,frac);\n    else if(frac>=net.next)net.next=frac+.001;')
 z=replace(z,'if(!win.total)offerBest(s);','if(!win.total&&!debt)offerBest(s);',2)
 z=replace(z,'if(!win.total&&(d>0','if(!win.total&&!debt&&(d>0')
 z=replace(z,' if(heat>.5&&N>=50)edgePrices', ''' const int modeD=atoi(envs("TRIAL","0"));
 int leftD=0;double feedback=1.;
 if(heat>.5&&N>=50)edgePrices''')
 z=replace(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&arcs){
    leftD+=!!debt;
    double stopD=modeD&4?.94:.79;
    capD=frac<stopD?(modeD&2?5:2):0;
    if(!(iters&8191)){
     feedback=clamp(feedback*exp(.055*(leftD/32.-(modeD&2?.67:.36))),.26,2.8);
     leftD=0;
    }
    double controlD=(modeD&1?feedback:1.);
    arcFee=(3.7/invT+.082*scal)*controlD*(1+min(4.,max(0.,(frac-stopD+.1)*24)));
   }''')
 z=replace(z,'   d+=relief.add(s,m);','''   if(m.type&&debt)continue;
   d+=relief.add(s,m);
   if(!m.type&&(capD||debt)){
    if(m.type==0&&d+arcFee*debt<-3*scal)continue;
    m.flips=crossings(s,m);
    if(debt+m.flips>capD&&m.flips>0)continue;
    d-=arcFee*m.flips;
   }''')
 z=replace(z,'win,pressure)&&precedenceBlock(s,m)', 'win,pressure)&&(capD||debt||precedenceBlock(s,m))')
 z=replace(z,'precedenceSwap(s,m):precedenceBlock(s,m))', 'precedenceSwap(s,m):(capD||debt||precedenceBlock(s,m)))')
 z=replace(z,'if(!m.type&&int(rng.s>>50&15)<liftR','if(!m.type&&!debt&&int(rng.s>>50&15)<liftR')
 return z
def audit(z):
 z=replace(z,'   double t=elapsed();\n   tick=', '''   double t=elapsed();
   int inv=0,err=0;
   for(int u=0;u<N;u++){
    for(int v:succ[u])inv+=s.pos[v]<s.pos[u];
    if(s.p[s.pos[u]]!=u)abort();
    if(soft)err+=win.distance(u,s.pos[u])*win.multiplier[u];
   }
   ll g0,e0;fullGEi(s.p,g0,e0);
   if(inv!=debt||err!=win.total||s.cost!=fullCost(s.p)||g0!=s.Gi||e0!=s.Ei)abort();
   tick=''')
 z=replace(z,'if(f>BEST_F){\n  BEST_F=f;', 'if(f>BEST_F){\n  if(!validOrder(s.p))abort();\n  BEST_F=f;')
 return z
if __name__=='__main__':
 z=crossing(kagu())
 if len(sys.argv)>1:many({'cross':z,'crossAud':audit(z)})
 else:print(len(z),len(audit(z)))

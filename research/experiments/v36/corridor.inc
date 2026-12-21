// Move the middle by a prescribed distance. A unit change often relieves
// one recurring window conflict. Choose the lengths of both outside runs
// together. The chosen step does not participate in a chain continuation.
struct Corridor {
 int mode=atoi(envs("AIM","1")),stride=atoi(envs("STRIDE","16384"));
 double temperature=atof(envs("SPICE",".53")),begin=atof(envs("OPEN",".25")),end=atof(envs("CLOSE",".982"));
 int limit=atoi(envs("SPAN","86")),singles=atoi(envs("SINGLE","1"));
 long long calls=0,probes=0,viable=0,chosen=0,freeing=0,travelled=0;
 int ranges[505],unsafe[505];
 bool scan(const State&s,const WindowPenalty&w,int pivot,int drift,int lag,double coin,
           double price,double pressure,double temp,unsigned seed,Move&out,double&val){
  if(lag<=0||lag>=N||abs(drift)>=lag)return false;
  ranges[0]=unsafe[0]=0;
  for(int k=0;k<N;k++){
   int v=s.p[k],z=w.distance(v,k+drift);
   ranges[k+1]=ranges[k]+w.multiplier[v]*z-w.D[k];
   unsafe[k+1]=unsafe[k]+(z>8);
  }
  double best=0;
  auto cross=[&](int a,int b,int&g,int&r){
   int u=a?s.p[a-1]:N,v=b?s.p[b-1]:N,x=a<N?s.p[a]:N,y=b<N?s.p[b]:N;
   unsigned h=junction[u][x]+junction[v][y],t=junction[u][y]+junction[v][x];
   g=int(t&524287)-int(h&524287);r=int(t>>19)-int(h>>19);
  };
  // A=[a,b), I=[b,c), B=[c,d), c=a+lag, d=b+lag+drift.
  // A advances by lag+drift, I by drift, B by -lag.
  for(int a=max(0,pivot-lag+1);a<=min(pivot,N-lag);a++){
   int c=a+lag,b=a+max(0,-drift),d=b+lag+drift;
   int last=min(pivot,N-lag-drift);
   if(b>last)continue;
   int G,E;cross(a,c,G,E);
   int tax=0;
   auto add=[&](int k,int to){
    int v=s.p[k],x=w.distance(v,to);
    tax+=w.multiplier[v]*x-w.D[k];return x<=8;
   };
   bool ok=true;
   for(int i=a;i<b;i++)ok&=add(i,i+lag+drift);
   for(int i=c;i<d;i++)ok&=add(i,i-lag);
   if(!ok)continue;
   for(;b<=last;b++,d++){
    if(b>a+max(0,-drift)&&(!add(b-1,d-1)||!add(d-1,d-1-lag)))break;
    if(unsafe[c]!=unsafe[b])continue;
    Move h;
    if(a==b||c==d){
     if(!singles||drift==0)continue;
     h.a=a;h.b=a==b?c:b;h.c=d-1;deltaBlock(s,h);
    }else{
     h.type=2;h.a=a;h.b=b;h.j=c;h.c=d-1;
     int g,e;cross(b,d,g,e);h.dGi=G+g;h.dEi=E+e;
     h.dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
    }
    ++probes;
    int excess=tax+ranges[c]-ranges[b];
    double gain=deltaF(s,h,1,price)-pressure*excess;
    if(gain+coin<=0)continue;
    double fit=gain+coin+temp*shock[(seed+47*a+127*b)&65535];
    if(fit<=best||!(h.type?fourPrec(s,h):precedenceBlock(s,h)))continue;
    ++viable;best=fit;val=gain;out=h;
   }
  }
  return best>0;
 }
 bool step(State&s,WindowPenalty&w,RNG&gen,double price,double pressure,double invT){
  if(!mode)return false;
  int pivot=gen.range(N),shift=(gen.next()&1)?1:-1;
  if(mode!=2&&w.total){
   int t=gen.range(w.total);
   pivot=int(upper_bound(w.prefix,w.prefix+N+1,t)-w.prefix)-1;
   shift=lo[s.p[pivot]]>pivot?1:-1;
   if(mode==4)shift*=min(5,w.distance(s.p[pivot],pivot));
   if(mode==5)shift=-shift;
  }else if(mode==6)return false;
  if(mode==3)shift=0;
  int lag=abs(shift)+1+gen.range(min(N-abs(shift)-1,limit));
  double coin=coins[gen.next()&4095]/invT,v;
  Move h;
  ++calls;
  if(!scan(s,w,pivot,shift,lag,coin,price,pressure,temperature/invT,gen.next(),h,v))return false;
  int old=w.before(h);
  auto no=[](int){return false;};
  int diff=w.delta(s,h,old,no);
  if(diff==w.forbidden||deltaF(s,h,1,price)+coin<=pressure*diff)return false;
  chosen++;freeing+=diff<0;travelled+=h.c+1-h.a;
  applyMove(s,h);w.update(s,h,diff);
  return true;
 }
};

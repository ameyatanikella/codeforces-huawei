// Learn which bounds are persistently violated. A single step of the
// search prices an excursion at its old multiplier, even when a chain
// undoes some of the earlier violations. Change prices between steps.
struct Cove{
 static constexpr int limit=24;
 int mode=0;
 double late[505]{},leak=0,ready=0,lean=0;
 int life=0;
 double price=1.;
 long long checks=0;
 void update(WindowPenalty&w,const State&s,double f,double legal){
  if(w.freeAll||mode&8192)return;
  const double gain=(mode&8)?.18:.075;
  ++life;
  double load=0,hits=0,mean=0;
  for(int k=0;k<N;k++){
   int u=s.p[k];
   double z=w.D[k]>0;
   load+=z;hits+=z&&late[u]>.25;
   late[u]+=gain*(z-late[u]);mean+=late[u];
  }
  if(!(mode&32)){
   for(int k=0;k<N;k++){
    int u=s.p[k];
    double h=late[u];
    double base=mode&1?3.:mode&2?5.:4.;
    double x=mode&4?7.:mode&16?34.:18.;
    double a=base+x*max(0.,h-.04);
    if(mode&128)a=base*(1.+2.4*sqrt(h));
    if(mode&256)a=base+x*max(0.,h-mean/N);
    if(mode&512)a=base+x*(1.-h)/(5.+14.*h);
    w.multiplier[u]=clamp(int(a+.5),2,limit);
   }
   w.init(s);
   for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
   w.total=w.prefix[N];
  }
  double step=gain;
  if(life<12)step=max(gain,1./life);
  leak+=step*(load-leak);
  ready+=step*(legal-ready);
  if(mode&64){
   // Legal samples come in bursts. Compare the log odds of recent
   // release with a moving reference. Do not force a minimum number
   // of violations when there are few active bounds.
   double desired=(mode&1024?.11:mode&2048?.006:.033);
   double r=log((desired+.025)/(ready+.025));
   double p=clamp(leak/(N*.002+.5),0.,6.);
   double z=clamp(r+.36*log(.75+p),-1.3,1.6);
   lean+=.10*(z-lean);
   double span=clamp((.95-f)*6.,0.,1.)*clamp(f*12.,0.,1.);
   price=exp((mode&4096?-.41:.41)*lean*span);
  }
 }
 void check(const State&s,const WindowPenalty&w){
  if(!(mode&16384)||w.freeAll)return;
  int h=0;
  for(int k=0;k<N;k++){
   int u=s.p[k],d=WindowPenalty::distance(u,k);
   h+=d*w.multiplier[u];
   if(d>8||w.weight[k]!=w.multiplier[u]||w.D[k]!=d*w.weight[k]||(w.total&&w.prefix[k+1]!=h))abort();
  }
  if(h!=w.total)abort();
  checks++;
 }
} cove;

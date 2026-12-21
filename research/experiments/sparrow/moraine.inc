// Keep a rolling estimate of both how often a whole route is within
// its windows and how many weighted places must be reclaimed otherwise.
// Control a positive multiplier in log space. The feasible answer is
// still scored without this temporary objective.
struct Moraine{
 int mode=0,n=0,checked=0,jobs=0;
 double load=0,level=0,prob=0,last=0,initial=0,final=0,raw=0;
 struct Bucket{
  double count=0,clean=0,depth=0,p=0,c=0,ratio=0,ok=0,score=0,peak=0;
  int done=0,nonempty=0;
 } bins[8];
 void init(){
  mode=atoi(envs("MODE","0"));
  for(int i=0;i<N;i++)jobs+=lo[i]>0||hi[i]<N-1;
 }
 void sample(const State&s,const WindowPenalty&w,double frac,double mult,double cost,double invT){
  if(!jobs)return;
  Bucket&z=bins[clamp(int(frac*8),0,7)];
  z.count++;z.clean+=w.total==0;z.depth+=w.total*.25;
  z.c+=mult;z.ratio+=cost*4*invT;z.p+=cost*4;
  z.peak=max(z.peak,.25*w.total);
  ++n;load+=log1p(.25*w.total);
  if(w.total==0&&s.cost<=B){
   ++z.nonempty;
   double q=s.F();
   if(!z.done||q>z.score)z.score=q;
   z.done=1;
  }
  if(mode&33554432){
   int fee=0;
   for(int k=0;k<N;k++){
    int v=s.p[k];int diff=max({0,lo[v]-k,k-hi[v]});
    if(diff>8||w.D[k]!=w.multiplier[v]*diff||w.weight[k]!=w.multiplier[v])abort();
    fee+=w.D[k];
    if(w.total&&fee!=w.prefix[k+1])abort();
   }
   if(fee!=w.total)abort();
   ++checked;
  }
 }
 double price(double old,int legal,double f,double T,double unit){
  double def=clamp(old*exp(.10*(.059*.18-legal/32.0)),.04,4.);
  if(!jobs||!n)return def;
  double clean=double(legal)/n;
  double mean=load/n,rate=(mode&1)?.28:(mode&2)?.025:.092;
  if(!last){level=mean;prob=clean;initial=log(old);}
  level+=rate*(mean-level);prob+=rate*(clean-prob);
  load=0;n=0;
  double dt=clamp(f-last,1.e-5,.025);last=f;
  if(mode&4)return def;
  double u=clamp(f/.982,.0,1.),step=u*u;
  double high=mode&8?.64:mode&16?.96:.81;
  double ramp=clamp((f-high)/max(.02,1.-high),0.,1.);
  double aim=mode&32?.035:mode&64?.0008:.008;
  aim+=ramp*ramp*(mode&128?.75:mode&256?.1:.38);
  double depth=log1p((mode&512?13.:mode&1024?2.1:5.)*(1.-.935*u*u*u));
  if(mode&2048)depth=log1p(1.1-.92*step);
  if(mode&4096)depth+=min(.6,jobs/500.);
  double r=clamp(log((aim+.006)/(prob+.006)),-2.8,2.8);
  double v=clamp(level-depth,-1.7,1.7);
  double obs=mode&8192?v:mode&16384?r:.52*r+.48*v;
  double slope=(mode&32768?.41:mode&65536?2.2:1.);
  double d=mode&131072?dt*16.:.019;
  if(mode&262144)d=min(.08,max(.01,sqrt(dt)*.49));
  double speed=d*slope;
  if(mode&524288)speed*=.24+1.38*u;
  if(mode&1048576)speed*=1.45-1.23*u;
  double lower=mode&2097152?.065:.018;
  double high0=mode&4194304?2.:6.;
  if(mode&8388608){
   double stepRef=T/(unit*.075*pow(2./.075,step));
   lower=max(lower,min(.8,stepRef*.17));
  }
  if(mode&16777216)initial+=.025*(log(def)-initial);
  initial=clamp(initial+speed*obs,log(lower),log(high0));
  if(mode&67108864&&f<.38){initial=log(def);return def;}
  return exp(initial);
 }
 void show(long it,long ac){
  fprintf(stderr,"moraine %d %ld %ld %d %d\n",mode,it,ac,jobs,checked);
  for(int j=0;j<8;j++){
   Bucket&q=bins[j];if(!q.count)continue;
   fprintf(stderr,"band%d %.0f %.6f %.4f %.5f %.5f %.6f %.1f %d %.9f\n",j,q.count,q.clean/q.count,q.depth/q.count,q.c/q.count,q.ratio/q.count,q.p/q.count,q.peak,q.nonempty,q.score);
  }
 }
} moraine;

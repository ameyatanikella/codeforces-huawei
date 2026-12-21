// Interleaved walks share all route archives. Keep short-term
// displacement history with the trajectory, including on reversal.
struct Equinox{
 int mode=0;
 void setup(){mode=atoi(envs("MODE","0"));}
 long long begun=0,met=0,won=0,promoted=0,errors=0,fast=0,changed=0,checked=0;
 double diff=0;
 void show(long it,long ac){
  fprintf(stderr,"equinox %d %ld %ld %lld %lld %lld %lld %lld %lld %lld %.6f\n",mode,it,ac,begun,met,won,promoted,fast,changed,checked,diff);
 }
 void audit(const State&z){
  State q;q.init(z.p);
  if(q.cost!=z.cost||q.Gi!=z.Gi||q.Ei!=z.Ei||q.pos!=z.pos||q.PO!=z.PO||q.PP!=z.PP)abort();
  for(int i=0;i<N;i++){
   if(WindowPenalty::distance(z.p[i],i)>8)abort();
   for(int j:succ[i])if(z.pos[j]<=z.pos[i])abort();
  }
  ++checked;
 }
 State hold;
 Drift lag;
 bool hot=false,started=false,done=false;
 int cooldown=0;
 RNG rng{70818210143ULL};
 double regular=0,oldMean=0;
 double ratio()const{return mode&2?1.22:mode&4?1.:mode&8?.91:1.095;}
 void flip(){
  if(!started||done)return;
  reverse(hold.p.begin(),hold.p.end());hold.rebuild(0,N-1);
  for(int k=0;k<min(lag.at,15);k++){
   int inv[505];fill_n(inv,N,-1);
   auto row=lag.lag[k];
   for(int i=0;i<N;i++)if(row[i]>=0)inv[row[i]]=i;
   copy_n(inv,N,row);
  }
 }
 double worth(const State&q,const WindowPenalty&w,double price,double pressure){
  double f=q.F()-(price-1.)*q.cost*INV_B;
  for(int i=0;i<N;i++){
   int u=q.p[i];f-=pressure*w.multiplier[u]*w.distance(u,i);
   if((mode&4096)&&relief.strength&&i)f+=relief.rebate[q.p[i-1]][u];
  }
  return f;
 }
 void change(State&s,WindowPenalty&w,long it,double frac,double price,double pressure,
             double &adj,double &ema,double invT,int*hist){
  if(!mode||done||frac<(mode&16?.18:mode&32?.63:.40))return;
  bool quit=frac>(mode&64?.73:mode&128?.955:.874);
  if(!quit&&(it&((mode&1024)?8191:(mode&2048)?65535:16383)))return;
  if(quit&&!started){done=true;return;}
  if(!started){
   hold=s;lag=drift;started=true;begun++;return;
  }
  if(!hot&&!quit&&++cooldown<((mode&8192)?1:(mode&16384)?6:3))return;
  if(mode&1048576){audit(s);audit(hold);}
  bool replace=true;
  if(hot||quit){
   double d=worth(s,w,price,pressure)-worth(hold,w,price,pressure);
   if(hot){
    ++met;won+=d>0;diff+=d/scal;
    for(int i=0;i<N;i++)changed+=s.at(s.pos[i]+1)!=hold.at(hold.pos[i]+1);
   }
   if(quit)replace=d<0;
   else if(mode&256)replace=true;
   else if(mode&(512|32768))replace=d<0;
   else replace=d*invT*(1.-1./ratio())+coins[rng.next()&4095]<=0;
   if(hot){
    promoted+=!replace;adj=regular;ema=oldMean;
   }
  }else{
   regular=adj;oldMean=ema;cooldown=0;
  }
  if(quit)done=true;
  hot=!hot&&!quit;
  if(replace){
   swap(hold,s);swap(lag,drift);
   for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);
   w.init(s);w.prefix[0]=0;
   for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
   w.total=w.prefix[N];refreshBad(s);
  }
  if(!hot&&!quit&&((mode&512)||((mode&65536)&&rng.range(5)==0))){
   hold=s;lag=drift;fast++;
  }
 } 
} equinox;

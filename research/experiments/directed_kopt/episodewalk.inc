// The prior describes the input alone. A second estimate predicts the
// link frequency in independent solutions, given the first part of the
// current walk. An accepted state is always scored on the true objective.
struct Horizon{
 int mode=0;
 double time=0;
 long work=0;
 void price(const State&s,double f){
  if(!mode||!episodes.observations||!relief.strength)return;
  if(f>(mode&1024?.61:.944))return;
  double start=elapsed();
  auto &obs=episodes;
  double strength=(mode&2?.036:mode&4?.15:mode&8?.23:.086)*relief.unit;
  strength*=clamp(((mode&1024?.61:.945)-f)*5.,0.,1.);
  bool update=!(mode&16)&&(!obs.updates||f>=(mode&16384?.12:.20)*obs.updates+.15);
  if(update){
   obs.index();++obs.updates;
   static constexpr double weights[Calendar::K]={HORIZON_COEFFICIENTS};
   for(int a=0;a<N;a++)for(int b=0;b<N;b++){
    double p=likely.chance[a][b];
    if(p<.0009&&obs.history[a][b].seen==0)continue;
    auto row=obs.features(s,a,b,p,f);
    double w=0.;for(int j=0;j<Calendar::K;j++)w+=weights[j]*row[j];
    ++work;
    double q=1./(1.+exp(-w));
    obs.planned[a][b]=float(q-p);
   }
  }
  for(int a=0;a<N;a++)for(int b=0;b<N;b++){
   double p=likely.chance[a][b],d=obs.planned[a][b];
   if(!p)continue;
   double q=clamp(p+d,0.,1.);
   double seen=double(obs.history[a][b].seen)/obs.observations;
   double v=q;
   if(mode&16)v=p;
   if(mode&32)v=(p+q)*.5;
   if(mode&64)v=p+1.7*d;
   if(mode&128)v=d;
   if(mode&256)v=p-d;
   if(mode&512)v=q*(1.-q);
   if(mode&2048)v=sqrt(q);
   if(mode&4096)v-=seen*.18;
   if(mode&8192)v-=seen*.45;
   if(mode&32768)v+=seen*.20;
   if(mode&131072)v=min(.37,q);
   if(mode&262144)v=(1.-f)*p+f*q;
   if(mode&524288)v=q-p*.6;
   if(mode&1048576)v=seen;
   if(mode&65536)if(!isfinite(v)||v< -3.||v>3.)abort();
   int u=mirrored?b:a,vv=mirrored?a:b;
   relief.rebate[u][vv]+=float(strength*v);
  }
  time+=elapsed()-start;
 }
} horizon;

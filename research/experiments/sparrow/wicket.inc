// Repair a position deficit while preserving both links of a misplaced
// vertex. Move a third block across it in the opposite direction.
struct Wicket{
 int mode=0,every=2048;
 long long calls=0,scored=0,eligible=0,kept=0,healed=0,better=0,deep=0;
 void init(){mode=atoi(envs("MODE","0"));every=mode&1?512:mode&2?8192:2048;}
 void show(){
  fprintf(stderr,"wicket %lld %lld %lld %lld %lld %lld %lld\n",calls,scored,eligible,kept,healed,better,deep);
 }
 bool seek(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double phase){
  if(!w.total||phase<(mode&4?.16:mode&8?.76:.44))return false;
  calls++;
  int z=lower_bound(w.prefix+1,w.prefix+N+1,1+r.range(w.total))-w.prefix-1;
  bool rev=w.HIK[z]>0;int t=rev?N-1-z:z;
  int jump=rev?w.HIK[z]:w.LOK[z];
  double heat=mode&16?.26:mode&32?1.7:.92;
  double coin=coins[r.next()&4095]*heat/invT;
  double high=-1e99,raw=0;
  Move best;int diff=0;
  int tries=mode&64?3:mode&128?22:8;
  int reach=mode&256?28:mode&512?500:100;
  bool rescue=!(mode&1024);
  double cost=mode&2048?.03:mode&4096?.18:.08;
  auto at=[&](int k){return s.p[rev?N-1-k:k];};
  auto pos=[&](int x){return rev?N-1-s.pos[x]:s.pos[x];};
  auto test=[&](int a,int b,int c){
   if(a<0||a>t||t>=b||c>N)return;
   Move m;
   m.a=rev?N-c:a;m.b=rev?N-b:b;m.c=(rev?N-a:c)-1;
   if(w.HIK[m.a]+m.c+1-m.b>8||w.LOK[m.b]+m.b-m.a>8)return;
   ++scored;
   deltaBlock(s,m);
   double value=deltaF(s,m,1,price)+coin;
   int old=w.before(m);
   double wish=pressure+cost*scal*.25;
   double cap=rescue?.9*scal:0;
   if(value+old*wish+cap<max(high,0.))return;
   double margin=0.;
   if(rescue){
    auto loss=[&](int x,int y){
     if(x<0||y>=N)return 0.;
     int u=s.p[x],v=s.p[y];unsigned e=junction[u][v];
     return res[u]+bid[v]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
    };
    margin=clamp(max({loss(m.a-1,m.b),loss(m.b-1,m.c+1),loss(m.c,m.a)})*.78,0.,cap);
   }
   auto reject=[&](int d){return d>=0||value+margin-d*wish<max(high,0.);};
   int d=w.delta(s,m,old,reject);if(reject(d)||!precedenceBlock(s,m))return;
   ++eligible;
   double gain=value-d*pressure;
   double estimate=value-d*wish;
   if(gain>0&&!(mode&8192))estimate+=.23*scal;
   else estimate+=margin;
   if(estimate>high){
    best=m;high=estimate;diff=d;raw=value;
   }
  };
  for(int q=0;q<tries;q++){
   int n=jump;
   if(!(mode&16384)&&r.range(3)==0)n=r.range(min(6,jump+2))+1;
   int len=min(n,N-t-1);if(!len)break;
   int b=t+1+r.range(min(reach,N-t-len)),c=b+len;
   if((mode&32768)&&q<2)b=t+1+q,c=b+len;
   if(c>N)continue;
   int x=at(b),y=at(c-1);
   if(mode&65536){
    for(int a=max(0,t-reach);a<=t;a++)test(a,b,c);
    continue;
   }
   for(int side=0;side<2;side++){
    int v=side?y:x;
    bool incoming=rev==bool(side);
    int n=min(mode&131072?12:6,incoming?nr[v]:PREFN[v]);
    for(int i=0;i<n;i++){
     int u=incoming?invQ[v][i]:PREF[24*v+i]&65535;
     test(pos(u)+!side,b,c);
    }
   }
   test(t-r.range(min(t+1,reach)),b,c);
  }
  if(!best.b)return false;
  if(raw>diff*pressure){
   if(tide.avoid(s,best,raw))return false;
   turn(s,w,best,diff);
  }else{
   if(!rescue)return false;
   ++deep;prevDepth=layers;
   if(!chainStep(s,w,best,raw,price,pressure,layers))return false;
  }
  tide.record(s);kept++;
  if(!w.total){++healed;if(s.F()>BEST_F)++better;offerBest(s);}
  return true;
 }
} wicket;

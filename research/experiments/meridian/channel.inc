// Prices for alternate partners and potential cost of putting their
// endpoints in the same part of the order. Learned only on synthetic
// inputs. These terms influence candidate order, never move legality.
struct Channel{
 static constexpr int W=20;
 int mode=0;
 double ratio=.63,stamp=.044;
 float rec=1;
 bool ready=false;
 struct Top{
  float high,second;int who;
  void clear(){high=second=-10;who=-1;}
  void add(float s,int v){
   if(s>high)second=high,high=s,who=v;
   else if(s>second)second=s;
  }
  float delta(float s,int v)const{return clamp(s-(v==who?second:high),-.65f,.65f);}
 } side[2][2][505];
 int low[505],high[505];
 alignas(32) float price[505][W];
 void init(int k){
  mode=k;ratio=mode&1?.35:mode&2?.91:.646;
  stamp=mode&4?.22:.056;ready=false;
 }
 void prep(const State&s,double frac){
  ready=true;stamp=frac+(mode&8?.047:.114);
  rec=1./(.001+38*min(.01,s.invQG));
  double slope=INV_B*rec;
  for(int u=0;u<N;u++){
   for(auto&row:side)for(auto&f:row)f[u].clear();
   int a=lo[u],b=hi[u];
   for(int v:pred[u])a=max(a,s.pos[v]+1);
   for(int v:succ[u])b=min(b,s.pos[v]-1);
   low[u]=a;high[u]=b;
   float best=1.e20;
   for(int t=0;t<W;t++){
    int i=t*N/W,j=(t+1)*N/W-1;
    int k=clamp(s.pos[u],i,j);
    double val=(s.PO[k]*PIN[u]-s.PP[k]*O[u])*slope+.18*min(7,max({0,a-j,i-b}))+.19*min(11,max({0,lo[u]-j,i-hi[u]}));
    best=min(best,price[u][t]=val);
   }
   for(float&x:price[u])x-=best;
  }
  for(int u=0;u<N;u++){
   int next=s.at(s.pos[u]+1);
   for(int v=0;v<N;v++){
    if(weight[u][v]<-10.)continue;
    float g=(sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v])*rec;
    side[0][0][v].add(g,u);side[1][0][u].add(g,v);
    if(v!=next)side[0][1][v].add(g,u),side[1][1][u].add(g,v);
   }
  }
 }
 inline double predict(const State&s,int u,int v,double reg,double z,double lost,double fee,int du,int dv,double cu,double cv,bool reverse)const{
  int i=s.pos[u],j=s.pos[v];
  double di=abs(i+1-j);
  int gap=max(0,max(low[u],low[v]-1)-min(high[u],high[v]-1));
  int pv=max({0,low[v]-i-(i<j),i+(i<j)-high[v]});
  int pu=max({0,low[u]-j+(i<j),j-(i<j)-high[u]});
  float joint=1.8f;
  for(int t=0;t<W;t++)joint=min(joint,price[u][t]+price[v][t]);
  if(reverse)swap(du,dv),swap(cu,cv),swap(pu,pv);
  int l=max(lo[u],lo[v]-1),r=min(hi[u],hi[v]-1);
  auto&tab=side[reverse];
  float a=tab[0][reverse?u:v].delta(reg,reverse?v:u);
  float b=tab[1][reverse?u:v].delta(reg,reverse?v:u);
  cu=clamp(cu,-.6,2.);cv=clamp(cv,-.6,2.);
  double out=12.48*reg+.53*z-2.01*min(1.,fee)-2.71*lost-1.87*di/N-.15*min(1.,di/18)
     -.48*min(.6,.04*du)-.39*min(.6,.04*dv)-.87*min({1.,cu+.09*du,cv+.09*dv})
     -.41*cu-.35*cv-.42*min(.8,.06*pu)-.13*min(.8,.06*pv)-.82*min(.75,.07*gap)
     -1.65*min({1.,cu+.08*pu,cv+.08*pv})-.27*joint-3.87*min(.20f,joint)
     +1.35*a-2.47*b-2.80*max(0.f,a)-.17*max(0,r-l)/N+2.23*min(.5,.055*min(pu,pv))
     -5.03*clamp(double(O[u]*PIN[v]-PIN[u]*O[v])*INV_B*rec,-.14,.14);
  return out;
 }
} channel;

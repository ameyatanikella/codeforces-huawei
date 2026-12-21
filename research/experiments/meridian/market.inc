// Reprice an entering edge by competition for both of its ports.
// A sparse, damped matrix-scaling step gives an approximate matching
// in which each agent has one predecessor and one successor. Fractional
// edges serve only to set proposal prices in the main walk.
struct Matching{
 struct Cell{double ratio;int to;};
 Cell sparse[505][26];
 int cnt[505],mode=0,step=0;
 double next=0.,a[505],b[505];
 double temp=0.0,ramp=0.;
 int l[505],h[505];
 bool swapped=false;
 void init(int m){
  mode=m;
  ramp=mode&1?.75:mode&2?.23:.48;
  temp=mode&4?.039:mode&8?.12:.071;
  next=.112;
 }
 // Put u and v together before slot k, removing them first. The
 // prefix bill is linear in the aggregate volume of both agents.
 // Ignore internal dependencies only when moving the pair as a unit.
 double charge(const State&s,int u,int v){
  int i=s.pos[u],j=s.pos[v];
  int low=max(l[u],l[v]-1),high=min(h[u],h[v]-1);
  int obstruct=0;
  if(low>high){obstruct=min(12,low-high);swap(low,high);}
  low=max(low,0);high=min(high,N-2);
  if(low>high)return scal*.6;
  if(mode&64)return scal*min(.48,.065*obstruct);
  ll x=O[u]+O[v],y=PIN[u]+PIN[v],z=O[u]*PIN[v]-O[v]*PIN[u];
  ll fixed=O[u]*s.PP[i]-PIN[u]*s.PO[i]+O[v]*s.PP[j]-PIN[v]*s.PO[j];
  int first=min(i,j),last=max(i,j);
  auto trial=[&](int k){
   int slot=k+(k>=first)+(k>=last-1);
   ll sum=s.PO[slot]*y-s.PP[slot]*x+fixed;
   bool outside=slot<=first||slot>last;
   if(outside==(i<j))sum+=z;
   return sum;
  };
  ll fee=min(trial(clamp(i,low,high)),trial(clamp(j-1,low,high)));
  if(mode&16)fee=min({fee,trial(low),trial(high),trial((low+high)/2)});
  double w=min(.46,.067*obstruct)+.095*abs(i+1-j)/N;
  return w*scal+clamp(fee*INV_B,-.32*scal,1.4*scal);
 }
 void update(const State&s){
  double T=temp*scal,theta=mode&32?0.:mode&128?.76:.43;
  for(int u=0;u<N;u++){
   l[u]=lo[u],h[u]=hi[u];
   for(int v:pred[u])l[u]=max(l[u],s.pos[v]+1);
   for(int v:succ[u])h[u]=min(h[u],s.pos[v]-1);
  }
  for(int i=0;i<N;i++){
   int u=s.p[i],n=0,o=s.at(i+1);
   auto add=[&](int v){
    uint32_t q=junction[u][v];
    double gain=(q&524287)*s.invQG*.001-(q>>19)*.000002;
    double cost=o==v?0.:theta*charge(s,u,v);
    double d=(gain-purse.bas[u]-purse.bb[v]-cost)/T;
    sparse[u][n++]={exp(clamp(d,-18.,15.)),v};
   };
   for(int v:preferred[u])if(v!=o)add(v);
   if(o>=0)add(o);
   cnt[u]=n;
  }
  double left[505],right[505],mass[505];fill_n(right,N,1.);
  for(int t=0;t<6;t++){
   fill_n(mass,N,.04);
   for(int u=0;u<N;u++){
    double sum=.04;
    for(int k=0;k<cnt[u];k++){
     auto e=sparse[u][k];sum+=e.ratio*right[e.to];
    }
    left[u]=1./sum;
    for(int k=0;k<cnt[u];k++){
     auto e=sparse[u][k];mass[e.to]+=e.ratio*left[u];
    }
   }
   for(int v=0;v<N;v++)right[v]=1./mass[v];
  }
  double sa=0,sb=0;
  for(int u=0;u<N;u++){
   a[u]=-T*log(left[u]);b[u]=-T*log(right[u]);sa+=a[u];sb+=b[u];
  }
  double centerA=sa/N,centerB=sb/N;
  for(int u=0;u<N;u++){
   a[u]=ramp*clamp(a[u]-centerA,-.45*scal,.45*scal);
   b[u]=ramp*clamp(b[u]-centerB,-.45*scal,.45*scal);
  }
  ++step;swapped=mirrored;
 }
 void sample(const State&s,double frac){
  if(frac>=next||swapped!=mirrored){
   if(frac>=.106){update(s);next=frac+(mode&256?.023:.052);}
  }
  if(!step)return;
  for(int u=0;u<N;u++){
   res[u]+=a[u];bid[u]+=b[u];
  }
 }
} market0;

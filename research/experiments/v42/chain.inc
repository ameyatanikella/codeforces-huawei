// Detach a run, then jointly choose its new gap and an arbitrary sequence
// of touching rotations of the remaining route. Each prefix is in one
// of two lanes, before or after the insertion. Its lane, base length and
// last agent suffice to price every possible continuation.
struct Shuttle{
 SETTINGS
 COUNTERS
 static constexpr int K=15,X=K+1,HUGE_GAP=262144;
 struct Label{double f;int prev,from;};
 Label tab[2][505][K+2];
 int pen[3*K+1][505];
 bool solve(State&s,WindowPenalty&w,RNG&r,int l,int h,int a,int b,double invT,double price,double pressure,double stop){
  PROBE
  int len=b-a,n=h-l-len;
  int seq[505],*v=seq+1;
  v[-1]=l?s.p[l-1]:N;
  int after=h<N?s.p[h]:N;
  ll po[505]={},pp[505]={};
  double old[505],slope=.001*s.invQG,amp=noise/invT,bill=price*INV_B;
  unsigned seed=r.next(),ahead[505]={};
  auto edge=[&](int u,int v){
   unsigned e=junction[u][v];
   return (e&524287)*slope-(e>>19)*.000002+amp*shock[((seed^unsigned(u*509+v))*0x9e3779b9u)>>16];
  };
  auto index=[&](int u){
   int p=s.pos[u];
   return p<a?p-l:p>=b?p-l-len:-1;
  };
  int low=0,high=n;
  for(int j=a;j<b;j++){
   int u=s.p[j];
   for(int t:pred[u])low=max(low,index(t)+1);
   for(int t:succ[u])if(index(t)>=0)high=min(high,index(t));
  }
  for(int i=0;i<n;i++){
   int u=v[i]=s.p[l+i+(l+i>=a?len:0)];
   old[i]=edge(v[i-1],u);
   po[i+1]=po[i]+O[u];pp[i+1]=pp[i]+PIN[u];
   for(int t:succ[u]){
    int d=index(t)-i-1;
    if(unsigned(d)<2*K)ahead[i]|=1u<<d;
   }
  }
  auto fee=[&](int u,int k){
   int d=w.distance(u,k);
   return d>8?HUGE_GAP:w.multiplier[u]*d;
  };
  for(int z=-radius;z<=len+radius;z++){
   int *p=pen[z+K];p[0]=0;
   for(int i=0;i<n;i++)p[i+1]=p[i]+fee(v[i],l+i+z);
  }
  constexpr double bad=-1.e50;
  for(int e=0;e<2;e++)for(int i=0;i<=n;i++)for(auto&t:tab[e][i])t.f=bad;
  tab[0][0][0].f=0;
  int pick=-1;
  for(int e=0;e<2;e++)for(int i=e?low:0;i<=(e?n:high);i++){
   if(!(i&31)&&elapsed()>=stop)return false;
   auto row=tab[e][i];
   int sh=K+e*len;
   auto join=[&](int u){
    double best=bad;int z=-1;
    for(int j=0;j<=X;j++)if(row[j].f>bad){
     int x=j==X?s.p[b-1]:v[i-1-j];
     double val=row[j].f+edge(x,u);
     if(val>best)best=val,z=j;
    }
    return pair<double,int>(best,z);
   };
   if(!e&&i>=low){
    int cost=0;for(int j=a;j<b;j++)cost+=fee(s.p[j],l+i+j-a);
    if(cost<HUGE_GAP){
     auto [f,z]=join(s.p[a]);
     if(z>=0){
      // Relative to leaving the detached run at the back.
      ll dc=(s.PO[b]-s.PO[a])*(pp[n]-pp[i])-(s.PP[b]-s.PP[a])*(po[n]-po[i]);
      tab[1][i][X]={f-dc*bill-cost*pressure,z,i};
     }
    }
   }
   if(i==n){if(e)pick=join(after).second;continue;}
   int cost=pen[sh][i+1]-pen[sh][i];
   if(cost<HUGE_GAP){
    auto [f,z]=join(v[i]);
    if(z>=0)tab[e][i+1][0]={f-old[i]-pressure*cost,z,i};
   }
   // [i,j) [j,k) becomes [j,k) [i,j). The mask marks all
   // successors of [i,j) still ahead, with bit zero at j.
   unsigned mask=0;
   for(int j=i+1;j<=min(n-1,i+radius);j++){
    mask=(mask>>1)|ahead[j-1];
    if(mask&1)continue;
    auto [f,z]=join(v[j]);
    if(z<0)break;
    f-=old[j]+old[i];
    ll o=po[j]-po[i],p=pp[j]-pp[i];
    auto q=pen[sh+i-j];
    for(int k=j+1;k<=min(n,j+radius);k++){
     if((mask>>(k-j-1))&1)break;
     int gap=k-j;
     int d=q[k]-q[j]+pen[sh+gap][j]-pen[sh+gap][i];
     if(d>=HUGE_GAP)continue;
     ll dc=(po[k]-po[j])*p-(pp[k]-pp[j])*o;
     double val=f+edge(v[k-1],v[i])-dc*bill-pressure*d;
     auto&t=tab[e][k][gap];
     if(val>t.f)t={val,z,i};
    }
   }
  }
  if(pick<0)return false;
  auto path=s.p;
  int pos=h;
  for(int e=1,i=n;e||i;){
   auto&t=tab[e][i][pick];
   if(pick==X){
    for(int j=b;j>a;)path[--pos]=s.p[--j];
    e=0;
   }else{
    int mid=i-pick;
    for(int j=mid;j>t.from;)path[--pos]=v[--j];
    for(int j=i;j>mid;)path[--pos]=v[--j];
    i=t.from;
   }
   pick=t.prev;
  }
  if(path==s.p)return false;
  State z;z.init(path);
  if(z.cost>B)return false;
  int total=0;
  for(int i=0;i<N;i++){
   int u=path[i];total+=fee(u,i);
   for(int t:pred[u])if(z.pos[t]>=i)return false;
  }
  if(total>=HUGE_GAP)return false;
  if(!total)offerBest(z);
  double gain=z.F()-s.F()-(price-1)*(z.cost-s.cost)*INV_B-(total-w.total)*pressure;
  if(gain+coins[r.next()&4095]/invT<=0)return false;
  RECORD
  s=std::move(z);
  w.init(s);
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
  return true;
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double stop){
  int x=BADN&&r.range(4)?s.pos[BADA[r.range(BADN)]]+1:r.range(N+1);
  bool back=x&&(x==N||r.range(2));
  int width=min(N,span);
  int len=r.range(2)?1+r.range(1+r.range(length)):back?coalBwd[s.p[x-1]]:coalFwd[s.p[x]];
  len=min({len,length,width-1,back?x:N-x});
  int a=back?x-len:x,b=a+len;
  int l=clamp(a-r.range(width-len+1),0,N-width);
  return solve(s,w,r,l,l+width,a,b,invT,price,pressure,stop);
 }
};

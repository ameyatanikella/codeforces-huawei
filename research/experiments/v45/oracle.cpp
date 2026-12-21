#define USE_DRIVER
#define PACKED_FIELDS
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 long long paths=0,unseen=0,entries=0,charged=0;
 for(int t=0;t<480;t++){
  auto s=generateCase(3+randomBits.range(6),t,false);
  scal=.001+38*s.invQG;
  double price=1.+randomBits.uni()*2,pressure=.00005*randomBits.range(7);
  WindowPenalty w;
  for(int i=0;i<N;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);
  net.n=2+randomBits.range(40);
  bool arc[256][8]={},raw[8][8]={};
  for(int j=0;j<=net.n;j++){
   auto p=s.p;
   if(j){
    for(int z=0;z<65;z++){
     int i=randomBits.range(N-1);
     if(!isAnc(p[i+1],p[i]))swap(p[i],p[i+1]);
    }
    copy(p.begin(),p.end(),net.p[j-1]);
   }
   int mask=0;
   for(int i=0;i<N;i++){
    int v=p[i];arc[mask][v]=true;mask|=1<<v;
    if(i)raw[p[i-1]][v]=true;
   }
  }
  advice.solve(s,w,price,pressure,net.n+1);
  double best[8][8];for(auto&row:best)fill_n(row,8,-1e30);
  auto p=s.p;
  do{
   int mask=0,fee=0;
   for(int i=0;i<N;i++){
    int u=p[i];if(!arc[mask][u])break;
    mask|=1<<u;
    fee+=w.multiplier[u]*max({lo[u]-i,i-hi[u],0});
   }
   if(mask+1!=(1<<N))continue;
   ll c=0,g=0,e=0;
   for(int i=0;i<N;i++){
    for(int j=0;j<i;j++)c+=O[p[j]]*PIN[p[i]];
    if(i){int h=countArc(p[i-1],p[i]);g+=h&131071;e+=h>>17;}
   }
   ++paths;charged+=fee>0;
   double val=g*.001*s.invQG-.000002*e-c*price/B-fee*pressure;
   for(int i=1;i<N;i++){
    auto &x=best[p[i-1]][p[i]];x=max(x,val);
   }
  }while(next_permutation(p.begin(),p.end()));
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   bool ok=best[u][v]>-1e20;
   assert((advice.stamp[u][v]==advice.gen)==ok);
   if(!ok)continue;
   assert(abs(advice.merit[u][v]-best[u][v])<1.e-10);
   entries++;unseen+=!raw[u][v];
  }
 }
 printf("480 histories, %lld paths (%lld with window charges), %lld conditional scores (%lld new links) matched.\n",paths,charged,entries,unseen);
}

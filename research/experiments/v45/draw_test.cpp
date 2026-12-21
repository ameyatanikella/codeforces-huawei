#define USE_DRIVER
#define PACKED_FIELDS
#include "../v36/audit36.cpp"
double evaluate(const State&s,const WindowPenalty&w,const vector<int>&p,double price,double pressure){
 ll c=0,g=0,e=0;
 int fee=0;
 for(int i=0;i<N;i++){
  int u=p[i];
  for(int j=0;j<i;j++)c+=O[p[j]]*PIN[u];
  if(i){unsigned y=countArc(p[i-1],u);g+=y&131071;e+=y>>17;}
  fee+=w.multiplier[u]*max({lo[u]-i,i-hi[u],0});
 }
 return g*.001*s.invQG-.000002*e-c*price/B-fee*pressure;
}
int main(){
 T_START=chrono::steady_clock::now();
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
 for(double&x:shock)x=-log(-log((randomBits.range(1048576)+.5)/1048576.));
 long long count=0,charged=0,adopt=0,comb=0,legal=0,started=0;
 for(int t=0;t<720;t++){
  auto original=generateCase(3+randomBits.range(6),t,false);
  double price=1.+randomBits.uni()*2,pressure=.0002*randomBits.range(7);
  WindowPenalty w;
  for(int i=0;i<N;i++)w.multiplier[i]=4+randomBits.range(17);
  net.n=2+randomBits.range(50);
  bool arc[256][8]={};
  for(int j=0;j<=net.n;j++){
   auto p=original.p;
   if(j||t%2){
    for(int z=0;z<65;z++){
     int i=randomBits.range(N-1);
     if(!isAnc(p[i+1],p[i]))swap(p[i],p[i+1]);
    }
    if(j)copy(p.begin(),p.end(),net.p[j-1]);else original.init(p);
   }
   int mask=0;
   for(int i=0;i<N;i++){
    int u=p[i];arc[mask][u]=true;mask|=1<<u;
   }
  }
  w.init(original);
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[N];started+=w.total>0;
  double opt=-1e30,old=evaluate(original,w,original.p,price,pressure);
  vector<int> p(N);iota(p.begin(),p.end(),0);
  do{
   int mask=0;
   for(int u:p){if(!arc[mask][u])break;mask|=1<<u;}
   if(mask+1!=(1<<N))continue;
   opt=max(opt,evaluate(original,w,p,price,pressure));
   count++;
  }while(next_permutation(p.begin(),p.end()));
  for(int z=0;z<5;z++){
   auto s=original;WindowPenalty v=w;
   double keep=randomBits.uni();
   testedOrder.clear();
   bool ok=paths.draw(s,v,randomBits,price,pressure,.003,net.n+1,keep,z*.71,1e6);
   assert(int(testedOrder.size())==N);
   int mask=0;
   for(int x:testedOrder){assert(arc[mask][x]);mask|=1<<x;}
   assert(mask+1==(1<<N));
   double predicted=evaluate(original,w,testedOrder,price,pressure);
   assert(abs(old-estimated)<1.e-10);
   assert(available>=-1e-10);
   assert(abs(predicted-(old+keep*(opt-old)-drawn+available))<1e-10);
   if(!z)assert(abs(predicted-opt)<1.e-10);
   bool newPath=testedOrder!=original.p;
   for(int j=0;j<net.n;j++)newPath&=!equal(testedOrder.begin(),testedOrder.end(),net.p[j]);
   comb+=newPath;
   if(ok){
    ++adopt;charged+=v.total>0;
    assert(s.p==testedOrder&&s.cost<=B);
    assert(s.F()-original.F()-(price-1)*(s.cost-original.cost)*INV_B+pressure*(w.total-v.total)+drawn>0);
   }else assert(s.p==original.p);
   assertState(s,v);
   if(!v.total){assert(validOrder(s.p));++legal;}
  }
 }
 printf("720 graphs, %lld charged starts, %lld enumerated paths, 3600 draws, %lld new paths. Adopted %lld, including %lld with soft charges, %lld legal final states.\n",started,count,comb,adopt,charged,legal);
}

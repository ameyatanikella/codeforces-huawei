// Score every substitution by rebuilding the entire route and computing the bill.
#define USE_DRIVER
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 int rows=0,full=0;
 for(int z=0;z<500;z++){
  State s=generateCase(4+randomBits.range(47),z,z%4==0);
  B=2*s.cost;INV_B=1./B;
  auto p=s.p;
  shuffle(p.begin(),p.end(),shuffler);
  s.init(p);
  invK=stepK=5;prepareIncoming();index47.init();
  for(int x=0;x<N;x++)rerank(s,x);
  double f=.001+38*min(.01,s.invQG),price=1.63;
  index47.refresh(s,f,price);
  for(int y=0;y<N;y++){
   vector<int> pool(index47.base[y],index47.base[y]+index47.nc[y]);
   int pin=min(index47.mix,index47.nc[y]);
   for(int x=0;x<N;x++)for(int t=0;t<min(10,PREFN[x]);t++)if((PREF[24*x+t]&65535)==y&&find(pool.begin(),pool.end(),x)==pool.end())pool.push_back(x);
   vector<pair<int,double>> key;
   for(int k=pin;k<int(pool.size());k++){
    int x=pool[k];assert(x!=y);
    if(s.pos[x]+1==s.pos[y])continue;
    auto a=p,b=p;
    a.erase(find(a.begin(),a.end(),x));a.insert(find(a.begin(),a.end(),y),x);
    b.erase(find(b.begin(),b.end(),y));b.insert(find(b.begin(),b.end(),x)+1,y);
    int i=find(a.begin(),a.end(),x)-a.begin(),j=find(b.begin(),b.end(),y)-b.begin();
    int u=max({0,lo[x]-i,i-hi[x]}),v=max({0,lo[y]-j,j-hi[y]});
    if(min(u,v)>8)continue;
    double fee=min((fullCost(a)-s.cost)*(price*INV_B)+u*(f*index47.gap),(fullCost(b)-s.cost)*(price*INV_B)+v*(f*index47.gap));
    double w=sv(x,y)*s.invQG-.002*rv(x,y)-alpha*res[x]-index47.cost*clamp(fee,-1.8*f,2.8*f);
    key.emplace_back(x,w);full+=2;
   }
   stable_sort(key.begin(),key.end(),[](auto a,auto b){return a.second>b.second;});
   assert(nr[y]==min(invK,pin+int(key.size())));
   for(int k=0;k<nr[y];k++)assert(invQ[y][k]==(k<pin?pool[k]:key[k-pin].first));
   rows++;
  }
 }
 printf("Explicit reinsertion matched %d predecessor lists with %d full cost checks.\n",rows,full);
}

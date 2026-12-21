static long long subsets=0,pairs=0,routes=0,usable=0,dearer=0,infeasible=0,unconstrained=0;
int main(){
 T_START=chrono::steady_clock::now();
 for(int round=0;round<330;round++){
  N=2+randomBits.range(8);
  auto s=generateCase(N,round,false);combineFee.init();
  ll exact[10][10],mark[10][10];for(auto&line:exact)fill_n(line,10,JointBill::huge);for(auto&line:mark)fill_n(line,10,JointBill::huge);
  ll base[10];
  for(int x=0;x<N;x++)for(int y=-1;y<N;y++)if(x!=y){
   ll best=JointBill::huge;
   for(int mask=0;mask<(1<<N);mask++){
    if((mask>>x&1)||(y>=0&&(mask>>y&1)))continue;
    int t=__builtin_popcount((unsigned)mask);
    if(t<lo[x]||t>hi[x])continue;
    if(y>=0&&(t+1<lo[y]||t+1>hi[y]))continue;
    if(y>=0&&(isAnc(x,y)||hi[y]<=lo[x]))continue;
    ll value=0;bool ok=true;
    for(int u:{x,y})if(u>=0){
     for(int w=0;w<N;w++)if(w!=x&&w!=y){
      if(mask>>w&1){
       if(isAnc(w,u)||hi[u]<=lo[w])ok=false;
       value+=O[w]*PIN[u];
      }else{
       if(isAnc(u,w)||hi[w]<=lo[u])ok=false;
       value+=O[u]*PIN[w];
      }
     }
    }
    if(y>=0)value+=O[x]*PIN[y]*2;
    ++subsets;if(ok)best=min(best,value);
   }
   auto b=combineFee.combine(x,y);
   assert(b.cost==best);++pairs;
   if(y<0){assert(b.cost==combineFee.minimum[x]&&b.cost!=JointBill::huge);base[x]=best;}
   else if(canBeAdj(x,y)){
    mark[x][y]=best;
    if(best==JointBill::huge){infeasible++;continue;}
    assert(b.start>=lo[x]&&b.start<=hi[x]&&b.start+1>=lo[y]&&b.start+1<=hi[y]);
    double m=combineFee.taxAt(x,y);
    assert(m+1.e-13>=tax[x][y]);
    ++usable;dearer+=m>tax[x][y]+1e-13;
   }
  }
  auto p=s.p;
  do{
   if(!validOrder(p))continue;
   ++routes;
   ll inc[10]={};
   for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){
    ll fee=O[p[i]]*PIN[p[j]];
    inc[p[i]]+=fee;inc[p[j]]+=fee;
   }
   for(int i=0;i<N;i++){
    int a=p[i];assert(inc[a]>=base[a]);
    if(i){
     int b=p[i-1];
     assert(canBeAdj(b,a));assert(mark[b][a]<=inc[b]+inc[a]);
     exact[b][a]=min(exact[b][a],inc[b]+inc[a]);
    }
   }
  }while(next_permutation(p.begin(),p.end()));
  if(round%12==0){
   for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j){
    assert(mark[i][j]==exact[i][j]);++unconstrained;
   }
  }
 }
 printf("Shared slot bounds checked %lld combinations, %lld subsets, %lld legal orders. Tight with no constraints %lld pairs. %lld/%lld eligible pairs stricter, %lld ruled out.\n",pairs,subsets,routes,unconstrained,dearer,usable,infeasible);
}

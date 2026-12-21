// For every attainable binary threshold compute the actual minimum and a
// lower bound from the final box-constrained dual. Ties need no ordering.
int main(){
 RNG rng(13015711);
 int all=0,trials=0,exact=0,tight=0,separated=0,verify=0;
 double sumgap=0,maxgap=0;
 for(int test=0;test<520;test++){
  int n=2+rng.range(9);N=n+1;
  related.count=0;related.bonus=(test%4)*.4;
  double x[32],degree[32]={},u[32],z[32];
  for(int i=1;i<=n;i++)x[i]=(rng.range(5201)-2600)/1900.;
  for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j&&rng.range(7)<2){
   double cap=rng.range(501)*.001;
   degree[i]+=cap;degree[j]+=cap;
   related.edges[related.count++]={i,j,cap,-99.};
  }
  for(int i=1;i<=n;i++)u[i]=x[i]-related.bonus*degree[i];
  for(int pass:{0,4,160}){
   related.rounds=pass;copy_n(x+1,n,z+1);related.relax(z);
   double predicted[32];copy_n(u+1,n,predicted+1);
   for(int k=0;k<related.count;k++){
    auto&e=related.edges[k];assert(abs(e.dual)<=e.cost+1.e-11);
    predicted[e.i]-=e.dual;predicted[e.j]+=e.dual;
   }
   for(int i=1;i<=n;i++)assert(abs(predicted[i]-z[i])<1.e-9);
   auto cut=[&](int mask,double t){
    double v=0;
    for(int i=1;i<=n;i++)if((mask>>(i-1))&1)v+=u[i]-t;
    for(int k=0;k<related.count;k++){
     auto&e=related.edges[k];
     if(((mask>>(e.i-1))^(mask>>(e.j-1)))&1)v+=e.cost;
    }
    return v;
   };
   double sorted[32];copy_n(z+1,n,sorted+1);sort(sorted+1,sorted+n+1);
   for(int m=1;m<n;m++){
    double t=(sorted[m]+sorted[m+1])*.5;
    int pick=0;double lower=0;
    for(int i=1;i<=n;i++)if(z[i]<t)pick|=1<<(i-1),lower+=z[i]-t;
    double best=1.e8,byCount=1.e8,got=cut(pick,t);
    int size=__builtin_popcount((unsigned)pick);
    for(int v=0;v<(1<<n);v++){
     ++all;double e=cut(v,t);best=min(best,e);
     if(__builtin_popcount((unsigned)v)==size)byCount=min(byCount,e);
    }
    assert(lower<=best+1e-9&&byCount>=best-1e-9&&got>=byCount-1.e-9);
    double sub=0;
    for(int k=0;k<related.count;k++){
     auto&e=related.edges[k];
     int d=((pick>>(e.i-1))&1)-((pick>>(e.j-1))&1);
     sub+=abs(d)*e.cost+d*e.dual;
    }
    assert(abs((got-lower)-sub)<1.e-9);
    ++verify;
    if(sorted[m+1]-sorted[m]<1.e-6)continue;
    if(pass==160){++separated;if(got-best<=1.e-8)++exact;}
    if(pass==4){
     ++trials;if(got-byCount<=1.e-8)++tight;
     maxgap=max(maxgap,got-byCount);sumgap+=got-byCount;
    }
   }
  }
 }
 printf("Cut bounds verified %d times over %d binary assignments. Distinct threshold optima %d/%d after 160 rounds. Four rounds attain %d/%d equal-size optima, mean regret %.9g, maximum %.9g.\n",verify,all,exact,separated,tight,trials,sumgap/trials,maxgap);
 assert(exact>=.98*separated&&trials);
}

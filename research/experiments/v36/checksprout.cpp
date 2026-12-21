#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();long all=0,legal=0,solved=0,parts=0;
 for(int t=0;t<460;t++){
  int n=2+randomBits.range(6);
  State saved=generateCase(n,t,t%3==1);
  auto&b=beam;b.sweepAll=1;b.cap=7;b.width=2048;b.weight0=1;b.noise=0;
  b.schedule=t%5;b.chunk=1+t%4;
  for(int p=0;p<2;p++){
   fill_n(b.brk,n,1);
   if(p)for(int i=0;i<n-1;i++)if(randomBits.range(5)<2)b.brk[i]=0;
   auto cur=saved;b.scan(cur,randomBits,0,n,randomBits.range(2),1.e4);
   auto q=saved.p;
   double best=0.;
   do{
    bool yes=true;
    for(int i=0;i<n-1;i++)if(!b.brk[i]){
     auto p=find(q.begin(),q.end(),i);if(p==q.end()-1||*(p+1)!=i+1)yes=false;
    }
    if(!yes||!validOrder(q))continue;
    legal++;best=max(best,tangent(saved,q));
   }while(next_permutation(q.begin(),q.end()));
   if(abs(b.priorFit-best)>1.e-9){
    cerr<<"Mismatch "<<t<<" "<<n<<" "<<b.priorFit<<" "<<best<<" units "<<b.units<<endl;return 2;
   }
   all++;solved+=best>1.e-9;parts+=b.units<n;
  }
 }
 cout<<all<<" tangent optima, "<<legal<<" feasible, "<<parts<<" with compound jobs and "<<solved<<" improving."<<endl;
}

#define USE_DRIVER
#define PACKED_FIELDS
#include "../v36/audit36.cpp"
#include "partition.inc"
int main(){
 T_START=chrono::steady_clock::now();
 long long legal=0,checked=0;
 for(int t=0;t<1400;++t){
  auto s=generateCase(2+randomBits.range(7),t,false);
  if(t%2)B=s.cost,INV_B=1./B;
  for(int a=0;a<N-1;a++){
   Partition p;p.search(s,a,8,128);
   double best=0;
   for(int k=a+1;k<N;k++){
    for(int m=1;m<(1<<(k-a));m+=2){
     auto z=s.p;
     stable_partition(z.begin()+a,z.begin()+k+1,[&](int v){return !(m>>(s.pos[v]-a)&1);});
     if(!validOrder(z)||fullCost(z)>B)continue;
     best=max(best,tangent(s,z));++legal;
    }
   }
   assert(abs(best-p.best)<1.e-9);++checked;
  }
 }
 printf("%lld starts, %lld legal alternatives matched.\n",checked,legal);
}

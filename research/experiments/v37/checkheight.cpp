#define main archiveMain
#include "dheight37.cpp"
#undef main
#include <cassert>
using B=Band;
int main(){
 long long total=0,orders=0,randoms=0,wide=0;
 RNG rand(940274);
 for(int n=1;n<=126;n++){
  vector<int>v(n);iota(v.begin(),v.end(),0);
  for(int it=0;it<500000;it++){
   B::Mask a=B::prefix(n);int area=0,distance=0,peak=0;
   int off=0;
   for(int k=0;k<n;k++){
    int c=(a&B::prefix(k+1)).count();
    int h=c-int(v[k]<=k);
    assert(a.has(v[k]));a.del(v[k]);
    int actual=0;
    for(int i=0;i<=k;i++)actual+=v[i]>k;
    assert(h==actual&&h==B::debt(a,k+1));
    area+=actual;distance+=abs(v[k]-k);peak=max(peak,actual);off=max(off,abs(v[k]-k));total++;
   }
   assert(!a&&area*2==distance);
   wide+=off>=32&&peak<=4;
   if(n<=9){orders++;if(!next_permutation(v.begin(),v.end()))break;}
   else{
    randoms++;
    if(it==1999)break;
    if(it%25==0)iota(v.begin(),v.end(),0);
    int a=rand.range(n),b=rand.range(n);swap(v[a],v[b]);
   }
  }
 }
 assert(wide>0);
 printf("Checked %lld cut heights on %lld small permutations and %lld larger paths, %lld with long moves and low height.\n",total,orders,randoms,wide);
}

#define main archived
#include "determinant37.cpp"
#undef main
#include <cassert>
static Band groupBeam;
int main(){
 RNG r(421735);
 auto &op=groupBeam.groups;
 int enumerated=0,changes=0,clipped=0;
 for(int step=0;step<1500;step++){
  int n=2+r.range(10),w=1+r.range(n-1),kinds=1+r.range(n);
  op.strength=(r.range(6)+1)/2.;
  op.amplitude=step%7==0?0.:r.uni()*.26;
  op.init(126.);
  int count[411]={},raw[16],bin[16];
  for(int i=0;i<n;i++){
   raw[i]=bin[i]=step%8==0?248+r.range(8):r.range(65);
   op.cls[i]=r.range(kinds);count[raw[i]]++;
  }
  op.modify(bin,n,count);
  assert(accumulate(count,count+411,0)==n);
  int cap=w,m=410;
  while(m>0&&cap>count[m])cap-=count[m--];
  int selected=0;
  vector<pair<double,int>> order;
  for(int i=0;i<n;i++){
   if(bin[i]>m||(bin[i]==m&&--cap>=0))selected|=1<<i;
   if(bin[i]>=256)clipped++;
   int rank=0;
   for(int j=0;j<n;j++)rank+=op.cls[j]==op.cls[i]&&make_pair(raw[j],-j)>make_pair(raw[i],-i);
   order.emplace_back(raw[i]+op.amplitude*126*log1p(op.strength/(1+rank*op.strength)),i);
  }
  sort(order.rbegin(),order.rend());int continuous=0;
  for(int i=0;i<w;i++)continuous|=1<<order[i].second;
  int best=-1,chosen=-1,greedy=-1;double target=-1,dChosen=-1;
  for(int z=1;z<(1<<n);z++)if(__builtin_popcount((unsigned)z)==w){
   int seen[16]={},v[16],nsel=0,cost=0,sum=0;
   for(int i=0;i<n;i++)if(z>>i&1){
    cost+=raw[i]+op.bonus[seen[op.cls[i]]++];sum+=raw[i];v[nsel++]=i;
   }
   double a[16][16]={},det=1;
   for(int i=0;i<w;i++)for(int j=0;j<w;j++)a[i][j]=(i==j)+op.strength*(op.cls[v[i]]==op.cls[v[j]]);
   for(int i=0;i<w;i++){
    double pivot=a[i][i];assert(pivot>0);det*=pivot;
    for(int j=i+1;j<w;j++)for(int l=i+1;l<w;l++)a[j][l]-=a[j][i]*a[i][l]/pivot;
   }
   double prod=1.;for(int q:seen)prod*=1.+op.strength*q;
   assert(abs(prod-det)<1.e-8*prod);
   double obj=sum+op.amplitude*126*log(det);
   best=max(best,cost);target=max(target,obj);greedy=max(greedy,sum);
   if(z==selected)chosen=cost;
   if(z==continuous)dChosen=obj;
   enumerated++;
  }
  assert(chosen==best&&abs(dChosen-target)<1.e-8);
  for(int i=0;i<n;i++)if(selected>>i&1)greedy-=raw[i];
  changes+=greedy>0;
 }
 assert(changes&&clipped);
 printf("Verified 1500 grouped beam selections across %d subsets, %d traded raw score for diversity, %d adjusted bins above 255.\n",enumerated,changes,clipped);
}

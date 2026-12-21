// Exhaustive reference for order-ideal generation by deleting flexible agents.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
static vector<int> pred[505],succ[505];
#include "projection.inc"
static mt19937 gen(43703214);
static long long trials,valid,covered,wins,spurious,orders,timed;
static int16_t out[128][505];
void verify(vector<int16_t> row,int l,int end,int free){
 int n=row.size();
 int where[505],chosen[8],d=0;
 for(int k=0;k<n;k++){
  where[row[k]]=k;
  if(free>>k&1)chosen[d++]=k;
 }
 assert(d<=7);
 shelves(row.data(),out,l,end,chosen,d);
 int lo[505],hi[505],needs[505]={},reward[12][12];
 for(int u=0;u<n;u++){
  lo[u]=where[u]-gen()%(where[u]+1);
  hi[u]=where[u]+gen()%(n-where[u]);
  for(int v:pred[u])needs[u]|=1<<v;
  for(int v=0;v<n;v++)reward[u][v]=gen()%100000;
 }
 int nmask=1<<n;
 vector<bool> found(nmask),possible(nmask);
 found[0]=possible[0]=true;
 for(int b=0;b<(1<<d);b++){
  int mask=0,front=l;
  for(int k=0;k<n;k++){
   int v=(l<=k&&k<end)?out[b][k]:row[k];
   assert(v>=0&&v<n&&!(mask>>v&1)&&!(needs[v]&~mask));
   if(k>=l&&k<end&&!(free>>where[v]&1)){
    while(free>>front&1)front++;
    assert(v==row[front++]);
   }
   found[mask|=1<<v]=true;
  }
 }
 auto path=row;
 sort(path.begin()+l,path.begin()+end);
 int best=-1,legal=0;
 do{
  orders++;
  int mask=0,front=l,value=0;bool ok=true,windows=true;
  for(int k=0;k<n;k++){
   int v=path[k];
   if(needs[v]&~mask){ok=false;break;}
   if(l<=k&&k<end&&!(free>>where[v]&1)){
    while(free>>front&1)front++;
    if(v!=row[front++]){ok=false;break;}
   }
   windows&=lo[v]<=k&&k<=hi[v];
   if(k)value+=reward[path[k-1]][v];
   mask|=1<<v;
  }
  if(ok){
   mask=0;valid++;legal++;
   if(windows)best=max(best,value),timed++;
   for(int v:path)possible[mask|=1<<v]=true;
  }
 }while(next_permutation(path.begin()+l,path.begin()+end));
 assert(legal>0&&best>=0);
 for(int i=0;i<nmask;i++){
  if(possible[i]){covered++;assert(found[i]);}
  else if(found[i])spurious++;
 }
 // Deliberately compare with a stand-alone recurrence over all full bitsets.
 vector<int> f(nmask*n,-1);
 for(int u=0;u<n;u++)if(found[1<<u]&&lo[u]==0)f[(1<<u)*n+u]=0;
 for(int mask=1;mask<nmask;mask++)if(found[mask]){
  int k=__builtin_popcount(unsigned(mask));
  for(int u=0;u<n;u++)if(f[mask*n+u]>=0)for(int v=0;v<n;v++){
   int next=mask|(1<<v);
   if(next==mask||!found[next]||lo[v]>k||hi[v]<k)continue;
   assert(!(needs[v]&~mask));
   int &x=f[next*n+v];x=max(x,f[mask*n+u]+reward[u][v]);
  }
 }
 int ans=*max_element(f.end()-n,f.end());
 assert(ans==best);
 int old=0;for(int j=1;j<n;j++)old+=reward[row[j-1]][row[j]];
 wins+=ans>old;trials++;
}
void dag(const vector<int16_t>&row,unsigned edges,int chance){
 int n=row.size(),h=0;
 for(int i=0;i<n;i++)pred[i].clear(),succ[i].clear();
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++,h++){
  if((chance<0?bool(edges>>h&1):int(gen()%100)<chance)){
   int a=row[i],b=row[j];pred[b].push_back(a);succ[a].push_back(b);
  }
 }
}
int main(){
 for(int n=1;n<=5;n++){
  vector<int16_t> r(n);iota(r.begin(),r.end(),0);
  for(unsigned g=0;g<1u<<(n*(n-1)/2);g++){
   shuffle(r.begin(),r.end(),gen);dag(r,g,-1);
   for(int mask=0;mask<(1<<n);mask++)verify(r,0,n,mask);
  }
 }
 for(int n=6;n<=11;n++){
  vector<int16_t> r(n);iota(r.begin(),r.end(),0);
  for(int q=0;q<200;q++){
   shuffle(r.begin(),r.end(),gen);dag(r,0,gen()%54);
   int sz=1+gen()%min(n,8),l=gen()%(1+n-sz);
   int mask=(gen()%((1<<sz)-1))<<l;
   verify(r,l,l+sz,mask);
  }
 }
 assert(!spurious);
 printf("checks %lld permutations %lld permitted %lld permittedWithWindows %lld prefixSets %lld falseSets %lld wins %lld\n",trials,orders,valid,timed,covered,spurious,wins);
}

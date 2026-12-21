#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
int lo[505],hi[505];
#include "gaps.inc"
#include "gaps_exact.inc"
static mt19937 rng(801908);
static int valid=0,starts=0,permutations=0;
static long long known=0,changes=0;
static void run(int n,bool tiny){
 int16_t original[505],p[505];
 int pos[505];
 iota(original,original+n,0);
 shuffle(original,original+n,rng);
 for(int k=0;k<n;k++){
  lo[k]=rng()%(1+k);
  hi[k]=k+rng()%(n-k);
  pos[original[k]]=k;
 }
 vector<pair<int,int>> arcs;
 for(int j=1;j<n;j++){
  for(int t=0;t<4;t++){
   int i=rng()%j;
   if(pos[i]<pos[j]&&rng()%5<2){
    arcs.emplace_back(i,j);lo[j]=max(lo[j],lo[i]+1);
   }
  }
 }
 for(int j=arcs.size();--j>=0;){
  auto [u,v]=arcs[j];hi[u]=min(hi[u],hi[v]-1);
 }
 auto test=[&](bool require){
  int rank[505]={},left=0;
  bool old[505]={},now[505]={};
  for(int k=0;k<n;k++){
   assert(!now[p[k]]);now[p[k]]=true;
   rank[p[k]]=k;old[original[k]]=true;
   bool blocked=false;
   for(int v=0;v<n;v++){
    if(old[v]&&lo[v]>k)blocked=true;
    if(!old[v]&&hi[v]<=k)blocked=true;
   }
   bool different=!equal(old,old+n,now);
   known+=!blocked;changes+=different;
   if(!blocked)assert(!different);
   left+=k<lo[p[k]]||k>hi[p[k]];
  }
  if(require)assert(!left);
  if(!left)valid++;
  for(auto [i,j]:arcs)assert(rank[i]<rank[j]);
  permutations++;
 };
 for(int type=-1;type<5;type++){
  copy_n(original,n,p);
  if(type<2)projectTimes(p,n,type);
  else if(type==2)for(int steps=0;steps<3;steps++)projectTimes(p,n,1);
  else bridgeTimes(p,n,type-3);
  test(false);
 }
 if(tiny)for(int side=0;side<2;side++){
  // The known identity order is feasible for the entire interval.
  copy_n(original,n,p);assert(repairBox(p,0,n,side));
  for(int j=0;j<n;j++)pos[p[j]]=j;
  for(int j=0;j<n;j++)assert(pos[j]>=lo[j]&&pos[j]<=hi[j]);
  for(auto [i,j]:arcs)assert(pos[i]<pos[j]);
  int l=rng()%n,h=l+1+rng()%(n-l),width=h-l;
  vector<int> pred(n);
  for(int j=0;j<n;j++)pos[original[j]]=j;
  for(auto [u,v]:arcs)if(pos[u]>=l&&pos[u]<h)pred[v]|=1<<(pos[u]-l);
  vector<bool>possible(1<<width);possible[0]=true;
  for(int mask=0;mask<(1<<width)-1;mask++)if(possible[mask]){
   int at=l+__builtin_popcount(mask);
   for(int j=0;j<width;j++){
    int v=original[j+l];
    if((mask>>j&1)||lo[v]>at||hi[v]<at||(pred[v]&~mask))continue;
    possible[mask|1<<j]=true;
   }
  }
  copy_n(original,n,p);
  bool solved=repairBox(p,l,h,side);
  assert(solved==possible.back());
  starts++;
 }
}
int main(){
 int16_t example[]={2,3,0,1},answer[]={3,2,0,1};
 fill_n(hi,4,3);lo[2]=1;
 projectTimes(example,4,1);
 assert(equal(example,example+4,answer));
 for(int i=0;i<30000;i++)run(2+rng()%10,true);
 for(int i=0;i<80;i++)run(480+rng()%21,false);
 printf("verified %d repairs, %lld unchanged usable prefixes, %lld changed blocked cuts, %d legal orders, %d exact interval comparisons.\n",permutations,known,changes,valid,starts);
}

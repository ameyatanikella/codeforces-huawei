// For each reference improvement, test whether *every* restriction of
// each of its prefixes occurs in one projection of a saved row.
#include <algorithm>
#include <cassert>
#include <array>
#include <iostream>
#include <fstream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using Row=array<short,505>;
struct Target {int l,r; double g; Row piece;};
int main(int argc,char**argv){
 assert(argc==3);
 ifstream initial(argv[1]),f(argv[2],ios::binary);
 int v,n=0,order[505],num=0;
 while(initial>>v){assert(v>0&&v<=500);order[v-1]=n++;}
 f.read((char*)&num,4);
 assert(n>1&&num>0&&num<=3840);
 vector<Row> rows(num+1);
 f.read((char*)rows.data(),num*sizeof(Row));
 assert(f);
 for(int t=0;t<num;t++){
  bool used[505]={};
  for(int k=0;k<n;k++){
   int u=rows[t][k];assert(u>=0&&u<n&&!used[u]);used[u]=true;rows[t][k]=order[u];
  }
 }
 iota(rows[num].begin(),rows[num].end(),0);
 int L,R;double g;
 vector<Target> samples;
 while(cin>>L>>R>>g){
  Row q; iota(q.begin(),q.end(),0);
  for(int k=L;k<R;k++){cin>>q[k];assert(L<=q[k]&&q[k]<R);}
  samples.push_back({L,R,g,q});
 }
 for(int groups:{1,2,4,8,16,32,64})for(int mode=0;mode<(groups==1?1:3);mode++){
  vector<int> color(n);
  for(int i=0;i<n;i++)color[i]=mode==1?i*groups/n:i%groups;
  if(mode==2){mt19937 r(83832043+groups*381+n);shuffle(color.begin(),color.end(),r);}
  vector<Row> rank(rows.size());
  for(int a=0;a<=num;a++){
   short ct[64]={};
   for(int k=0;k<n;k++){
    int u=rows[a][k];rank[a][u]=++ct[color[u]];
   }
  }
  // At a fixed rank a group matches a prefix exactly if its last
  // occupied index is equal to the occupied count in that group.
  for(int id=0;id<int(samples.size());id++){
   auto&t=samples[id];short ct[64]={},need[505]={};
   for(int i=0;i<t.r;i++)need[i]=++ct[color[t.piece[i]]];
   int ok[505]={};
   for(int z=num;z>=0;z--){
    auto&p=rank[z];short hi[64]={};
    for(int i=0;i<t.l;i++){
     short &h=hi[color[i]];h=max(h,p[i]);
    }
    for(int i=t.l;i<t.r;i++){
     int v=t.piece[i];short&h=hi[color[v]]; h=max(h,p[v]);
     if(h==need[i])ok[i]++;
    }
   }
   bool fit[64];fill_n(fit,64,true);
   int wrong=0,slots=0,failed=0,streak=0,largest=0,rare=0;
   for(int i=t.l;i<t.r;i++){
    int c=color[t.piece[i]];
    wrong-=!fit[c];fit[c]=(ok[i]!=0);wrong+=!fit[c];failed+=!ok[i];rare+=ok[i]<=3;
    if(wrong)++slots,++streak;else streak=0;
    largest=max(largest,streak);
   }
   assert(!wrong);
   cout<<id<<" "<<groups<<" "<<mode<<" "<<slots<<" "<<failed<<" "<<largest<<" "<<rare<<"\n";
  }
 }
}

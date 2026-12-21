#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
using U64=uint64_t;
constexpr int M=2048,H=8192;
short trace[M+1][505];
struct Cell{ U64 key;int label,stamp,last;};
Cell row[H];
struct Record{long long count,motion,fresh,back,lost,join,branch,hits,early,first;};
Record out[11];
int main(int argc,char**argv){
 // Input files contain only orders sampled during one trace.
 if(argc!=4)return 1;
 int n=atoi(argv[1]),m=0;
 ifstream in(argv[2],ios::binary);
 in.read((char*)&m,4);if(!in||m<=0||m>M)return 2;
 in.read((char*)trace,(m+1)*sizeof(trace[0]));if(!in)return 2;
 ifstream order(argv[3]);vector<int>best(n);for(auto&x:best)if(!(order>>x))return 3;else --x;
 U64 keys[505],acc[M+1]={},last=0,seq=36464837;
 for(int u=0;u<n;u++){seq^=seq<<13;seq^=seq>>7;seq^=seq<<17;keys[u]=seq;}
 for(int i=0;i<n;i++){
  U64 prev=0;int stamp=i+1;
  last^=keys[best[i]];
  int initial=-1;
  for(int j=0;j<m;j++){
   int v=trace[j][i];U64 x=acc[j]^=keys[v];
   int k=j*10/m;
   int b=(x*0x9e3779b97f4a7c15ULL)>>(64-13);
   while(row[b].stamp==stamp&&row[b].key!=x)b=(b+1)&(H-1);
   auto&q=row[b];bool fresh=q.stamp!=stamp,same=(j&&prev==x);
   auto&t=out[k];
   t.count++;
   t.motion+=!same;
   t.fresh+=fresh;
   t.back+=!same&&!fresh;
   t.join+=x==last;
   t.branch+=!fresh&&v!=q.label;
   t.hits+=v==best[i];
   t.lost+=!fresh&&j-q.last>10;
   if(x==last&&initial==-1){initial=j;t.first++;}
   if(fresh){q={x,v,stamp,j};}
   else q.label=v,q.last=j;
   prev=x;
  }
  if(initial==-1)out[10].first++;
  if(initial>=0&&trace[m][i]!=best[i])out[initial*10/m].early++;
 }
 for(auto&t:out)cout<<t.count<<' '<<t.motion<<' '<<t.fresh<<' '<<t.back<<' '<<t.lost<<' '<<t.join<<' '<<t.branch<<' '<<t.hits<<' '<<t.early<<' '<<t.first<<'\n';
}

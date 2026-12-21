// One input per process. Jobs 0..n-1, dummy endpoint n.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <array>
#include <queue>
#include <limits>
#include <ctime>
#include <cassert>
using namespace std;
using I=long long;
using U=uint64_t;
using V=vector<int>;
constexpr int M=505;
int n,low[M],high[M],len[M],pin[M];
I fixedBill,budget;
double Q,den,inv;
int gain[M][M],risk[M][M];
V pred[M],succ[M],winner;
double record=-1e12;
int integer(const char* key,int def){auto p=getenv(key);return p?atoi(p):def;}
double realvar(const char* key,double def){auto p=getenv(key);return p?atof(p):def;}
auto beginTime=chrono::steady_clock::now();
double sec(){return chrono::duration<double>(chrono::steady_clock::now()-beginTime).count();}
struct Dice{
 U z=0x9e3779b97f4a7c15ull;
 U next(){z^=z<<13;z^=z>>7;return z^=z<<17;}
 int operator()(int n){return ((next()>>32)*n)>>32;}
 double u(){return (next()>>11)*0x1p-53;}
} dice;
static char input[1<<24];
int cursor;
I number(bool milli=false){
 while(input[cursor]<=32)++cursor;
 I x=0;
 while(input[cursor]>='0')x=10*x+input[cursor++]-'0';
 int places=milli?3:0;
 if(input[cursor]=='.'){
  ++cursor;
  while(input[cursor]>='0'){if(places>0){x=10*x+input[cursor]-'0';--places;}++cursor;}
 }
 while(places-->0)x*=10;
 return x;
}
void readAll(){
 size_t got=fread(input,1,sizeof(input)-1,stdin);
 if(!got)exit(2);
 n=number();I init=number();budget=number();inv=1./budget;
 for(int i=0;i<n;i++){Q+=.001*number(true);len[i]=number();pin[i]=number();fixedBill+=init*pin[i]+number()*len[i];}
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)gain[i][j]=number(true);
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)risk[i][j]=number(true);
 int m=number();
 while(m--){int a=number()-1,b=number()-1;pred[b].push_back(a);succ[a].push_back(b);}
 for(int i=0;i<n;i++)low[i]=number()-1,high[i]=number()-1;
 den=Q+100.*(n-1);
 dice.z^=integer("ROUTE_RNG",12345)*0x9e0376ac551UL;
}
double objective(const V&p,bool check=true){
 if(int(p.size())!=n)return -1e15;
 I tok=0,b=fixedBill;
 int g=0,e=0,u=n;
 bool done[M]={};
 for(int k=0;k<n;k++){
  int j=p[k];
  if(check){
   if((unsigned)j>=(unsigned)n||done[j]||k<low[j]||k>high[j])return -1e15;
   for(int h:pred[j])if(!done[h])return -1e15;
   done[j]=true;
  }
  b+=tok*pin[j];tok+=len[j];
  g+=gain[u][j];e+=risk[u][j];u=j;
 }
 return b>budget&&check?-1e15:log(max(Q+.001*g,1.e-30))-b*inv-.000002*e;
}
double points(double v){return exp(v)*100/den;}
bool offer(const V&p){
 double x=objective(p);
 if(x>record+1.e-13){record=x;winner=p;return true;}
 return false;
}
void finish(){
 if(winner.empty())exit(3);
 for(int j=0;j<n;j++)printf("%d%c",winner[j]+1,j+1==n?'\n':' ');
}

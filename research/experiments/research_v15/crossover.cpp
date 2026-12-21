// Exhaust all cycle assignments in the union of two permutations.
// mode 0 uses a dummy to close the path. Mode 1 uses position assignments.
#include <algorithm>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <string>
using namespace std;
using V=vector<int>;
int n;
long long L,B;
double Q;
V pin,po,o,lo,hi;
vector<pair<int,int>> edge;
vector<double> g,r;
double points(const V&p){
 V pos(n); double gain=Q,risk=0; long long c=0,l=L;
 for(int i=0;i<n;i++){
  int v=p[i];if(i<lo[v]||i>hi[v])return -1;
  pos[v]=i;c+=l*pin[v]+(long long)o[v]*po[v];l+=o[v];
  if(i){int e=p[i-1]*n+v; gain+=g[e];risk+=r[e];}
 }
 for(auto [x,y]:edge)if(pos[x]>=pos[y])return -1;
 if(c>B)return -1;
 return 100*gain/(Q+100*(n-1))*exp(-double(c)/B-.002*risk);
}
V adj(const V&p){ V a(n+1);int last=n; for(auto v:p){a[last]=v;last=v;}a[last]=n;return a; }
void cross(const string&id,int s,int t,const V&x,const V&y,bool slot){
 V a=slot?x:adj(x),b=slot?y:adj(y),inv(a.size()),seen(a.size()),perm=a,p(n);
 for(int i=0;i<int(a.size());i++) inv[a[i]]=i;
 vector<V> cycles;
 for(int i=0;i<int(a.size());i++) if(!seen[i]&&a[i]!=b[i]){
  V c;
  for(int j=i;!seen[j];j=inv[b[j]]){seen[j]=1;c.push_back(j);}
  cycles.push_back(c);
 }
 long long full=0,ok=0,better=0,total=0;
 double base=max(points(x),points(y)),best=base;
 auto visit=[&](auto &self,int k)->void{
  if(k<int(cycles.size())){
   for(auto j:cycles[k])perm[j]=a[j];
   self(self,k+1);
   for(auto j:cycles[k])perm[j]=b[j];
   self(self,k+1);return;
  }
  total++;
  if(slot)p=perm;
  else{
   int j=n;for(int i=0;i<n;i++){j=perm[j];if(j==n)return;p[i]=j;}
  }
  full++;
  double sc=points(p);
  if(sc>=0)ok++;
  if(sc>base+1e-9)better++;
  best=max(best,sc);
 };
 visit(visit,0);
 int overlap=0;
 for(int i=0;i<int(a.size());i++)overlap+=a[i]==b[i];
 cout<<id<<','<<s<<','<<t<<','<<(slot?"slot":"edge")<<','<<overlap<<','<<a.size()<<','<<cycles.size()<<','<<total<<','<<full<<','<<ok<<','<<better<<','<<setprecision(14)<<base<<','<<best<<'\n';
}
int main(int argc,char**argv){
 if(argc!=2)return 2;
 string id=argv[1];
 cin>>n>>L>>B;
 for(auto v:{&pin,&po,&o,&lo,&hi})v->resize(n);
 for(int i=0;i<n;i++){double q;cin>>q>>o[i]>>pin[i]>>po[i];Q+=q;}
 for(auto v:{&g,&r}){v->resize(n*n);for(auto &z:*v)cin>>z;}
 int m;cin>>m; while(m--){int a,b;cin>>a>>b;edge.push_back({a-1,b-1});}
 for(int i=0;i<n;i++){cin>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 if(!cin)return 2;
 V p[4];
 for(int s=0;s<4;s++){
  ifstream f("solutions/"+id+"_"+to_string(s+201));
  p[s].resize(n); for(auto &x:p[s]){f>>x;--x;}
  if(!f||points(p[s])<=0)return 3;
  for(int t=0;t<s;t++)for(bool slot:{false,true})cross(id,201+t,201+s,p[t],p[s],slot);
 }
}

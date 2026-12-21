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
// One foreign successor edge. The two parental matchings decompose into
// alternating cycles. Exactly one cycle can be split, along a proper run.
// Other cycles can switch sides only as a whole. While walking from the
// dummy, commit each intact cycle on first use. Prune repeated vertices,
// violated position windows and premature returns to the dummy.
struct One {
 int id[501],choice[501],next[501],u[501],v[501],seen[501]={};
 V path;
 long long total=0,distinct=0,windowOK=0,valid=0,beats=0;
 double base,best;
 void visit(int x,int i){
  if(i==n){
   // The partial function already extends to a bijection, and the only
   // unvisited target is the dummy, so the final return is forced.
   windowOK++;
   double s=points(path);
   if(s>=0)valid++;
   if(s>base+1.e-9)beats++;
   best=max(best,s);return;
  }
  int c=id[x];
  if(c<0||choice[c]>=0){
   int y=c<0?next[x]:choice[c]?v[x]:u[x];
   if(y==n||seen[y]||i<lo[y]||i>hi[y])return;
   seen[y]=1;path[i]=y;visit(y,i+1);seen[y]=0;
  }else{
   for(int z=0;z<2;z++){
    int y=z?v[x]:u[x];
    if(y==n||seen[y]||i<lo[y]||i>hi[y])continue;
    choice[c]=z;
    seen[y]=1;path[i]=y;visit(y,i+1);seen[y]=0;
    choice[c]=-1;
   }
  }
 }
 void solve(const V&a,const V&b,const vector<V>&cycles,double ref){
  base=best=ref;path.resize(n);
  for(int j=0;j<=n;j++){u[j]=next[j]=a[j];v[j]=b[j];choice[j]=id[j]=-1;}
  for(int j=0;j<int(cycles.size());j++)for(int x:cycles[j])id[x]=j;
  for(int j=0;j<int(cycles.size());j++){
   const V &c=cycles[j];int m=int(c.size());
   if(m<3)continue;
   for(int x:c)id[x]=-1;
   for(int s=0;s<m;s++){
     int first=c[s];
     for(int d=1;d<m-1;d++){
       int last=c[(s+d)%m];
       next[c[(s+d-1)%m]]=b[c[(s+d-1)%m]];
       next[last]=a[first];
       distinct++;total+=1LL<<(cycles.size()-1);
       visit(n,0);
     }
     for(int x:c)next[x]=a[x];
   }
   for(int x:c)id[x]=j;
  }
 }
};

void cross(const string&id,int s,int t,const V&x,const V&y,bool slot){
 V a=slot?x:adj(x),b=slot?y:adj(y),inv(a.size()),seen(a.size()),perm=a,p(n);
 for(int i=0;i<int(a.size());i++) inv[a[i]]=i;
 vector<V> cycles;
 for(int i=0;i<int(a.size());i++) if(!seen[i]&&a[i]!=b[i]){
  V c;
  for(int j=i;!seen[j];j=inv[b[j]]){seen[j]=1;c.push_back(j);}
  cycles.push_back(c);
 }
 One audit;
 audit.solve(a,b,cycles,max(points(x),points(y)));
 cout<<id<<','<<s<<','<<t<<','<<audit.total<<','<<audit.distinct<<','<<audit.windowOK<<','<<audit.valid<<','<<audit.beats<<','<<setprecision(14)<<audit.base<<','<<audit.best<<'\n';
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
  for(int t=0;t<s;t++)for(bool slot:{false})cross(id,201+t,201+s,p[t],p[s],slot);
 }
}

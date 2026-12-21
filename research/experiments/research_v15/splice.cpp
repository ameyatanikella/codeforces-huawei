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
// For a directed assignment cover, change exactly two outgoing rows by
// interchanging their heads. Only covers with two cycles can then be tours.
// With the dummy removed, each such reconnection inserts a cyclic rotation of
// the secondary ring into the primary path. Window screening below is exact.
struct Audit{
 long long covers=0, cuts=0, windows=0, legal=0, wins=0;
 double high=0;
 void patch(const V&perm,double base){
   int seen[501]={},x=n;
   V a,b;
   while((x=perm[x])!=n){a.push_back(x);seen[x]=1;}
   int m=int(a.size()),k=n-m;
   if(!k)return;
   int h=0;while(seen[h])h++;
   x=h;do{b.push_back(x);x=perm[x];}while(x!=h);
   if(int(b.size())!=k)return;
   ++covers;cuts+=(m+1)*k;
   // At cut i, a[t] ends at t if t<i, otherwise at t+k.
   int lower=0,upper=m;
   for(int t=0;t<m;t++){
     int y=a[t];
     if(t<lo[y]||t>hi[y])upper=min(upper,t);
     if(t+k<lo[y]||t+k>hi[y])lower=max(lower,t+1);
   }
   if(lower>upper)return;
   // Every vertex in the rotated ring must hit its window at i+offset.
   V q(n);
   for(int z=0;z<k;z++){
     int left=lower,right=upper;
     for(int j=0;j<k && left<=right;j++){
       int y=b[(z+j)%k];
       left=max(left,lo[y]-j);right=min(right,hi[y]-j);
     }
     for(int i=left;i<=right;i++){
       ++windows;
       copy_n(a.begin(),i,q.begin());
       copy(b.begin()+z,b.end(),q.begin()+i);
       copy_n(b.begin(),z,q.begin()+i+k-z);
       copy(a.begin()+i,a.end(),q.begin()+i+k);
       double sc=points(q);
       if(sc>=0)++legal;
       if(sc>base+1e-9)++wins;
       high=max(high,sc);
     }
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
 Audit audit;long long full=0,ok=0,better=0,total=0;
 double base=max(points(x),points(y)),best=base;
 auto visit=[&](auto &self,int k)->void{
  if(k<int(cycles.size())){
   for(auto j:cycles[k])perm[j]=a[j];
   self(self,k+1);
   for(auto j:cycles[k])perm[j]=b[j];
   self(self,k+1);return;
  }
  total++;audit.patch(perm,base);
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
 cout<<id<<','<<s<<','<<t<<','<<(slot?"slot":"edge")<<','<<overlap<<','<<a.size()<<','<<cycles.size()<<','<<total<<','<<full<<','<<ok<<','<<better<<','<<setprecision(14)<<base<<','<<best<<','<<audit.covers<<','<<audit.cuts<<','<<audit.windows<<','<<audit.legal<<','<<audit.wins<<','<<max(best,audit.high)<<'\n';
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

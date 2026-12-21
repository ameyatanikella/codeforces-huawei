// Conditional probability of arcs in independent terminal orders.
// Each training pair comes from the synthetic instance on which the
// sampled walk ran. No observations from the judge are used.
#include <algorithm>
#include <cmath>
#include <vector>
#include <iostream>
#include <array>
#include <numeric>
#include <string>
#include <fstream>
#include <cstdio>
#include <cassert>
using namespace std;
static constexpr int K=24;
struct Feature{int u,v,rank;float x[K];};
struct Group{int begin,end;double total;};
struct Pair{Feature f;float y;};
struct Data{
 vector<Group> groups;
 vector<Pair> arcs;
 int cases=0,n=0,missing=0;
 double mass=0,covered=0,first=0;
 void add(string file,string targets){
  ifstream ref(targets),in(file,ios::binary);
  assert(in&&ref);
  int N,nf;in.read((char*)&N,4);in.read((char*)&nf,4);
  assert(in&&N>1&&N<=500&&nf>4);
  vector<vector<int>>freq(N,vector<int>(N,0));
  int q;ref>>q;assert(q>=40);
  for(int k=0;k<q;k++){
   vector<int> seen(N);int prev=-1;
   for(int i=0;i<N;i++){
    int v=-1;ref>>v;--v;assert(ref&&v>=0&&v<N&&!seen[v]++);
    if(prev>=0)freq[prev][v]++;
    prev=v;
   }
  }
  int g=arcs.size();Feature a;
  while(in.read((char*)&a,sizeof a)){
   assert(0<=a.u&&a.u<N&&0<=a.v&&a.v<N&&a.u!=a.v);
   for(float r:a.x)assert(isfinite(r));
   auto& cnt=freq[a.u][a.v];assert(cnt>=0);
   double y=cnt/double(q);
   covered+=y;
   if(a.x[10])first+=y;
   arcs.push_back({a,float(y)});cnt=-1;
  }
  for(int u=0;u<N;u++){
   int from=g;
   double left=0;
   while(g<int(arcs.size())&&arcs[g].f.u==u){
    if(!arcs[g].f.x[10])left+=arcs[g].y;
    ++g;
   }
   for(int k:freq[u])if(k>=0)left+=k/double(q);
   if(g>from)groups.push_back({from,g,left});else missing++;
  }
  assert(g==int(arcs.size()));n+=N;cases++;mass+=N-1;
 }
};
using Coeff=array<double,K>;
double dot(const Feature&a,const Coeff&w){
 double v=0;for(int i=0;i<K;i++)v+=w[i]*a.x[i];return v;
}
double logistic(double z){return 1./(1.+exp(-z));}
Coeff fit(const vector<const Data*>&data,int type){
 vector<int> ids;
 for(int j=0;j<K;j++){
  if(type==1&&(j>=11))continue;
  if(type==2&&(j>15&&j!=19))continue;
  if(type==3&&j!=0&&j!=2&&j!=4&&j!=9&&j!=10&&j!=11&&j!=12&&j!=15&&j!=17&&j!=19)continue;
  ids.push_back(j);
 }
 Coeff w{};w[0]=-3.8;
 int n=ids.size();
 for(int it=0;it<17;it++){
  double mat[K][K+1]={};double energy=0;
  for(auto p:data)for(const Pair&r:p->arcs){
   auto&f=r.f;
   double z=dot(f,w),prob=logistic(z);
   energy+=log1p(exp(-abs(z)))+max(0.,z)-r.y*z;
   double h=prob*(1.-prob)+1.e-9,err=r.y-prob,x[K];
   for(int i=0;i<n;i++)x[i]=f.x[ids[i]];
   for(int i=0;i<n;i++){
    mat[i][n]+=x[i]*err;
    double c=x[i]*h;
    for(int j=0;j<=i;j++)mat[i][j]+=c*x[j];
   }
  }
  for(int i=0;i<n;i++){
   double l=(i==0?.01:5.)*data.size();
   mat[i][i]+=l;mat[i][n]-=l*w[ids[i]];
   for(int j=0;j<i;j++)mat[j][i]=mat[i][j];
  }
  for(int i=0;i<n;i++){
   assert(mat[i][i]>1.e-8);
   double s=1./mat[i][i];for(int j=i;j<=n;j++)mat[i][j]*=s;
   for(int l=0;l<n;l++)if(l!=i){
    double c=mat[l][i];
    for(int j=i;j<=n;j++)mat[l][j]-=c*mat[i][j];
   }
  }
  double norm=0;for(int i=0;i<n;i++)norm=max(norm,abs(mat[i][n]));
  for(int i=0;i<n;i++)w[ids[i]]+=min(1.,1.8/max(1.e-12,norm))*mat[i][n];
  if(norm<1.e-6)break;
 }
 return w;
}
void report(const char *label,const Data&t,const Coeff&w,int type){
 double mass=0.0,correct[3]={},loss=0,brier=0,empty=0;
 for(auto g:t.groups){
  mass+=g.total;
  vector<pair<double,double>> list;
  for(int j=g.begin;j<g.end;j++){
   auto&r=t.arcs[j];auto&f=r.f;double s=dot(f,w);
   double b=logistic(s)-r.y;
   brier+=b*b;
   loss+=log1p(exp(-abs(s)))+max(0.,s)-r.y*s;
   if(f.x[10])continue;
   double key=type==-1?-f.rank:type==-2?f.x[11]:type==-3?f.x[2]:s;
   if(type==-1&&f.rank==99)continue;
   list.push_back({key,r.y});
  }
  if(list.empty())empty+=g.total;
  // Stable sort on predictor only. Never use the target as a tiebreak.
  stable_sort(list.begin(),list.end(),[](auto&a,auto&b){return a.first>b.first;});
  for(int j=0;j<min(12,(int)list.size());j++){
   correct[2]+=list[j].second;
   if(j<5)correct[1]+=list[j].second;
   if(!j)correct[0]+=list[j].second;
  }
 }
 printf("test %s %d cases %d rows %d uncovered %.4f current %.4f left %.1f top1/5/12 %.5f %.5f %.5f nll %.5f sq %.5f\n",label,type,t.cases,(int)t.arcs.size(),1-t.covered/t.mass,t.first/t.mass,mass,correct[0]/mass,correct[1]/mass,correct[2]/mass,loss/t.mass,brier/t.mass);
 fflush(stdout);
}
int main(int argc,char**argv){
 assert(argc==2);
 ifstream in(argv[1]);string a,b;int part;Data data[2];
 while(in>>part>>a>>b){assert(part==0||part==1);data[part].add(a,b);}
 for(auto&v:data)assert(v.cases==75);
 for(int i=0;i<2;i++){
  const char*label=i?"reserve":"study";
  for(int t:{-1,-2,-3,1,2,3,0}){
   Coeff w{};
   if(t>=0)w=fit({data+i},t);
   report(label,data[1-i],w,t);
   if(t>=0){
    printf("fit %s %d",label,t);for(double v:w)printf(" %.9g",v);puts("");fflush(stdout);
   }
  }
 }
}

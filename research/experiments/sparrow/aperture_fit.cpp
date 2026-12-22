// Cross-family evaluation of a linear within-snapshot edge ranking.
// No contest labels or rankings are read.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
constexpr int K=24;
struct Raw{int u,v;float x[K];};
struct Sample{array<double,K> x;double y,base;};
struct Frame{double time;vector<Sample> a;};
using Data=vector<Frame>;
using Coef=array<double,K>;
const vector<vector<int>> group={
 {},{0,1},{0,1,2,3},{0,1,2,3,6,8},{0,1,2,3,6,7,8,11,12,16,17},
 {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23}};
Data read(const char*path){
 ifstream list(path);assert(list);
 string targets,snap;
 Data d;
 while(list>>targets>>snap){
  ifstream ref(targets),raw(snap,ios::binary);int n,t;
  ref>>n>>t;assert(t>=12&&n>=50&&n<=500);
  vector<double> w(n*n);
  for(int j=0;j<t;j++){
   vector<int> seen(n);
   int prev=-1;
   for(int i=0;i<n;i++){
    int u;ref>>u;--u;
    assert(ref&&u>=0&&u<n&&!seen[u]++);
    if(prev>=0)w[n*prev+u]+=1./t;
    prev=u;
   }
  }
  int m;
  while(raw.read((char*)&m,4)){
   assert(m==n-1);
   Frame f;
   raw.read((char*)&f.time,8);
   double ym=0;Coef s{};
   for(int i=0;i<m;i++){
    Raw r;raw.read((char*)&r,sizeof(r));
    assert(raw&&min(r.u,r.v)>=0&&max(r.u,r.v)<n);
    Sample a;
    for(int j=0;j<K;j++)s[j]+=(a.x[j]=r.x[j]);
    a.base=a.x[0]+1.55*a.x[1];
    ym+=(a.y=w[n*r.u+r.v]);
    f.a.push_back(a);
   }
   for(auto&a:f.a){
    a.y-=ym/m;
    for(int k=0;k<K;k++)a.x[k]-=s[k]/m;
   }
   d.push_back(move(f));
  }
 }
 assert(d.size()>=400);
 return d;
}
Coef fit(const Data&d,int h){
 auto&j=group[h];
 double v[K][K+1]{};int t=j.size();
 for(auto&f:d){
  double weight=1./f.a.size();
  for(auto&a:f.a)
   for(int b=0;b<t;b++){
    double z=weight*a.x[j[b]];
    v[b][K]+=z*a.y;
    for(int c=0;c<t;c++)v[b][c]+=z*a.x[j[c]];
   }
 }
 for(int b=0;b<t;b++)v[b][b]+=d.size()*.00024;
 for(int b=0;b<t;b++){
  double r=v[b][b];assert(r>0);
  for(int c=0;c<=K;c++)v[b][c]/=r;
  for(int k=0;k<t;k++)if(k!=b){
   double z=v[k][b];
   for(int c=0;c<=K;c++)v[k][c]-=z*v[b][c];
  }
 }
 Coef w{};for(int i=0;i<t;i++)w[j[i]]=v[i][K];
 return w;
}
void report(const Data&d,int h,Coef co){
 double sx=0,sy=0,sxy=0,mass=0,best=0,cut=0,worst=0,flip=0;
 long count=0;
 for(auto&f:d){
  const int n=f.a.size(),k=int(.42*n),m=max(1,n/10);
  vector<pair<double,double>> v;vector<double> y;
  double avg=0;
  for(auto&a:f.a)avg+=a.base/n;
  for(auto&a:f.a){
   double z=h?inner_product(co.begin(),co.end(),a.x.begin(),0.):a.base-avg;
   v.push_back({z,a.y});y.push_back(a.y);
   sx+=z*z/n;sy+=a.y*a.y/n;sxy+=z*a.y/n;count++;
  }
  sort(v.begin(),v.end());sort(y.begin(),y.end());
  for(int i=0;i<k;i++)mass+=v[n-1-i].second/k,best+=y[n-1-i]/k;
  for(int i=0;i<m;i++)cut+=v[i].second/m,worst+=y[i]/m;
  for(int i=0;i+2<n;i++)
   if(v[i].first==v[i+1].first)flip++;
 }
 printf("held model %d rows %ld corr %.6f keep %.6f cuts %.6f ties %.6f\n",h,count,sxy/sqrt(sx*sy),mass/best,cut/worst,flip/count);
}
int main(int argc,char**argv){
 assert(argc==3);
 auto a=read(argv[1]),b=read(argv[2]);
 for(int fold=0;fold<2;fold++){
  printf("training %d frames %zu held %zu\n",fold,a.size(),b.size());
  for(int h=0;h<(int)group.size();h++){
   auto x=fit(a,h);
   printf("fit %d %d",fold,h);
   for(double y:x)printf(" %.8g",y);
   puts("");
   report(b,h,x);
  }
  swap(a,b);
 }
}

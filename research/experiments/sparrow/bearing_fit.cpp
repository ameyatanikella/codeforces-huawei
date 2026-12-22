// Probability that transporting the head of a proposed edge, instead
// of transporting its tail, produced an accepted transition. Transport
// direction was random and independent of the sampled requested edge.
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <array>
#include <vector>
using namespace std;
struct Example{int arm,installed,held,late;float fraction,delta,oldRank,age;float x[6][36];};
constexpr int K=26;
using Row=array<double,K>;
struct Entry{int side,arm,keep,reached;double f;Row a;};
using Data=vector<Entry>;
Data load(string folder){
 Data data;vector<string> names;
 for(auto &x:filesystem::directory_iterator(folder))if(x.path().extension()==".samples")names.push_back(x.path().string());
 sort(names.begin(),names.end());assert(names.size()==25);
 for(string s:names){
  ifstream in(s,ios::binary);Example e;
  while(in.read((char*)&e,sizeof e)){
   auto *x=e.x[0];double u=x[16],v=x[17];
   assert(e.arm>=0&&e.arm<=3&&e.age>=0);
   Row p={1.,2*x[34]-1.,u-v,x[13]-x[14],x[35],x[5]-x[8],x[21],x[1]-x[2],
    x[24]-x[25],x[6]-x[28],x[30],x[31],x[11],x[19],double(u>v)-double(u<v),
    x[3],x[9],x[32],x[26],x[25]==1?1.:0.,x[24]==1?1.:0.,min(u,0.)-min(v,0.),
    clamp(u,-.1,.1)-clamp(v,-.1,.1),x[22]+x[23],x[27],x[33]};
   data.push_back({e.arm/2,e.arm%2,e.installed&&e.held,e.installed,e.fraction,p});
  }
  assert(in.eof()&&!in.gcount());
 }
 return data;
}
double dot(const Row&p,const Row&w,int m){
 double z=0;for(int i=0;i<m;i++)z+=p[i]*w[i];return z;
}
using Set=vector<const Entry*>;
Set subset(const Data&d,int a,int h){
 Set t;for(auto &p:d)if((a==2||a==p.arm)&&(!h||(h==1?p.reached:p.keep)))t.push_back(&p);return t;
}
Row fit(const Set&d,int m){
 Row w{};
 for(int j=0;j<12;j++){
  double a[K][K+1]{};
  for(auto e:d){
   double q=1/(1+exp(-dot(e->a,w,m)));
   for(int i=0;i<m;i++){
    double v=e->a[i]*q*(1-q);for(int k=0;k<=i;k++)a[i][k]+=v*e->a[k];
    a[i][m]+=e->a[i]*(e->side-q);
   }
  }
  for(int i=0;i<m;i++){
   double l=d.size()*.0006;
   for(int k=0;k<i;k++)a[k][i]=a[i][k];
   a[i][i]+=l;a[i][m]-=l*w[i];
  }
  for(int i=0;i<m;i++){
   double q=a[i][i];for(int k=0;k<=m;k++)a[i][k]/=q;
   for(int r=0;r<m;r++)if(r!=i){double h=a[r][i];for(int k=0;k<=m;k++)a[r][k]-=h*a[i][k];}
  }
  double maxv=0;
  for(int i=0;i<m;i++){w[i]+=a[i][m];maxv=max(maxv,abs(a[i][m]));}
  if(maxv<1e-7)break;
 }
 return w;
}
void report(const Set&t,Row w,int m){
 double old=0,new0=0,yes=0,no=0,change=0,z=0;
 for(auto e:t){
  double y=dot(e->a,w,m);
  bool a=e->a[1]>0,b=y>0;
  old+=a==e->side;new0+=b==e->side;change+=a!=b;
  yes+=b;no+=e->side;
  z+=log1p(exp(e->side?-y:y));
 }
 double n=t.size();printf(" %d %.4f %.4f %.4f %.4f %.4f %.4f\n",int(n),old/n,new0/n,change/n,yes/n,no/n,z/n);
}
int main(int ac,char**av){
 assert(ac==3);auto a=load(av[1]),b=load(av[2]);
 for(int f:{0,1}){
  for(int arm:{2,0,1})for(int h:{0,1,2}){
   auto tr=subset(a,arm,h),te=subset(b,arm,h);
   for(int m:{4,8,14,K}){
    auto w=fit(tr,m);
    printf("score %d %d %d %d",f,arm,h,m);report(te,w,m);
    printf("direction %d %d %d %d",f,arm,h,m);for(int i=0;i<m;i++)printf(" %.6f",w[i]);printf("\n");
   }
  }
  swap(a,b);
 }
}

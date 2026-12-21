#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <string>
#include <iostream>
using namespace std;
using Row=array<float,40>;
constexpr int F=40;
using V=array<double,F>;
struct Fit{
 V coef{},avg{},sd{};
 vector<int> f;
 bool work;
 double logit(const Row&r)const{
  double s=coef[39];
  for(int j:f)s+=coef[j]*r[j];
  return s;
 }
 void train(const vector<Row>& z,const vector<int>& use,bool adjust){
  f=use;work=adjust;
  int m=int(use.size())+1;
  for(auto &x:z)for(int j:f){avg[j]+=x[j];sd[j]+=x[j]*double(x[j]);}
  for(int j:f){
   avg[j]/=z.size();sd[j]=sqrt(max(1e-6,sd[j]/z.size()-avg[j]*avg[j]));
  }
  V b{};b[m-1]=-1.5;
  double ridge=z.size()*.00042;
  for(int t=0;t<8;t++){
   double mat[F][F+1]={};
   for(auto&r:z){
    V x;
    double s=b[m-1];x[m-1]=1;
    for(int i=0;i<m-1;i++){
     int j=f[i];x[i]=(r[j]-avg[j])/sd[j];s+=b[i]*x[i];
    }
    double p=1./(1.+exp(-clamp(s,-16.,16.)));
    double y=r[36];
    double w=adjust?1.+.53*min(7.,r[37]-1.):1.;
    double step=y-w*p,h=w*p*(1.-p);
    for(int i=0;i<m;i++){
     mat[i][m]+=x[i]*step;
     double factor=x[i]*h;
     for(int j=0;j<=i;j++)mat[i][j]+=factor*x[j];
    }
   }
   for(int i=0;i<m;i++){
    if(i<m-1)mat[i][i]+=ridge,mat[i][m]-=ridge*b[i];
    for(int j=i+1;j<m;j++)mat[i][j]=mat[j][i];
   }
   for(int i=0;i<m;i++){
    double s=mat[i][i];assert(s>1e-10);
    for(int j=i;j<=m;j++)mat[i][j]/=s;
    for(int k=0;k<m;k++)if(k!=i){
     double a=mat[k][i];
     for(int j=i;j<=m;j++)mat[k][j]-=a*mat[i][j];
    }
   }
   double hi=0;
   for(int i=0;i<m;i++)hi=max(hi,abs(mat[i][m]));
   for(int i=0;i<m;i++)b[i]+=min(1.,2./(hi+1e-10))*mat[i][m];
   if(hi<1e-6)break;
  }
  coef[39]=b[m-1];
  for(int i=0;i<m-1;i++){
   int j=f[i];coef[j]=b[i]/sd[j];coef[39]-=coef[j]*avg[j];
  }
 }
 void eval(const vector<Row>&z,bool base=false){
  vector<pair<double,int>> tests;
  double prev=0,ll=0;
  for(int i=0;i<int(z.size());i++){
   auto&r=z[i];
   double d=base?r[13]:logit(r),p=1./(1.+exp(-clamp(d,-16.,16.)));
   ll+=r[36]?log(p):log1p(-p);
   prev+=r[36];tests.emplace_back(-d,i);
  }
  sort(tests.begin(),tests.end());
  double y=0,c=0,auc=0,yq=0,cq=0;
  int k=0;
  for(auto [p,i]:tests){
   auto&r=z[i];
   if(!r[36])auc+=y;
   y+=r[36];c+=1.+.53*min(7.,r[37]-1.);
   if(++k==int(z.size()/4))yq=y,cq=c;
  }
  printf("AUC %.4f ll %.4f wins %.4f wt %.4f topQ %.4f lift %.4f\n",auc/(prev*(z.size()-prev)),-ll/z.size(),y/z.size(),y/c,yq/cq,(yq/cq)/(y/c));
 }
};
int main(int argc,char**argv){
 vector<Row>train[2],test[2];
 for(int i=0;i<stoi(argv[2]);i++){
  string p=string(argv[1])+"/"+to_string(i)+".dat";
  FILE*f=fopen(p.c_str(),"rb");assert(f);
  Row r;
  while(fread(&r,sizeof(r),1,f)){
   assert(r[36]==0||r[36]==1);
   for(float v:r)assert(isfinite(v));
   (i%5==0?test:train)[r[3]!=0].push_back(r);
  }
  fclose(f);
 }
 vector<vector<int>> sets{{0,1,2,13},{0,1,2,4,5,6,7,8,15,16},{0,1,2,4,5,6,7,8,9,10,11,12,15,16,17,20,21,22,23,27,35},{0,1,2,4,5,6,8,11,15,16,17,22,23,27},{0,1,2,4,5,6,11,12,15,16,17,27}};
 for(int t=1;t>=0;t--){
  printf("child=%d train=%zu held=%zu\n",t,train[t].size(),test[t].size());
  Fit b;b.eval(test[t],true);
  for(int q=0;q<=1;q++) for(int k=0;k<int(sets.size());k++){
   Fit a;a.train(train[t],sets[k],q);
   printf("set %d %d %d ",t,q,k);a.eval(test[t]);
   printf("weights %d %d %d ",t,q,k);
   for(int j:a.f)printf("%d=%.6g ",j,a.coef[j]);
   printf("39=%.6g\n",a.coef[39]);fflush(stdout);
  }
 }
}

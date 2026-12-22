#include <cstdio>
#include <array>
#include <cmath>
#include <algorithm>
#include <vector>
using namespace std;
constexpr int n=28;
struct F {float weight,x[n];};
using Batch=vector<F>;
using D=array<double,n>;
int main(int argc,char**argv){
 vector<Batch> rows;D w{};
 for(int a=1;a<argc;a++){
  FILE*f=fopen(argv[a],"rb");if(!f)return 1;int length;
  while(fread(&length,4,1,f)){
   if(length<1||length>500)return 2;
   rows.emplace_back(length);if(fread(rows.back().data(),sizeof(F),length,f)!=size_t(length))return 3;
  }
  fclose(f);
 }
 fprintf(stderr,"cases %zu\n",rows.size());
 D best{};double bestScore=1.e99;
 for(int ep=0;ep<16;ep++){
  D g{};double H[n][n]{};double f=0;
  for(auto&q:rows){
   double val[505],sum=0;int k=0;
   for(auto&t:q){
    double z=0;for(int i=0;i<n;i++)z+=t.x[i]*w[i];
    double a=val[k++]=exp(z)*t.weight;sum+=a;
   }
   f+=log(sum/val[0]);k=0;
   D mu{};
   for(auto&t:q){
    double p=val[k++]/sum;
    if(p<.0000001)continue;
    for(int i=0;i<n;i++){
     double a=t.x[i]*p;mu[i]+=a;
     for(int j=0;j<=i;j++)H[i][j]+=a*t.x[j];
    }
   }
   for(int i=0;i<n;i++){
    g[i]+=q[0].x[i]-mu[i];
    for(int j=0;j<=i;j++)H[i][j]-=mu[i]*mu[j];
   }
  }
  double scale=10;
  for(int i=0;i<n;i++){
   for(int j=0;j<i;j++)H[j][i]=H[i][j];
   H[i][i]+=scale;g[i]-=w[i]*scale;f+=scale*.5*w[i]*w[i];
  }
  if(f+1e-6<bestScore){bestScore=f;best=w;}else break;
  for(int i=0;i<n;i++){
   double a=1./H[i][i];g[i]*=a;
   for(int j=i;j<n;j++)H[i][j]*=a;
   for(int l=0;l<n;l++)if(l!=i){
    double d=H[l][i];
    for(int j=i;j<n;j++)H[l][j]-=H[i][j]*d;
    g[l]-=g[i]*d;
   }
  }
  double maxStep=0;for(double x:g)maxStep=max(maxStep,abs(x));
  for(int i=0;i<n;i++)w[i]+=min(.90,1.7/maxStep)*g[i];
  fprintf(stderr,"%d %.6f %.5f\n",ep,f/rows.size(),maxStep);
 }
 for(double a:best)printf(" %.7g",a);puts("");
}

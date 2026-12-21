#include <array>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <cmath>
using namespace std;
using V=array<float,21>;
int main(){
 vector<vector<V>>d;int n;
 while(fread(&n,4,1,stdin)){
  d.emplace_back(n);fread(d.back().data(),sizeof(V),n,stdin);
 }
 V w{},m{},v{};
 for(int it=1;it<=300;it++){
  V g{};double loss=0;int top=0,t5=0;
  for(auto&row:d){
   double z[64],mx=-1e30,sum=0;int k=0;
   for(auto&x:row){
    double a=0;for(int j=0;j<21;j++)a+=x[j]*w[j];mx=max(mx,z[k++]=a);
   }
   int rank=0;for(int i=1;i<k;i++)rank+=z[i]>z[0];
   top+=!rank;t5+=rank<5;
   for(int i=0;i<k;i++)sum+=z[i]=exp(z[i]-mx);
   loss-=log(z[0]/sum);
   for(int i=0;i<k;i++)for(int j=0;j<21;j++)g[j]+=((i==0)-z[i]/sum)*row[i][j];
  }
  if(it%100==0)fprintf(stderr,"%d n=%zu top=%d top5=%d loss=%.4f\n",it,d.size(),top,t5,loss/d.size());
  for(int j=0;j<21;j++){
   double a=g[j]/d.size()-.0004*w[j];
   m[j]=.9*m[j]+.1*a;v[j]=.98*v[j]+.02*a*a;
   w[j]+=.05*m[j]/(sqrt(v[j])+1e-7);
  }
 }
 for(auto x:w)printf("%.5f,",x);
}

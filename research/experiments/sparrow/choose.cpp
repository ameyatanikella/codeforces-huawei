#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <cstdio>
#include <numeric>
using namespace std;
// Fit one categorical distribution per source. Each group has one correct item.
// The first is the desired successor found independently from another run.
static constexpr int F=36;
using Row=array<float,F>;
using Obs=vector<Row>;
using Data=vector<Obs>;
struct Model{
 vector<int>a;
 double b[F]={};
 double dot(const Row&r)const{
  double z=0;
  for(int j=0;j<int(a.size());j++)z+=b[j]*r[a[j]];
  return z;
 }
 void show(){
  for(int i=0;i<(int)a.size();i++)printf("%d=%.3f ",a[i],b[i]);
  puts("");
 }
 void report(Data&d){
  double mass=0,recip=0,cnt[6]={},top=0,mean=0;
  for(const Obs&g:d){
   double z=dot(g[0]),den=0;int rank=1;
   for(auto&r:g){
    double v=dot(r);den+=exp(clamp(v-z,-40.,40.));rank+=v>z;
   }
   mass+=log(den);recip+=1./rank;mean+=rank;
   int j=0;for(int lim:{1,3,5,8,12,24})cnt[j++]+=rank<=lim;
  }
  printf("n=%zu entropy %.4f reciprocal %.4f mean %.2f hits",d.size(),mass/d.size(),recip/d.size(),mean/d.size());
  for(double x:cnt)printf(" %.2f",100*x/d.size());
  puts("");
 }
 void fit(const Data&data,vector<int>keys,double strength){
  a=keys;int n=a.size();fill_n(b,F,0);
  for(int round=0;round<12;round++){
   double H[F][F+1]={};
   for(auto&g:data){
    double m=-1e99,s=0,prob[100]={};
    int k=0;
    for(auto&r:g){prob[k]=dot(r);m=max(m,prob[k]);++k;}
    for(int i=0;i<k;i++)s+=prob[i]=exp(prob[i]-m);
    double mean[F]={},x[F];
    for(int i=0;i<k;i++){
     double w=prob[i]/s;
     for(int j=0;j<n;j++)x[j]=g[i][a[j]];
     for(int j=0;j<n;j++){
      double z=x[j]*w;mean[j]+=z;
      for(int h=0;h<=j;h++)H[j][h]+=z*x[h];
     }
    }
    for(int j=0;j<n;j++){
     H[j][n]+=g[0][a[j]]-mean[j];
     for(int h=0;h<=j;h++)H[j][h]-=mean[j]*mean[h];
    }
   }
   for(int i=0;i<n;i++){
    H[i][i]+=strength;H[i][n]-=strength*b[i];
    for(int j=i+1;j<n;j++)H[i][j]=H[j][i];
   }
   for(int i=0;i<n;i++){
    double q=1./H[i][i];
    for(int j=i;j<=n;j++)H[i][j]*=q;
    for(int h=0;h<n;h++)if(h!=i){
     double m=H[h][i];for(int j=i;j<=n;j++)H[h][j]-=m*H[i][j];
    }
   }
   double mx=0;
   for(int j=0;j<n;j++)mx=max(mx,abs(H[j][n]));
   for(int j=0;j<n;j++)b[j]+=min(1.,6./max(.01,mx))*H[j][n];
   if(mx<1.e-4)break;
  }
 }
};
int main(int argc,char**argv){
 Data d[2];int t=0;
 for(int i=1;i<argc;i++){
  if(string(argv[i])=="--"){t=1;continue;}
  auto f=fopen(argv[i],"rb");if(!f)return 2;
  int n;
  while(fread(&n,4,1,f)==1){
   if(n<1||n>98)return 3;
   Obs x(n);if(int(fread(x.data(),sizeof(Row),n,f))!=n)return 4;
   if(n>1)d[t].push_back(move(x));
  }
  fclose(f);
 }
 if(d[0].empty()||d[1].empty())return 5;
 Model m;
 m.a={0,1,2,6};m.b[0]=m.b[1]=1.8;m.b[2]=4.4;m.b[3]=-.95;
 m.report(d[0]);m.report(d[1]);
 vector<int>all(F),small={0,1,2,5,6,10,11,13,15,16,17,20,22,23,24,25,29,30,32,33};
 vector<int>mini={2,5,6,13,16,17,20,24,25,29,32,33};
 vector<int>fast={2,5,6,7,8,9,11,12,13,15,16,17,18,19,20,32};
 iota(all.begin(),all.end(),0);
 for(auto feat:{all,small,mini,fast}){
  for(int h=0;h<2;h++){
   m.fit(d[h],feat,max(2.,.00033*d[h].size()));m.show();m.report(d[1-h]);fflush(stdout);
  }
 }
}

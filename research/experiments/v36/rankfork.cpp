#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;
using R=array<float,40>;
const char *names[]={"gain","credit","opt","dead","chosenrank","rank","cost","G","E","window","logprod","logmin","span","backward","side","request","gap","weak0","weak1","weak2","fee","inFreq","outFreq","wantFreq","trust","weak","room","extend","frac","price","legal","shift","sentinel","chosen","success","score","paid","hurt","constraints","n"};
struct Data{
 vector<R> F;vector<pair<int,int>> groups;
 void read(filesystem::path p){
  FILE*f=fopen(p.c_str(),"rb");if(!f)abort();R v;
  int c=0;
  while(fread(&v,sizeof(v),1,f)){
   int i=F.size();if(!c){c=int(v[39]);groups.emplace_back(i,i+c);}
   if(c!=v[39])abort();
   F.push_back(v);--c;
  }
  if(c)abort();fclose(f);
 }
};
using Weights=array<double,40>;
double dot(const Weights&d,const R&x){
 double z=0;for(int j=0;j<33;j++)z+=d[j]*x[j];return z;
}
Weights train(const Data&data,vector<int> features, int include=0){
 const int m=features.size();
 auto&F=data.F;
 vector<R> diff;
 for(auto [l,r]:data.groups){
  for(int i=l;i<r;i++)if(F[i][34]&&(include||F[i][30]))for(int j=l;j<r;j++)if(!F[j][34]&&(include||F[j][30])){
   R d{};for(int k:features)d[k]=F[i][k]-F[j][k];
   diff.push_back(d);
  }
 }
 Weights w{};
 double reg=std::max(1.,.0002*diff.size());
 for(int cycle=0;cycle<12;cycle++){
  double H[43][43]={},move=0;
  for(auto&d:diff){
   double s=0;for(int k:features)s+=d[k]*w[k];
   double g=1/(1+exp(s)),h=g*(1-g);
   for(int i=0;i<m;i++){
    double v=d[features[i]];
    H[i][m]+=g*v;
    for(int j=0;j<=i;j++)H[i][j]+=h*v*d[features[j]];
   }
  }
  for(int i=0;i<m;i++){
   H[i][i]+=reg;H[i][m]-=reg*w[features[i]];
   for(int j=0;j<i;j++)H[j][i]=H[i][j];
  }
  for(int i=0;i<m;i++){
   double diag=H[i][i];for(int j=i;j<=m;j++)H[i][j]/=diag;
   for(int k=0;k<m;k++)if(i!=k){
    double z=H[k][i];for(int j=i;j<=m;j++)H[k][j]-=z*H[i][j];
   }
  }
  for(int i=0;i<m;i++){
   w[features[i]]+=H[i][m];move+=abs(H[i][m]);
  }
  if(move<1e-5)break;
 }
 printf("%zu pairs:",diff.size());
 for(int k:features)printf(" %s=%.4f",names[k],w[k]);puts("");
 return w;
}
void test(const Data&data,const string&label,Weights w={},int mode=0){
 auto&F=data.F;
 int n=0,chosen=0,rival=0,prec=0,multi=0,win=0,loss=0,capture=0,exists=0,succeed=0;
 double sum=0,paid=0,hurt=0,penalty=0,all=0;
 for(auto [l,r]:data.groups){
  double best=-1e100;
  int old=-1,k=-1,m=0,b=0;
  for(int i=l;i<r;i++){
   if(F[i][33])old=i;
   if(mode!=2&&F[i][30]==0)continue;
   m++;b+=F[i][34];double v=mode==3?F[i][33]:mode==1||mode==2?F[i][34]*1e4+F[i][35]:dot(w,F[i]);
   if(v>best)k=i,best=v;
  }
  if(k<0)continue;
  const auto&z=F[k];n++;int before=old>=0&&F[old][34];int after=z[34];
  chosen+=before;rival+=after;prec+=b>0;multi+=m>1;
  exists+=m>1&&b>0;
  win+=after>before;loss+=before>after;capture+=after&&m>1;succeed+=after&&z[35]>0;
  if(after){sum+=z[35];paid+=z[36];hurt+=z[37];penalty+=z[38];all+=z[0];}
 }
 printf("%-13s n=%d multi=%d possible=%d multi+ %d/%d old=%d new=%d +%d -%d >0=%d | score %.1f cost %.1f risk %.1f penalties %.0f raw %.1f\n",label.c_str(),n,multi,prec,capture,exists,chosen,rival,win,loss,succeed,sum,paid,hurt,penalty,all);
}
Weights linear(initializer_list<pair<int,double>> x){Weights v{};for(auto [i,z]:x)v[i]=z;return v;}
int main(int argc,char**argv){
 Data fit,hold;
 for(auto&e:filesystem::directory_iterator(argv[1])){
  string p=e.path().filename();if(!p.ends_with("_forks.bin"))continue;
  (p.starts_with("study3")?hold:fit).read(e.path());
 }
 printf("learn=%zu/%zu hold=%zu/%zu actions/groups\n",fit.F.size(),fit.groups.size(),hold.F.size(),hold.groups.size());
 test(fit,"train_actual",{},3);test(fit,"train_best",{},1);
 test(hold,"actual",{},3);test(hold,"best",{},1);test(hold,"best+new",{},2);
 test(hold,"raw",linear({{0,1}}));test(hold,"oldnt",linear({{0,1},{1,1}}));test(hold,"relu",linear({{0,1},{2,.9},{3,-.6}}));
 test(hold,"raw+dead",linear({{0,1},{3,-.6}}));test(hold,"old−token",linear({{4,1},{6,-.25}}));
 test(hold,"fit2",train(fit,{0,1}));
 test(hold,"fit3",train(fit,{0,1,3}));
 test(hold,"fit4",train(fit,{0,2,3,6}));
 test(hold,"fit5",train(fit,{0,1,2,3,6}));
 test(hold,"fitgeometry",train(fit,{0,1,2,3,5,6,9,12,13,16,31,32}));
 test(hold,"fitweak",train(fit,{0,1,2,3,5,6,9,17,18,19,31,32}));
 test(hold,"full",train(fit,{0,1,2,3,5,6,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,31,32}));
}

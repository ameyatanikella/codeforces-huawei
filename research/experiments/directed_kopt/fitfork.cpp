#include <array>
#include <algorithm>
#include <cstdio>
#include <vector>
#include <cmath>
using namespace std;
constexpr int n=44;
struct Action{float x[n],y;};
struct Pair{Action a,b;};
static_assert(sizeof(Pair)==360);
using Vec=array<double,n>;
vector<Pair> train,test;
double score(const Pair&p,const Vec&w){
 double f=0;for(int j=0;j<n;j++)f+=w[j]*(p.a.x[j]-p.b.x[j]);return f;
}
void display(const vector<Pair>&t,const Vec&w){
 long c=0,flip=0,one=0,both=0,l=0,r=0,top=0,wins=0,only=0,when=0;
 double more=0.,used=0.,hi=0.;
 for(auto&p:t){
  bool a=p.a.y>0,b=p.b.y>0;
  bool choose=score(p,w)<0;
  c++;flip+=choose;both+=a&&b;one+=a!=b;l+=a;r+=b;top+=choose?b:a;
  wins+=choose?(p.b.y>p.a.y):(p.a.y>=p.b.y&&a);
  only+=choose&&a!=b&&b;when+=choose&&a!=b;
  more+=p.a.y;used+=(choose?p.b.y:p.a.y);hi+=max(p.a.y,p.b.y);
 }
 printf("N %ld A B both single %ld %ld %ld %ld A_only %ld B_only %ld switched %ld new_top %ld success %+.2f%% credit %+.2f%% ceiling %+.2f%% reversed %ld/%ld\n",c,l,r,both,one,l-both,r-both,flip,top,100.*(top-l)/l,100.*(used-more)/more,100.*(hi-more)/more,only,when);
}
int main(int argc,char**argv){
 for(int a=2;a<argc;a++){
  FILE*f=fopen(argv[a],"rb");if(!f)return 1;
  Pair row;while(fread(&row,sizeof row,1,f))(a<27?train:test).push_back(row);
  fclose(f);
 }
 if(test.empty()||train.empty())return 2;
 for(int method=0;method<5;method++){
  Vec w{};
  auto selected=[&](int i){
   if(!method)return i==0||i==12;
   if(method==1)return i<15||i==32||i==33;
   if(method==2)return (i<=6||i==8||i==10||i==12||i==13||i==14||i==16||i==17||i==18||i==27||i==33||i==37||i==43);
   if(method==3)return i!=12&&i!=13;
   return true;
  };
  for(int step=0;step<10;step++){
   double H[n][n]{};Vec g{};
   for(auto&p:train){
    if((p.a.y>0)==(p.b.y>0))continue;
    double a=score(p,w);double b=1/(1+exp(-clamp(a,-35.,35.)));
    double t=b*(1-b),d=(p.a.y>0)-b;
    Vec x{};
    for(int j=0;j<n;j++)if(selected(j))x[j]=p.a.x[j]-p.b.x[j];
    for(int j=0;j<n;j++)if(x[j]){
     g[j]+=d*x[j];
     for(int k=0;k<=j;k++)H[j][k]+=t*x[j]*x[k];
    }
   }
   for(int j=0;j<n;j++){
    H[j][j]+=1.5;g[j]-=1.5*w[j];
    for(int k=0;k<j;k++)H[k][j]=H[j][k];
   }
   for(int j=0;j<n;j++){
    double d=1./H[j][j];
    for(int k=j;k<n;k++)H[j][k]*=d;
    g[j]*=d;
    for(int r=0;r<n;r++)if(r!=j){
     double m=H[r][j];g[r]-=m*g[j];
     for(int k=j;k<n;k++)H[r][k]-=m*H[j][k];
    }
   }
   for(int j=0;j<n;j++){w[j]+=g[j];if(!isfinite(w[j]))return 3;}
   if(*max_element(g.begin(),g.end())<1.e-5&&*min_element(g.begin(),g.end())>-1.e-5)break;
  }
  printf("model %d train ",method);display(train,w);
  printf("model %d test ",method);display(test,w);
  FILE*f=fopen(argv[1],method?"a":"w");for(double x:w)fprintf(f," %.7g",x);fputc(10,f);fclose(f);
 }
}

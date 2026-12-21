#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <functional>
using namespace std;
struct Point{
 float stage,base,success,gain,length,kept,undone,micros,finalOK,price,valid;
 float x[38];
};
static_assert(sizeof(Point)==196);
double dot(const Point&p,const vector<double>&b,const vector<int>&f){
 double y=0;
 for(int k=0;k<(int)f.size();k++)y+=b[k]*p.x[f[k]];
 return y;
}
double logistic(double y){return 1./(1.+exp(-clamp(y,-30.,30.)));}
struct Linear{
 vector<double> beta;
 vector<int> columns;
 double prob(const Point&p)const{return logistic(dot(p,beta,columns));}
 void fit(const vector<Point>&data,vector<int> features,double ridge,function<double(const Point&)> target){
  columns=features;int n=columns.size();beta.assign(n,0.);
  for(int step=0;step<12;step++){
   double M[40][41]={};
   for(auto&p:data){
    double y=target(p);if(y<0)continue;
    double x[40],raw=0;
    for(int j=0;j<n;j++)raw+=beta[j]*(x[j]=p.x[columns[j]]);
    double g=logistic(raw),t=y-g,h=g*(1.-g)+1.e-8;
    for(int i=0;i<n;i++){
     double z=h*x[i];for(int j=0;j<=i;j++)M[i][j]+=z*x[j];
     M[i][n]+=x[i]*t;
    }
   }
   for(int i=0;i<n;i++){
    double lambda=i?ridge:1e-6;
    M[i][i]+=lambda;
    M[i][n]-=lambda*beta[i];
    for(int j=i+1;j<n;j++)M[i][j]=M[j][i];
   }
   for(int k=0;k<n;k++){
    double t=1./M[k][k];
    for(int j=k;j<=n;j++)M[k][j]*=t;
    for(int i=0;i<n;i++)if(i!=k){
     double q=M[i][k];for(int j=k;j<=n;j++)M[i][j]-=M[k][j]*q;
    }
   }
   double change=0;
   for(int i=0;i<n;i++)change=max(change,abs(M[i][n])),beta[i]+=M[i][n];
   if(change<1.e-4)break;
  }
 }
 void show(const char*label){
  printf("%s",label);
  for(int i=0;i<(int)columns.size();i++)printf(" %d=%.4f",columns[i],beta[i]);
  printf("\n");
 }
};
vector<Point>training,testing;
struct Count{
 double n=0,wins=0,micros=0,keep=0,up=0,profit=0,total=0;
 void add(const Point&p){
  n++;wins+=p.success;micros+=min(double(p.micros),25.);keep+=max(0.f,p.kept);
  up+=p.gain>0;profit+=max(0.f,p.gain);total+=p.length;
 }
 void show(const char*s){
  printf("%s %d win %.3f up %.3f us %.3f links %.2f remain %.2f utility %.3f\n",s,int(n),wins/n,up/n,micros/n,total/max(1.,wins),keep/max(1.,total),profit*100/max(1.,micros));
 }
};
int main(int argc,char**argv){
 bool test=false;
 for(int i=1;i<argc;i++){
  if(string(argv[i])=="--"){test=true;continue;}
  FILE* fp=fopen(argv[i],"rb");if(!fp)continue;
  Point p;
  while(fread(&p,sizeof p,1,fp)==1){
   (test?testing:training).push_back(p);
  }
  fclose(fp);
 }
 printf("training %zu test %zu\n",training.size(),testing.size());if(training.empty()||testing.empty())return 1;
 for(int h=0;h<4;h++){
  Count all,part;
  for(auto&p:testing)if(min(3,int(p.stage*4))==h){all.add(p);if(p.valid)part.add(p);}
  printf("Q%d ",h);all.show("all");part.show("selected");
 }
 vector<int>full(38);iota(full.begin(),full.end(),0);
 vector<int>budget={0,1,2,3,4,6,7,8,9,12,13,14,15,17,18,24,25,28,37};
 vector<int>quick={0,1,2,3,4,7,8,9,12,14,16,37};
 vector<int>tiny={0,1,2,3,4,7,8,12,37};
 int fit=0;
 for(auto cols:{full,budget,quick,tiny})for(int kind=0;kind<4;kind++){
  auto target=[&](const Point&p)->double{
   if(!kind)return p.success;
   if(kind==1)return p.gain>1.e-9;
   if(kind==2){if(!p.valid||p.kept<0)return -1.;return p.kept>0;}
   if(kind==3){if(!p.valid||p.kept<0)return -1.;return min(.99,(p.gain>0?.40:0.)+.20*p.success+.15*p.kept);}
   return 0.;
  };
  Linear model;model.fit(training,cols,max(1.,training.size()*.000009),target);
  printf("fit %d kind %d   ",fit++,kind);model.show("beta");
  double loss=0,zero=0,cls=0;int n=0;
  vector<pair<double,int>> key;
  for(int i=0;i<(int)testing.size();i++){
   auto&p=testing[i];double val=model.prob(p);
   key.emplace_back(val,i);
   double t=target(p);if(t<0)continue;
   loss-=t*log(val)+(1.-t)*log1p(-val);cls+=t;n++;
  }
  cls/=n;zero=-cls*log(cls)-(1-cls)*log1p(-cls);
  printf("entropy %.5f null %.5f reduction %.3f\n",loss/n,zero,1-loss/(n*zero));
  sort(key.rbegin(),key.rend());Count active,base;
  for(auto [q,i]:key)if(testing[i].valid)base.add(testing[i]);
  int j=0;
  for(double lim:{.05,.10,.15,.20,.30,.50,.75,1.}){
   while(j<int(key.size()*lim))active.add(testing[key[j++].second]);
   printf("top %.2g threshold %.7f win %.2f cost %.2f gain %.2f kept %.2f\n",lim,key[j-1].first,active.wins/base.wins,active.micros/base.micros,active.profit/base.profit,active.keep/base.keep);
  }
 }
}

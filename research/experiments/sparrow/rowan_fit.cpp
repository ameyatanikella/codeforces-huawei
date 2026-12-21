// Each candidate list gets one vote, independent of the number of viable
// continuations in the list. Centering within a decision is equivalent to
// least squares on its pairwise differences with weight 1/n^2.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <vector>
#include <string>
using namespace std;
using Vec=array<double,38>;
struct Point{
 float group,choice,won,levels,raw,improve,links,legal,micros,first,scale;
 float x[38];
 double win()const{return won;}
 double change()const{return min(1.,links*.1);}
 double reward()const{return min(1.,max(0.,improve*4.2));}
 double quality()const{return .33*win()+.55*reward()+.12*change();}
 double cpu()const{return .11+clamp(double(micros),.05,25.);}
 double target(int j)const{
  if(j==0)return win();
  if(j==1)return quality();
  return quality()-.033*min(10.f,levels-1);
 }
};
static_assert(sizeof(Point)==49*4);
using Row=vector<Point>;
struct Group{
 vector<Row> rows;
 int count=0;
 void read(const char *path){
  FILE*f=fopen(path,"rb");if(!f){perror(path);exit(1);}
  Point p;
  while(fread(&p,sizeof p,1,f)){
   if(p.group>rows.size())rows.emplace_back();
   assert(p.group==rows.size()&&p.first==rows.back().size());
   assert(p.levels>0&&p.won>=p.legal&&p.improve<=8000);
   for(float v:p.x)assert(isfinite(v));
   rows.back().push_back(p);
   count++;
  }
  fclose(f);
  for(auto&r:rows){
   int n=0;for(auto&p:r)n+=p.choice==2;assert(n==1&&r.size()>=2);
   auto v=max_element(r.begin(),r.end(),[](const Point&a,const Point&b){return a.x[36]<b.x[36];});
   for(auto&p:r)if(p.choice==2)assert(p.x[36]>=v->x[36]-.00005);
  }
 }
};
struct Stats{
 double n=0,win=0,quality=0,gain=0,clean=0,cpu=0,depth=0,legal=0,same=0;
 void operator+=(const Point&p){
  n++;win+=p.win();quality+=p.quality();gain+=p.reward();
  clean+=p.legal*min(1.,max(0.,4.2*p.raw));cpu+=p.cpu();depth+=p.levels;legal+=p.legal;same+=(p.choice==2);
 }
 void print(const Stats&ref)const{
  printf(" win %.4f quality %.4f reward %.4f clean %.4f work %.4f effort %.4f legal %.4f per_us %.4f same %.4f",
    win/ref.win,quality/ref.quality,gain/ref.gain,clean/ref.clean,cpu/ref.cpu,depth/ref.depth,legal/ref.legal,(quality/ref.quality)/(cpu/ref.cpu),same/n);
 }
};
struct Fit{
 // Compact raw loss, link dual, current proposal, and constrained branch features.
 vector<int> cols;
 Vec beta{};
 double total=0;
 double A[39][39]={};
 void setup(int model){
  cols={4,5,6,7,10,11,12,28};
  if(model>=1)for(int j:{9,13,14,15,16,17,18,19,26,27,29,30,31,32,33,34,35})cols.push_back(j);
  if(model>=2)for(int j:{20,21,22,23,24,25})cols.push_back(j);
  if(model==3)cols={4,5,6,10,12,13,16,17,28,31,34};
 }
 double predict(const Point&p)const{
  double t=0;
  for(int i:cols)t+=beta[i]*p.x[i];
  return t;
 }
 void add(const Row&r,int target,double mult){
  int n=cols.size();
  double mean[39]={};
  double z=1./r.size();
  for(auto&p:r){
   for(int j=0;j<n;j++)mean[j]+=p.x[cols[j]]*z;
   mean[n]+=p.target(target)*z;
  }
  for(auto&p:r){
   double x[39];
   for(int j=0;j<n;j++)x[j]=p.x[cols[j]]-mean[j];
   x[n]=p.target(target)-mean[n];
   for(int i=0;i<n;i++){
    double v=x[i]*z*mult;
    for(int j=i;j<=n;j++)A[i][j]+=v*x[j];
   }
  }
  total+=mult;
 }
 void solve(int id,int q){
  int n=cols.size();
  for(int i=0;i<n;i++){
   A[i][i]+=.00023*total;
   for(int j=i+1;j<n;j++)A[j][i]=A[i][j];
  }
  for(int i=0;i<n;i++){
   double v=1./A[i][i];
   for(int j=i;j<=n;j++)A[i][j]*=v;
   for(int k=0;k<n;k++)if(k!=i){
    double a=A[k][i];
    for(int j=i;j<=n;j++)A[k][j]-=A[i][j]*a;
   }
  }
  printf("fit %d %d",id,q);
  for(int j=0;j<n;j++){beta[cols[j]]=A[j][n];printf(" %d=%.7g",cols[j],A[j][n]);}
  puts("");
 }
};
#include "rowan_second.inc"
void study(const vector<Group>&train,const vector<Group>&test,int id){
 int tr=0,tc=0,te=0,ev=0;
 for(auto&g:train){tr+=g.rows.size();tc+=g.count;}
 for(auto&g:test){te+=g.rows.size();ev+=g.count;}
 printf("fold %d train %d %d test %d %d\n",id,tr,tc,te,ev);
 assert(tr>=1000&&te>=1000);
 Stats base,perfect;
 for(auto&g:test)for(auto&r:g.rows){
  for(auto&p:r)if(p.choice==2)base+=p;
  perfect+=*max_element(r.begin(),r.end(),[](const Point&a,const Point&b){return a.quality()<b.quality();});
 }
 printf("base %d %.0f %.0f %.0f %.1f %.1f\n",id,base.n,base.win,base.legal,base.quality,base.cpu);
 printf("oracle %d",id);perfect.print(base);puts("");
 for(int q=0;q<12;q++){
  Fit f;f.setup(q/3);
  for(auto&g:train)for(auto&r:g.rows)f.add(r,q%3,1./(500.+g.rows.size()));
  f.solve(id,q);
  Stats model;
  int above=0;vector<double> delta;
  for(auto&g:test){
   double local=0;
   for(auto&r:g.rows){
    double best=-1.e35;
    const Point*choice=nullptr;
    for(auto&p:r){
     if(p.choice==2)local-=p.quality();
     double score=f.predict(p);
     if(score>best){best=score;choice=&p;}
    }
    assert(choice);
    model+=*choice;
    local+=choice->quality();
   }
   if(g.rows.size()>0){
    delta.push_back(local/g.rows.size());above+=local>0.;
   }
  }
  printf("eval %d %d",id,q);
  model.print(base);
  double n=delta.size(),x=accumulate(delta.begin(),delta.end(),0.)/n,v=0;
  for(double u:delta)v+=(x-u)*(x-u);
  printf(" group_delta %.6f %.6f higher %d/%d\n",x,sqrt(v/(n*(n-1))),above,int(n));
 }
 for(int q=0;q<6;q++){
  Contingency h;h.train(train,id,q);h.test(test,id,q);
 }
}
int main(int argc,char**argv){
 vector<Group> v[2];bool k=false;
 for(int i=1;i<argc;i++){
  if(!strcmp(argv[i],"--")){k=true;continue;}
  v[k].emplace_back();v[k].back().read(argv[i]);
 }
 assert(v[0].size()==25&&v[1].size()==25);
 study(v[0],v[1],0);study(v[1],v[0],1);
}

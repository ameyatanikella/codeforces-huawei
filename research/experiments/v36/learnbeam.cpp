#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <map>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
static const char *name[]={"value","gaps","edge","bill","pop","slot","allpop","allslot","gain","risk","moved","edges","displaced","lp","ls","r","q","broken","skips","mass","span","travel","slack","exact","late","delay","back","size","splice","all","bond","close","strong","next","potential","seguir","remain","first","runs","len","left","expire","release","suffix"};
using Weight=array<double,44>;
struct Pair{float gain,freq,trace,step,old,alt,delivered,n,d[44];};
struct Group{int start,end;float wt;};
struct Data{
 vector<Pair> pairs;
 vector<Group> groups;
 vector<int> files;
 void read(string f){
  FILE*p=fopen(f.c_str(),"rb");
  int start=pairs.size();Pair z;
  while(fread(&z,sizeof(z),1,p)){
   if(start==int(pairs.size())||pairs.back().trace!=z.trace||pairs.back().step!=z.step){
    int b=pairs.size();groups.push_back({b,b,1.f});
   }
   groups.back().end++;
   for(float a:z.d)if(!isfinite(a))abort();
   pairs.push_back(z);
  }
  files.push_back(groups.size());fclose(p);
 }
 void norm(){
  int base=0;
  for(int e:files){
   for(int i=base;i<e;i++){
    auto&g=groups[i];auto&z=pairs[g.start];
    g.wt=(.5+.5*min(2.,sqrt(z.gain*100.)))*(z.delivered?1.:.33);
    g.wt*=clamp(1300./(e-base),.33,2.);
   }
   base=e;
  }
 }
};
double dot(const Weight&w, const Pair&z){
 double d=0;for(int j=0;j<44;j++)d+=w[j]*z.d[j];return d;
}
void score(const string&k,const Data&t,const Weight&w){
 double total=0,win=0,loss=0,top=0,ge50=0,ge100=0,ge150=0,worse=0,cut=0,prev=0;
 for(auto [l,r,a]:t.groups){
  double misses=0;
  for(int j=l;j<r;j++){
   auto&z=t.pairs[j];double s=dot(w,z);double v=s<0?1:s==0?.5:0;
   loss+=(a/(r-l))*log1p(exp(clamp(-s,-50.,50.)));
   misses+=v/(r-l);
  }
  if(t.pairs[l].delivered){
   total+=a;win+=a*(1-misses);top+=a*(misses==0);
   ge50+=a*(misses>=.5);ge100+=a*(misses>=.69);ge150+=a*(misses>=.94);
  }
  cut+=a*(misses>=.5);prev+=a;worse+=a*misses;
 }
 printf("%-15s loss %.4f lost %.4f bad %.4f | w/out prior loss win %.4f top %.4f bad %.4f harsh %.4f worst %.4f\n",k.c_str(),loss/prev,worse/prev,cut/prev,win/total,top/total,ge50/total,ge100/total,ge150/total);
}
Weight train(const Data&train,vector<int> take,double base=4.,double shrink=.0008){
 Weight w{};w[0]=base;w[1]=-base*.188;
 w[4]=w[5]=base;
 double total=0;for(auto&g:train.groups)total+=g.wt;
 int m=take.size();double med[44]={};
 for(auto&[l,r,a]:train.groups)for(int p=l;p<r;p++){
  auto&z=train.pairs[p];for(int k:take)med[k]+=double(z.d[k])*z.d[k]*a/(r-l);
 }
 auto origin=w;
 for(int pass=0;pass<7;pass++){
  double H[45][45]={},eps=0;
  for(auto [l,r,a]:train.groups)for(int p=l;p<r;p++){
   const auto&z=train.pairs[p];double e=dot(w,z);
   double q=1./(1.+exp(e)),g=q*a/(r-l),h=g*(1.-q);
   for(int i=0;i<m;i++){
    double v=z.d[take[i]];if(v==0)continue;
    H[i][m]+=g*v;
    for(int j=0;j<=i;j++)H[i][j]+=h*v*z.d[take[j]];
   }
  }
  for(int i=0;i<m;i++){
   int k=take[i];double ridge=shrink*(max(total*.01,med[k]));
   H[i][i]+=ridge;H[i][m]-=ridge*(w[k]-origin[k]);
   for(int j=0;j<i;j++)H[j][i]=H[i][j];
  }
  for(int i=0;i<m;i++){
   double r=H[i][i];
   for(int j=i;j<=m;j++)H[i][j]/=r;
   for(int k=0;k<m;k++)if(i!=k){
    double d=H[k][i];for(int j=i;j<=m;j++)H[k][j]-=d*H[i][j];
   }
  }
  double factor=1.;
  for(int i=0;i<m;i++)factor=max(factor,abs(H[i][m])/20);
  for(int i=0;i<m;i++){
   w[take[i]]+=H[i][m]/factor;eps+=abs(H[i][m]);
  }
  if(eps<1.e-4)break;
 }
 for(int k:take)printf(" %s=%.4f",name[k],w[k]/base);puts("");return w;
}
int main(int argc,char**argv){
 Data fit,hold;
 vector<string> names;
 for(auto&e:filesystem::directory_iterator(argv[1])){
  string p=e.path().filename();
  if(p.ends_with(".dat")&&(p.find("_ordinary:")!=string::npos||p.find("_dense:")!=string::npos))names.push_back(e.path().string());
 }
 sort(names.begin(),names.end());
 for(auto&f:names)(f.find("study3_")==string::npos?fit:hold).read(f);
 if(hold.groups.empty()||fit.groups.empty())return 1;
 fit.norm();hold.norm();printf("train %zu pairs %zu groups test %zu pairs %zu groups\n",fit.pairs.size(),fit.groups.size(),hold.pairs.size(),hold.groups.size());
 Weight orig{};orig[0]=4;orig[1]=-4*.188;score("base",hold,orig);
 orig[4]=orig[5]=4;score("history",hold,orig);
 auto go=[&](string name,vector<int> take,double value=4.,double reg=.0008){auto w=train(fit,take,value,reg);score(name,hold,w);};
 go("calibrate",{1,4,5});
 go("simple",{1,2,3,4,5,17,18,36});
 go("cumulative",{1,2,4,5,6,7,8,9,10,11,12,17,18,36});
 go("survive",{1,2,4,5,6,7,8,9,10,11,12,17,18,19,20,21,22,23,24,25,26,28,30,31,33,34,35,36,37,38,39,41,42,43});
 go("sparse",{1,4,5,6,7,10,11,18,23,36,43},7.,.006);
 go("smooth",{1,4,5,6,7,10,11,18,23,36,43},3.,.006);
}

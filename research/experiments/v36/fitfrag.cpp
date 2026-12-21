#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <numeric>
#include <random>
#include <string>
#include <vector>
using namespace std;
constexpr int F=26;
using X=array<float,F>;
using W=array<double,F>;
constexpr const char*label[F]={"ratio","first","last","half","loghit","logmiss","hmiss","lmiss","count","max","end","stay","near","move","length","out","in","link","delta","plus","fee","gout","gin","slack","at","mem"};
struct Frame{
 double wt;
 vector<X>X0;vector<int>pos,neg;
};
double dot(const W&w,const X&x){double v=0;for(int i=0;i<F;i++)v+=w[i]*x[i];return v;}
struct Input{
 vector<Frame> data;
 void read(string path){
  FILE*f=fopen(path.c_str(),"rb");if(!f)abort();float h[5];
  while(fread(h,4,5,f)==5){
   auto [g,freq,l,r,n]=h;Frame d;d.wt=freq?sqrt(g)*10:1.;
   d.X0.resize(n);
   for(int i=1;i<n;i++){
    float y;if(fread(&y,4,1,f)!=1||fread(d.X0[i].data(),4,F,f)!=F)abort();
    if(y)d.pos.push_back(i);
    else if(i>=l-12&&i<=r+12)d.neg.push_back(i);
   }
   if(d.pos.size()&&d.neg.size())data.push_back(move(d));
  }
  fclose(f);
 }
};
struct Diff{X x;double w;};
vector<Diff> build(const Input&in){
 vector<Diff> out;mt19937 rng(91326);
 for(auto&d:in.data)for(int i:d.pos)for(int k=0;k<4;k++){
  int j=d.neg[rng()%d.neg.size()];auto &a=d.X0[i],&b=d.X0[j];Diff e;
  for(int z=0;z<F;z++)e.x[z]=a[z]-b[z];
  e.w=d.wt/sqrt(d.pos.size());out.push_back(e);
 }
 return out;
}
void test(const Input&set,const W&w){
 double total=0,auc=0,t25=0,t50=0,t75=0,all=0;
 for(auto&d:set.data){
  double u=d.wt,a=0;vector<pair<double,int>> q;
  for(int i:d.neg)q.push_back({dot(w,d.X0[i]),0});
  for(int i:d.pos){
   q.push_back({dot(w,d.X0[i]),1});
   double x=q.back().first;
   for(int j:d.neg){double z=x-dot(w,d.X0[j]);a+=z>0?1:z==0?.5:0;}
  }
  total+=u;auc+=u*a/d.neg.size()/d.pos.size();
  sort(q.begin(),q.end(),[](auto&a,auto&b){return a.first>b.first;});
  int seen=0;
  for(int k=0;k<int(q.size());k++)if(q[k].second){
   double v=u/d.pos.size();
   t25+=v*(k<.25*q.size());t50+=v*(k<.5*q.size());t75+=v*(k<.75*q.size());seen=k;
  }
  all+=u*(seen<.75*q.size());
 }
 printf(" %.4f %.4f %.4f %.4f %.4f",auc/total,t25/total,t50/total,t75/total,all/total);
}
W fit(const vector<Diff>&pairs,const vector<int>&idx){
 int m=idx.size();W w{};
 for(int p=0;p<12;p++){
  double H[32][32]={},cnt=0;
  for(auto&[x,b]:pairs){
   double y=1./(1.+exp(dot(w,x)));cnt+=b;
   for(int a=0;a<m;a++){
    double v=x[idx[a]]*y*b;H[a][m]+=v;v*=1-y;
    for(int j=0;j<=a;j++)H[a][j]+=v*x[idx[j]];
   }
  }
  for(int i=0;i<m;i++){
   H[i][i]+=.0007*cnt;H[i][m]-=.0007*cnt*w[idx[i]];
   for(int j=0;j<i;j++)H[j][i]=H[i][j];
  }
  for(int i=0;i<m;i++){
   double c=H[i][i];for(int j=i;j<=m;j++)H[i][j]/=c;
   for(int k=0;k<m;k++)if(i!=k){
    double q=H[k][i];for(int j=i;j<=m;j++)H[k][j]-=q*H[i][j];
   }
  }
  double eps=0;for(int i=0;i<m;i++)w[idx[i]]+=H[i][m],eps+=abs(H[i][m]);
  if(eps<1.e-4)break;
 }
 return w;
}
int main(int argc,char**argv){
 vector<string> paths;for(auto&e:filesystem::directory_iterator(argv[1]))if(e.path().extension()==".bits")paths.push_back(e.path());
 sort(paths.begin(),paths.end());
 Input input[2][2];
 for(auto&p:paths){
  string name=filesystem::path(p).filename();
  input[!name.starts_with("study")][name.starts_with("study3_")||name.starts_with("willow3_")].read(p);
 }
 vector<int> all(F);iota(all.begin(),all.end(),0);
 vector<int> limited{0,4,5,6,7,8,17,18,19,20,25};
 vector<int> bare{0,5,6,18,25};
 FILE*fo=fopen("fragility_weights.txt","w");
 auto report=[&](string name,const W&w){
  for(double v:w)fprintf(fo,"%.6f ",v);fprintf(fo,"\n");
  printf("%s",name.c_str());test(input[0][1],w);printf(" |");test(input[1][1],w);puts("");
 };
 W prev{};prev[25]=-1.37;prev[18]=-1;report("previous",prev);
 W freq{};freq[0]=-1;report("freq",freq);
 for(int i=0;i<2;i++){
  auto d=build(input[i][0]);printf("set %d %zu records train %zu test %zu pairs\n",i,input[i][0].data.size(),input[i][1].data.size(),d.size());
  if(d.empty())return 1;
  for(auto tag:{all,limited,bare}){
   auto w=fit(d,tag);report("fit"+to_string(i)+"_"+to_string(tag.size()),w);
   for(int k:tag)printf(" %s=%.3f",label[k],w[k]);puts("");
  }
 }
 fclose(fo);
}

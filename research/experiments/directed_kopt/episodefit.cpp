#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
constexpr int K=24;
using V=array<double,K>;
struct Sample{
 float y,weight,u,v;
 float x[K];
 double dot(const V&w)const{
  double val=0;
  for(int j=0;j<K;j++)val+=w[j]*x[j];
  return val;
 }
};
static_assert(sizeof(Sample)==112);
void add(vector<Sample>&bank,const string&name){
 ifstream f(name,ios::binary|ios::ate);
 if(!f)abort();
 size_t n=f.tellg(),p=bank.size();if(n%sizeof(Sample))abort();
 if(n==0)return;
 bank.resize(p+n/sizeof(Sample));
 f.seekg(0);
 if(!f.read((char*)(bank.data()+p),n))abort();
 for(size_t i=p;i<bank.size();i++)if(bank[i].x[0]!=1||bank[i].y<0||bank[i].y>1||bank[i].weight<1)abort();
}
double softplus(double x){return max(0.,x)+log1p(exp(-abs(x)));}
double prob(double x){return 1./(1.+exp(-x));}
double train_step(const vector<Sample>&bank,const V&w,V&delta){
 double loss=0;
 double H[K][K]={},g[K]={};
 for(auto&q:bank){
  double z=q.dot(w),p=prob(z);
  loss+=(softplus(z)-z*q.y)*q.weight;
  double s=q.weight*(q.y-p);
  double h=q.weight*p*(1.-p);
  for(int i=0;i<K;i++){
   double a=q.x[i];g[i]+=s*a;
   for(int j=0;j<=i;j++)H[i][j]+=h*a*q.x[j];
  }
 }
 for(int i=0;i<K;i++){
  double reg=i?.8:.001;
  H[i][i]+=reg;g[i]-=reg*w[i];loss+=.5*reg*w[i]*w[i];
  for(int j=0;j<i;j++)H[j][i]=H[i][j];
 }
 for(int i=0;i<K;i++){
  double d=1/H[i][i];if(!(d>0&&isfinite(d)))abort();
  for(int j=i;j<K;j++)H[i][j]*=d;
  g[i]*=d;
  for(int r=0;r<K;r++)if(r!=i){
   double h=H[r][i];g[r]-=h*g[i];
   for(int j=i;j<K;j++)H[r][j]-=h*H[i][j];
  }
 }
 copy_n(g,K,delta.begin());
 return loss;
}
V fit(){
 vector<Sample>bank;
 string name;while(cin>>name)add(bank,name);
 if(bank.empty())abort();
 V w{},step{},best{};double low=1.e100;
 w[0]=.1;w[1]=1.;
 cerr<<"training examples "<<bank.size()<<endl;
 for(int i=0;i<16;i++){
  double L=train_step(bank,w,step);
  if(!isfinite(L))abort();
  cerr<<"iteration "<<i<<" loss "<<fixed<<L<<endl;
  if(L>=low-1.e-5)break;
  low=L;best=w;
  for(double scale=1.;scale>1.e-6;scale*=.5){
   V candidate=w;
   for(int j=0;j<K;j++)candidate[j]+=step[j]*scale;
   double test=0;
   for(auto&t:bank){
    double z=t.dot(candidate);
    test+=(softplus(z)-z*t.y)*t.weight;
   }
   for(int j=0;j<K;j++)test+=.5*(j?.8:.001)*candidate[j]*candidate[j];
   if(test<L){w=candidate;break;}
  }
 }
 for(int j=0;j<K;j++)printf("%.8g%c",best[j],j==K-1?'\n':' ');
 return best;
}
void test(const V&model){
 string file;
 while(cin>>file){
  vector<Sample> bank;add(bank,file);
  vector<int>rows[505];
  for(int i=0;i<int(bank.size());i++){
   auto&t=bank[i];if(t.weight!=1)abort();
   rows[int(t.u)].push_back(i);
  }
  for(int method=0;method<5;method++){
   double total=0,one=0,five=0,ten=0,brier=0,logsum=0,seen=0,hit=0;
   vector<double>key(bank.size());
   for(int i=0;i<int(bank.size());i++){
    auto&t=bank[i];auto*x=t.x;
    double v=method==0?x[4]+.0001*x[2]:method==1?x[5]+.0001*x[2]:method==2?x[1]:method==3?t.dot(model):x[2]+.35*x[4];
    key[i]=v;
    if(method==2||method==3){
     double p=method==2?x[2]:prob(v),target=t.y;
     brier+=(p-target)*(p-target);
     logsum-=target*log(max(1.e-12,p))+(1.-target)*log(max(1.e-12,1.-p));
     if(p>.5)seen++,hit+=target;
    }
   }
   for(auto&r:rows){
    if(r.empty())continue;
    auto order=[&](int i,int j){return key[i]>key[j];};
    partial_sort(r.begin(),r.begin()+min(10,(int)r.size()),r.end(),order);
    for(int j=0;j<int(r.size());j++){
     double y=bank[r[j]].y;
     total+=y;
     if(!j)one+=y;
     if(j<5)five+=y;
     if(j<10)ten+=y;
    }
   }
   if(!(total>0))abort();
   printf("%s,%d,%.4f,%.8f,%.8f,%.8f,%.8f,%.8f,%.8f,%.8f\n",file.c_str(),method,total,one,five,ten,brier,logsum,seen,hit);
  }
 }
}
int main(int argc,char**argv){
 if(argc==1)fit();
 else{
  V w{};
  ifstream file(argv[1]);
  for(auto&v:w)if(!(file>>v))abort();
  test(w);
 }
}

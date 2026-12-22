// Conditional choice model on randomized opportunities. Index zero is the
// successful choice. The five controls were drawn without replacement.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
#include <filesystem>
using namespace std;
constexpr int K=36,S=6;
struct Example{int arm,installed,held,late;float fraction,delta,oldRank,age;float x[S][K];};
using Vec=array<double,K>;
using Mat=array<Vec,K>;
using Data=vector<Example>;
using Id=vector<int>;
using Set=vector<const Example*>;
const Id original={0},reduced={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,17,20,21,32,33,34},
 compact={0,4,6,9,10,12,20,22,23,26,27,33},lean={0,4,6,9,12,20,26,33};
Id complete;
Data load(string folder){
 Data all;all.reserve(300000);
 vector<string> names;
 for(auto &x:filesystem::directory_iterator(folder))if(x.path().extension()==".samples")names.push_back(x.path().string());
 assert(names.size()==25);sort(names.begin(),names.end());
 int clipped[K]={};
 long shortRec=0,n=0,n0=0,count=0;
 for(string &s:names){
  ifstream in(s,ios::binary);Example e;
  while(in.read((char*)&e,sizeof e)){
   assert(e.fraction>=.01&&e.fraction<=1.&&e.oldRank>=0&&e.oldRank<24);
   for(auto &x:e.x)for(int j=0;j<K;j++){
    float&y=x[j];
    assert(isfinite(y));
    float low=j==0?14.f:5.f,high=j==0?14.f:5.f;
    clipped[j]+=abs(y)>high;
    if(!j||j==4||j==5||j==6||j==28)y=clamp(y,-low,high);
   }
   n++;shortRec+=e.held;n0+=e.installed;count+=e.late;
   all.push_back(e);
  }
  assert(in.eof()&&in.gcount()==0);
 }
 cout<<folder<<" n installed after128 after1152 "<<n<<" "<<n0<<" "<<shortRec<<" "<<count<<endl;
 cout<<"winsor";for(int j:{0,4,5,6,28})cout<<" "<<j<<"="<<clipped[j];cout<<endl;
 return all;
}
Set select(const Data&d,int label,int arm=-1,int era=-1){
 Set keep;
 for(auto &e:d){
  if(arm>=0&&e.arm!=arm)continue;
  if(era>=0&&int(e.fraction>=.53)!=era)continue;
  if(label==1&&!e.installed)continue;
  if(label==2&&(!e.held||!e.installed))continue;
  if(label==3&&(!e.late||!e.installed))continue;
  if(label==4&&e.delta<0)continue;
  keep.push_back(&e);
 }
 return keep;
}
double dot(const Vec&a,const Vec&b,const Id&idx){
 double y=0;for(int j:idx)y+=a[j]*b[j];return y;
}
Vec fit(Set data,const Id&idx){
 const double ridge=.0016;
 if(data.size()>27000){
  Set small;for(int i=0;i<27000;i++)small.push_back(data[i*data.size()/27000]);
  swap(data,small);
 }
 Vec scale{},b{},g{};Mat H{};
 for(auto e:data)for(int k=1;k<S;k++)for(int j:idx){double z=e->x[0][j]-e->x[k][j];scale[j]+=z*z;}
 for(int j:idx){scale[j]=1./max(.1,sqrt(scale[j]/(2*(S-1)*data.size())));H[j][j]=1;}
 auto calc=[&](const Vec&beta,Vec&grad){
  double loss=0;
  Vec raw{};grad={};
  for(int j:idx)raw[j]=beta[j]*scale[j];
  for(auto e:data){
   double q[S]={};double best=0,full=0;
   for(int k=0;k<S;k++){
    double a=0;for(int j:idx)a+=raw[j]*e->x[k][j];
    best=k?max(best,a):a;q[k]=a;
   }
   loss+=best-q[0];
   for(double&u:q)full+=u=exp(u-best);
   loss+=log(full);
   for(int k=0;k<S;k++){
    double v=q[k]/full-(k==0);for(int j:idx)grad[j]+=v*e->x[k][j];
   }
  }
  loss/=data.size();
  for(int j:idx){grad[j]=scale[j]*grad[j]/data.size()+ridge*beta[j];loss+=.5*ridge*beta[j]*beta[j];}
  return loss;
 };
 double obj=calc(b,g);
 for(int iter=0;iter<33;iter++){
  Vec step{},bt{},gt{},y{},v{};
  for(int i:idx)step[i]=-dot(H[i],g,idx);
  double rate=1,trial;
  while(true){
   for(int i:idx)bt[i]=b[i]+rate*step[i];
   trial=calc(bt,gt);
   if(trial<=obj+.0001*rate*dot(step,g,idx)||rate<1e-7)break;
   rate*=.5;
  }
  for(int i:idx){y[i]=gt[i]-g[i];step[i]*=rate;}
  if(obj-trial<1e-8)break;
  b=bt;g=gt;obj=trial;
  for(int i:idx)v[i]=dot(H[i],y,idx);
  double a=dot(step,y,idx),c=dot(y,v,idx);
  if(a<1e-11)break;
  for(int i:idx)for(int j:idx)H[i][j]+=((1+c/a)*step[i]*step[j]-v[i]*step[j]-step[i]*v[j])/a;
 }
 for(int i:idx)b[i]*=scale[i];
 return b;
}
void report(const Set&data,const Vec&b){
 double total=0,top=0,win=0,rank=0;
 for(auto e:data){
  double score[S],best=-1e20;
  for(int k=0;k<S;k++){
   double z=0;for(int j=0;j<K;j++)z+=b[j]*e->x[k][j];
   best=max(best,z);score[k]=z;
  }
  double sum=0,pos=0;
  for(double a:score){sum+=exp(a-best);pos+=a>score[0];}
  total+=best-score[0]+log(sum);top+=pos==0;win+=pos<2;rank+=pos;
 }
 double n=data.size();
 printf(" %d %.5f %.4f %.4f %.4f",int(n),total/n,top/n,win/n,rank/n);
}
int main(int ac,char**av){
 assert(ac==3);complete.resize(K);iota(complete.begin(),complete.end(),0);
 Data u=load(av[1]),v=load(av[2]);
 for(int f=0;f<2;f++){
  auto &tr=f?u:v,&te=f?v:u;
  for(int label:{0,2,3}){
   auto a=select(tr,label),q=select(te,label),h=select(te,2);
   int model=0;
   for(auto idx:{original,lean,compact,reduced,complete}){
    if(label!=2&&(idx==reduced||idx==compact))continue;
    auto b=fit(a,idx);
    printf("fit %d %d %d %d |",f,label,int(idx.size()),model++);
    report(q,b);
    printf(" |");report(h,b);printf("\n");
    printf("beta %d %d %d",f,label,int(idx.size()));for(double a:b)printf(" %.6f",a);printf("\n");fflush(stdout);
   }
  }
  for(int arm=0;arm<=1;arm++){
   auto tr0=select(tr,2,arm),te0=select(te,2,arm);
   auto b=fit(tr0,compact),prev=fit(tr0,original);
   printf("arm %d %d",f,arm);report(te0,prev);printf(" |");report(te0,b);printf("\n");
   printf("armcoef %d %d",f,arm);for(double a:b)printf(" %.6f",a);printf("\n");fflush(stdout);
  }
 }
}

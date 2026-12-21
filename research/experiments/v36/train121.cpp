// Fit a binary chain by its normalized likelihood on whole held-in sequences.
#include <array>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <algorithm>
#include <random>
using namespace std;
constexpr int F=16;
using Vec=array<double,F>;
struct Row{
 float y,x[F];
 bool label()const{return (int(y)&3)==3;}
};
struct Trace{int id,group,phase;vector<Row> x;};
vector<Trace> train,check;
double dot(const Vec&u,const Vec&v,int n=F){
 double z=0;for(int j=0;j<n;j++)z+=u[j]*v[j];return z;
}
double single(const Row&a,const Vec&u,int n){
 double z=0;
 for(int j=0;j<min(n,14);j++)z+=a.x[j]*u[j];
 return z;
}
double pairScore(const Row&a,const Vec&u,int n){return n<=14?0.:u[14]+u[15]*a.x[15];}
double sequence(const vector<Row>&x,const Vec&u,int n,Vec&g,double*q){
 int m=x.size();double p[512],couple[512],cost=0,previous=0;
 for(int i=0;i<m;i++){
  double a=single(x[i],u,n),b=pairScore(x[i],u,n);
  if(fabs(a)>48||fabs(b)>35)return 1.e30;
  double z=exp(a)*(1-previous+previous*(couple[i]=exp(b)));
  previous=p[i]=z/(1.+z);
  cost+=log1p(z)-x[i].label()*(a+b*(i&&x[i-1].label()));
 }
 double next=0.;
 for(int i=m-1;i>=0;i--){
  double both=0;
  if(i+1<m){
   double z=p[i]*couple[i+1];
   both=next*z/((1.-p[i])+z);
   if(n>14){
    double delta=both-(x[i].label()&&x[i+1].label());
    g[14]+=delta;
    g[15]+=delta*x[i+1].x[15];
   }
  }
  next=q[i]=p[i]*(1-next)+both;
  for(int j=0;j<min(n,14);j++)g[j]+=(next-x[i].label())*x[i].x[j];
 }
 return cost;
}
double loss(const Vec&u,int n,Vec&g){
 g={};double q[512],z=0;size_t count=0;
 for(const auto&t:train){z+=sequence(t.x,u,n,g,q);count+=t.x.size();}
 z/=count;
 for(int j=0;j<n;j++){
  double penalty=j==0?1.e-7:.00014;
  z+=.5*penalty*u[j]*u[j];g[j]=g[j]/count+penalty*u[j];
 }
 return z;
}
Vec fit(int n){
 Vec u{},g{},h[F]={};double f=loss(u,n,g);
 for(int j=0;j<n;j++)h[j][j]=5.;
 for(int k=0;k<240;k++){
  if(dot(g,g,n)<1.e-15)break;
  Vec d{},v{},c{};
  for(int j=0;j<n;j++)d[j]=-dot(h[j],g,n);
  double eta=1.,slope=dot(d,g,n);assert(slope<0);
  double y;
  while(true){
   for(int j=0;j<n;j++)v[j]=u[j]+eta*d[j];
   y=loss(v,n,c);
   if(y<=f+eta*.0001*slope)break;
   eta*=.5;assert(eta>1.e-12);
  }
  Vec s{},p{},r{};
  for(int j=0;j<n;j++)s[j]=v[j]-u[j],p[j]=c[j]-g[j];
  for(int j=0;j<n;j++)r[j]=dot(h[j],p,n);
  double denom=dot(p,s,n);
  u=v;g=c;f=y;
  if(denom<1.e-17)break;
  double a=1.+dot(p,r,n)/denom;
  for(int j=0;j<n;j++)for(int i=0;i<n;i++)
   h[j][i]+=(a*s[i]*s[j]-r[i]*s[j]-r[j]*s[i])/denom;
 }
 fprintf(stderr,"training %d loss %.9g grad %.6g\n",n,f,sqrt(dot(g,g,n)));
 assert(dot(g,g,n)<3.e-9);return u;
}
void verify(){
 mt19937 rng(46271);
 uniform_real_distribution<double>d(-1.,1.);
 long long paths=0;
 for(int test=0;test<300;test++){
  int m=1+rng()%11;
  vector<Row>x(m);
  for(auto&a:x){a.y=rng()%8;for(float&v:a.x)v=d(rng);a.x[0]=a.x[14]=1;}
  Vec u{},g{};for(double&a:u)a=d(rng);
  double den=0,num=0,exact[512]={},q[512];
  double z=sequence(x,u,F,g,q);
  for(int mask=0;mask<(1<<m);mask++){
   double w=0;bool ok=true;
   for(int i=0;i<m;i++){
    bool one=mask>>i&1;ok&=one==x[i].label();
    if(one)w+=single(x[i],u,F)+(i&&(mask>>(i-1)&1)?pairScore(x[i],u,F):0.);
   }
   ++paths;double p=exp(w);den+=p;if(ok)num=p;
   for(int i=0;i<m;i++)if(mask>>i&1)exact[i]+=p;
  }
  assert(abs(log(den/num)-z)<1.e-9);
  for(int i=0;i<m;i++)assert(abs(exact[i]/den-q[i])<1.e-9);
  for(int j=0;j<F;j++){
   Vec a=u,b=u,tmp{};a[j]+=1.e-5;b[j]-=1.e-5;
   double za=sequence(x,a,F,tmp,q),zb=sequence(x,b,F,tmp,q);
   assert(abs(g[j]-(za-zb)/2.e-5)<1.e-8);
  }
 }
 fprintf(stderr,"Verified 300 chains, %lld outcomes and 4800 derivatives\n",paths);
}
int main(int argc,char**argv){
 verify();assert(argc==3);
 FILE*f=fopen(argv[1],"rb"),*weights=fopen(argv[2],"w");assert(f&&weights);
 static_assert(sizeof(Row)==17*4);
 while(1){
  int h[4];size_t got=fread(h,4,4,f);if(!got)break;assert(got==4);
  Trace t{h[0],h[1],h[2],{}};int n=h[3];assert(n>=1&&n<505);t.x.resize(n);
  assert(fread(t.x.data(),sizeof(Row),n,f)==size_t(n));
  for(const auto &row:t.x) for(float value:row.x)assert(isfinite(value)&&fabs(value)<=2.001);
  (t.group<=14?train:check).push_back(move(t));
 }
 fclose(f);assert(train.size()+check.size()==672&&check.size()>200);
 printf("id,group,phase,model,n,positives,loss,marginal,topk,recall,both,own,other,unanimous\n");
 for(int j:{-3,-2,-1,5,14,16}){
  Vec w{};
  if(j>0){
   w=fit(j);
   fprintf(weights,"%d",j);for(double v:w)fprintf(weights,",%.12g",v);
   fprintf(weights,"\n");fflush(weights);
  }
  for(auto&t:check){
   int n=t.x.size(),k=n/10,m=0;double total=0,logloss=0,q[512];int idx[512];
   if(j>0){Vec grad{};total=sequence(t.x,w,j,grad,q);}
   for(int i=0;i<n;i++){
    auto&r=t.x[i];
    idx[i]=i;m+=r.label();
    if(j<0)q[i]=j==-1?r.x[8]:j==-2?-r.x[2]:r.x[7];
    else logloss-=log(max(1.e-14,r.label()?q[i]:1.-q[i]));
   }
   partial_sort(idx,idx+k,idx+n,[&](int a,int b){return q[a]>q[b]||(q[a]==q[b]&&a<b);});
   int both=0,own=0,other=0,unanimous=0;
   for(int a=0;a<k;a++){
    int y=t.x[idx[a]].y;
    both+=(y&3)==3;own+=y&1;other+=(y>>1)&1;unanimous+=y==7;
   }
   printf("%d,%d,%d,%d,%d,%d,%.11g,%.11g,%d,%.11g,%.11g,%.11g,%.11g,%.11g\n",
     t.id,t.group,t.phase,j,n,m,total/n,logloss/n,k,double(both)/max(1,m),double(both)/k,double(own)/k,double(other)/k,double(unanimous)/k);
  }
 }
 fclose(weights);
}

#include <algorithm>
#include <array>
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cassert>
#include <vector>
using namespace std;
constexpr int F=36;
using Coef=array<double,F>;
using Vec=array<float,F>;
struct Item{float y;Vec a;};
struct Group{int first,n;double w;};
struct Data{
 vector<Group> groups;vector<Item> vals;double sum=0;
 explicit Data(const char*path){
  FILE*p=fopen(path,"rb");assert(p);fseek(p,0,SEEK_END);
  vals.reserve(ftell(p)/sizeof(Item)+1);rewind(p);
  int n;
  while(fread(&n,sizeof(n),1,p)==1){
   assert(n>1&&n<=28);
   int start=vals.size();vals.resize(start+n);
   if(int(fread(vals.data()+start,sizeof(Item),n,p))!=n)abort();
   double t=0;
   for(int i=start;i<start+n;i++)t+=vals[i].y;
   groups.push_back({start,n,t});sum+=t;
  }
  fclose(p);printf("groups %lu items %lu weight %.0f\n",groups.size(),vals.size(),sum);
 }
};
double dot(const Coef&a,const Coef&b){
 double v=0;for(int i=0;i<F;i++)v+=a[i]*b[i];return v;
}
Coef minus1(const Coef&a,const Coef&b){
 Coef v;for(int i=0;i<F;i++)v[i]=a[i]-b[i];return v;
}
Coef add(const Coef&a,const Coef&b,double m){
 Coef v;for(int i=0;i<F;i++)v[i]=a[i]+m*b[i];return v;
}
struct Fit{
 const Data&t;const Data&v;
 Coef scale{},beta{},g{};
 vector<int>idx;
 double ridge=.00046;
 Fit(const Data&T,const Data&V,vector<int>keys):t(T),v(V),idx(keys){
  double count=0;
  for(auto gr:t.groups){
   Coef a{},b{};
   for(int i=gr.first;i<gr.first+gr.n;i++){
    auto&x=t.vals[i].a;
    for(int j=0;j<F;j++)a[j]+=x[j],b[j]+=x[j]*double(x[j]);
   }
   for(int j=0;j<F;j++)scale[j]+=max(0.,b[j]-a[j]*a[j]/gr.n);count+=gr.n;
  }
  Coef z{};
  for(int j:idx)z[j]=1./sqrt(max(0.0004,scale[j]/count));
  scale=z;
 }
 Coef raw(const Coef&b){
  Coef w;for(int j=0;j<F;j++)w[j]=b[j]*scale[j];return w;
 }
 double eval(const Data&data,const Coef&coef,Coef&gradient,bool report=false){
  Vec b;for(int j=0;j<F;j++)b[j]=coef[j];
  double total=0,rr=0,top1=0,top3=0,top5=0,top9=0,rank=0;
  gradient.fill(0);
  for(const auto&gr:data.groups){
   double q[28],h=-1e30,p[28],sum=0;
   auto vs=data.vals.data()+gr.first;
   for(int i=0;i<gr.n;i++){
    auto&x=vs[i].a;
    float y=0;for(int j=0;j<F;j++)y+=b[j]*x[j];
    q[i]=y;h=max(h,q[i]);
   }
   for(int i=0;i<gr.n;i++)sum+=p[i]=exp(q[i]-h);
   total+=gr.w*log(sum);
   double c=gr.w/sum;
   for(int i=0;i<gr.n;i++){
    auto&r=vs[i];
    total-=r.y*(q[i]-h);
    if(!report){
     double d=p[i]*c-r.y;
     for(int j=0;j<F;j++)gradient[j]+=d*r.a[j];
    }else if(r.y){
     int l=1;for(int j=0;j<gr.n;j++)l+=q[j]>q[i]||(q[j]==q[i]&&j<i);
     rank+=l*r.y;rr+=r.y/l;top1+=r.y*(l==1);top3+=r.y*(l<=3);top5+=r.y*(l<=5);top9+=r.y*(l<=9);
    }
   }
  }
  total/=data.sum;
  if(report)printf(" CE %.5lf rank %.4lf rr %.4lf top1/3/5/9 %.2lf %.2lf %.2lf %.2lf\n",total,rank/data.sum,rr/data.sum,100*top1/data.sum,100*top3/data.sum,100*top5/data.sum,100*top9/data.sum);
  for(int j=0;j<F;j++)gradient[j]=gradient[j]*scale[j]/data.sum;
  return total;
 }
 double fun(Coef b,Coef&g){
  double ce=eval(t,raw(b),g);
  for(int j=0;j<F;j++)g[j]+=ridge*b[j];
  return ce+.5*ridge*dot(b,b);
 }
 void run(){
  Coef H[F]{};
  for(int j:idx)H[j][j]=1.;
  double val=fun(beta,g);
  int n=0;
  for(;n<42&&dot(g,g)>1e-10;n++){
   Coef d{};for(int j=0;j<F;j++)d[j]=-dot(H[j],g);
   double slope=dot(g,d);
   if(slope>=0)break;
   double alpha=1,nv;
   Coef nb,ng;
   do{
    nb=add(beta,d,alpha);
    nv=fun(nb,ng);alpha*=.5;
   }while(alpha>1e-4&&nv>val+.001*alpha*slope);
   if(nv>=val)break;
   Coef s=minus1(nb,beta),y=minus1(ng,g);
   double ys=dot(y,s);
   if(ys>1e-10){
    Coef hy;for(int i=0;i<F;i++)hy[i]=dot(H[i],y);
    double v=(1.+dot(hy,y)/ys)/ys;
    for(int i=0;i<F;i++)for(int j=0;j<F;j++)H[i][j]+=v*s[i]*s[j]-(s[i]*hy[j]+hy[i]*s[j])/ys;
   }
   beta=nb;g=ng;val=nv;
  }
  printf("iter %d train %.6lf hold",n,val);
  auto b=raw(beta);eval(v,b,g,true);
  for(int j:idx)printf("%d=%.5lf ",j,b[j]);puts("");fflush(stdout);
 }
};
int main(int argc,char**argv){
 Data t(argv[1]),v(argv[2]);
 vector<int> all;for(int j=0;j<F;j++)all.push_back(j);
 vector<int> simple={0,1,2,3,4,7,8,9,10,11,12,13,14,15,16};
 vector<int> mainset={0,1,2,3,4,7,8,11,12,13,14,15,17,18,19,20,21,22,24,26,28,29,31,32,34};
 vector<int> tiny={0,1,3,4,7,8,11,12,19,21,22,24,26,32};
 int m=atoi(argv[3]);
 vector<int> idx=m==0?simple:m==1?all:m==2?mainset:tiny;
 Fit f(t,v,idx);
 if(m==0){
  Coef w{},g{};w[0]=.72;w[1]=.28;w[3]=-.15;
  for(auto&x:w)x*=10;
  printf("static");f.eval(v,w,g,true);
  w={};w[0]=3.02;w[1]=1.9;w[2]=-1.16;w[3]=-1.37;w[4]=-1.18;w[7]=-2.3;w[8]=-.55;
  w[9]=-.16;w[10]=.41;w[11]=-.94;w[12]=-.7;w[13]=-1.46;w[14]=-.45;w[15]=-.29;w[16]=.28;
  printf("rerank approximation");f.eval(v,w,g,true);
 }
 f.run();
}

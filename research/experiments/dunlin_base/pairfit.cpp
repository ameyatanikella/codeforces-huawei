// Conditional logistic regression over pairs of counterfactual paths.
// Keep entire input instances together for validation, and weight by input.
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
using namespace std;
constexpr int D=29;
using Vec=array<double,D>;
struct Trial{
 float x[D],ok,value,calls,real;
};
struct Sample{
 float frac,heat,depth,room;
 Trial a,b;
};
struct Row{
 Vec x;
 double quality,success,calls,beta;
 int fold;
};
vector<Row>rows;
double dot(const Vec&a,const Vec&b){
 double z=0;for(int i=0;i<D;i++)z+=a[i]*b[i];return z;
}
Vec fit(int fold,int mode,int simple){
 Vec w{};
 for(int step=0;step<9;step++){
  double H[D][D+1]={};
  for(const auto&r:rows)if(fold<0||r.fold!=fold){
   double t=(mode==0?r.success:mode==1?r.quality:r.quality-.024*r.calls);
   if(!t)continue;
   double z=clamp(dot(w,r.x),-30.,30.);
   double pred=1./(1.+exp(-z));
   double p=(double(t>0)-pred)*abs(t)*r.beta;
   double v=pred*(1-pred)*abs(t)*r.beta;
   for(int j=0;j<D;j++){
    if(!r.x[j])continue;
    double q=v*r.x[j];H[j][D]+=r.x[j]*p;
    for(int k=0;k<=j;k++)H[j][k]+=q*r.x[k];
   }
  }
  for(int i=0;i<D;i++){
   double penalty=.00014;
   if(simple){
    bool keep=i==0||i==1||i==3||i==4||i==6||i==8||i==9||i==10||i==16||i==19||i==25||i==27;
    if(!keep)penalty=1e6;
   }
   H[i][i]+=penalty;H[i][D]-=w[i]*penalty;
   for(int k=0;k<i;k++)H[k][i]=H[i][k];
  }
  for(int i=0;i<D;i++){
   double d=H[i][i];for(int k=i;k<=D;k++)H[i][k]/=d;
   for(int j=0;j<D;j++)if(j!=i){
    double g=H[j][i];for(int k=i;k<=D;k++)H[j][k]-=g*H[i][k];
   }
  }
  double err=0;
  for(int i=0;i<D;i++){double d=H[i][D];err+=d*d;w[i]+=d;}
  if(err<1.e-9)break;
 }
 return w;
}
int main(int argc,char**argv){
 for(int f=1;f<argc;f++){
  FILE *in=fopen(argv[f],"rb");if(!in)return 1;
  int start=rows.size();
  Sample s;
  while(fread(&s,sizeof s,1,in)==1){
   Row r;
   for(int k=0;k<D;k++)r.x[k]=s.a.x[k]-s.b.x[k];
   auto quality=[](Trial v){
    if(v.ok!=0&&v.ok!=1)abort();
    return double(v.ok)*(.25+min(.55f,v.value));
   };
   if(s.a.x[0]+1.e-5<s.b.x[0])abort();
   r.success=s.a.ok-s.b.ok;r.quality=quality(s.a)-quality(s.b);
   r.calls=s.a.calls-s.b.calls;r.fold=(f-1)%5;
   rows.push_back(r);
  }
  fclose(in);
  double count=rows.size()-start;
  for(int k=start;k<int(rows.size());k++)rows[k].beta=1./count;
 }
 printf("n %zu size %d\n",rows.size(),int(sizeof(Sample)));
 for(int m=0;m<3;m++)for(int simple=0;simple<=1;simple++){
  Vec w[5];for(int k=0;k<5;k++)w[k]=fit(k,m,simple);
  double s=0,q=0,e=0,total=0,turn=0,s0=0,q0=0,e0=0,oracle=0,choose=0;
  double gain[5]={},time[5]={};
  for(const auto&r:rows){
   total+=r.beta;
   s0+=r.beta*r.success;
   q0+=r.beta*r.quality;
   e0+=r.beta*r.calls;
   oracle+=r.beta*max(0.,-r.success);
   if(dot(w[r.fold],r.x)<-1.e-6){
    s-=r.beta*r.success;q-=r.beta*r.quality;e-=r.beta*r.calls;
    turn+=r.beta;
    gain[r.fold]-=r.beta*r.quality;time[r.fold]-=r.beta*r.calls;
    choose+=r.beta*(r.x[27]>0);
   }
  }
  if(!m&&!simple)printf("first - second: success %.4f value %.4f work %.4f, possible extra %.4f\n",s0/total,q0/total,e0/total,oracle/total);
  printf("model %d %d reversal %.4f from_memo %.4f success %+.4f value %+.4f work %+.4f gains",m,simple,turn/total,choose/total,s/total,q/total,e/total);
  for(double x:gain)printf(" %.4f",5*x/total);
  puts("");
  Vec v=fit(-1,m,simple);
  printf("coeff %d %d",m,simple);
  for(double x:v)printf(" %.6f",x);
  puts("");fflush(stdout);
 }
}

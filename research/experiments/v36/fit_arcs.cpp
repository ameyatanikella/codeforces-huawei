#include <algorithm>
#include <array>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <numeric>
using namespace std;
constexpr int K=37;
using V=array<double,K>;
struct Row{float x[K],wt,same,base,orig,rank,inc;};
struct Group{int p,z,t;};
vector<Row> entries;
vector<Group> train,test;
int target=0;
const char* names[]={"edge","weak","regret","excess","quality","curr","fallen","root","price1","price5","taxes","far","close","near","reversed","du","dv","du0","dv0","win","forced","moveu","movev","lower","side","bad","vw","uw","vrel","urel","top","in","rankout","rankin","dout","din","life"};
double dot(const V&a,const V&b){return inner_product(a.begin(),a.end(),b.begin(),0.);}
double score(const V&a,const Row&b){
 double s=0;for(int i=0;i<K;i++)s+=a[i]*b.x[i];return s;
}
void add(V&a,const V&b,double c){for(int i=0;i<K;i++)a[i]+=c*b[i];}
double loss(const V&w,V&g,const V&mask){
 double y=0,v=1.e-3;g={};double count=0;
 for(auto [i,n,t]:train){
  double top=-1e90,scale=0,q[505],sum=0;
  for(int j=0;j<n;++j){
   auto&r=entries[i+j];q[j]=score(w,r);
   scale+=target==0?r.wt:r.same;top=max(top,q[j]);
  }
  if(scale==0)continue;
  for(int j=0;j<n;++j){
   auto&r=entries[i+j];
   double f=q[j]-top;
   y-=f*(target==0?r.wt:r.same);
   sum+=q[j]=exp(f);
  }
  y+=scale*log(sum);count+=scale;
  for(int j=0;j<n;j++){
   auto&r=entries[i+j];double e=scale*q[j]/sum-(target==0?r.wt:r.same);
   for(int h=0;h<K;h++)g[h]+=r.x[h]*e;
  }
 }
 for(int h=0;h<K;h++)g[h]=mask[h]*(g[h]/count+v*w[h]);
 return y/count+.5*v*dot(w,w);
}
V trainModel(V use){
 V w={},g={},W={},G={};
 array<V,K> H;
 for(int i=0;i<K;i++){H[i]={};H[i][i]=2.;}
 double f=loss(w,g,use);
 for(int n=0;n<62;n++){
  V d={},s={},y={};for(int i=0;i<K;i++)d[i]=-dot(H[i],g);
  double t=1,nf;
  for(;;){
   W=w;add(W,d,t);nf=loss(W,G,use);
   if(nf<=f+1.e-5*t*dot(g,d)||t<1.e-4)break;
   t*=.5;
  }
  s=W;add(s,w,-1.);y=G;add(y,g,-1.);
  V h;for(int i=0;i<K;i++)h[i]=dot(H[i],y);
  double num=dot(y,s);
  if(num<1e-11)break;
  double beta=(num+dot(y,h))/(num*num);
  for(int i=0;i<K;i++)for(int j=0;j<K;j++)
   H[i][j]+=beta*s[i]*s[j]-(s[i]*h[j]+s[j]*h[i])/num;
  f=nf;w=W;g=G;
  if(n%10==0)fprintf(stderr,"fit %d %.7f\n",n,f);
  if(dot(g,g)<1.e-10)break;
 }
 return w;
}
void report(const V&w,int col){
 for(int t:{15,55,86}){
  double correct[15][5]={},total=0;
  for(auto [i,n,f]:test)if(t==f){
   double val[505];for(int j=0;j<n;j++)val[j]=score(w,entries[i+j]);
   for(int j=0;j<n;j++){
    auto&r=entries[i+j];double y=col?r.same:r.wt;if(y<=0)continue;
    int rank=1;
    for(int b=0;b<n;b++)if(val[b]>val[j])rank++;
    int ranks[5]={int(r.orig),int(r.base),int(r.rank),rank,int(min(r.rank,r.inc))};
    int k=0;
    total+=y;
    for(int r:ranks){
     correct[k][0]+=y*(r<=1);correct[k][1]+=y*(r<=5);correct[k][2]+=y*(r<=12);
     correct[k][3]+=y*(r<=24);correct[k][4]+=y/r;k++;
    }
   }
  }
  printf("target=%d phase=%d n=%.1f |static rank fresh model dual 1/5/12/24/mrr%%  ",col,t,total);
  for(int i=0;i<5;i++){printf(" |");for(double s:correct[i])printf(" %.1f",100*s/max(1.,total));}
  puts("");
 }
}
int main(int argc,char**argv){
 entries.reserve(3800000);
 for(int i=1;i<argc;i++){
  string s=argv[i];auto m=s.find("_N");if(m==string::npos)return 2;
  int prof=stoi(s.substr(m-2,2));
  bool held=prof%4==2;
  FILE*f=fopen(argv[i],"rb");if(!f)return 3;
  int v;
  while(fread(&v,4,1,f)){
   int n=v%1000,pos=entries.size();
   if(n<=0||n>=505)return 4;
   entries.resize(pos+n);if(fread(&entries[pos],sizeof(Row),n,f)!=size_t(n))return 5;
   double q=0;
   for(int j=pos;j<pos+n;j++){
    entries[j].x[K-1]*=1./16;q+=entries[j].same+entries[j].wt;
   }
   if(q>0)(held?test:train).push_back({pos,n,v/1000});else entries.resize(pos);
  }
  fclose(f);
 }
 printf("rows=%zu train=%zu test=%zu\n",entries.size(),train.size(),test.size());
 for(int ns=0;ns<3;ns++){
  V a={};if(ns)a.fill(1.);else for(int j:{0,2,3,6,8,11,12,14,15,16,19,21,22,23,24,25,30,36})a[j]=1.;
  target=ns==2;
  auto w=trainModel(a);
  for(int j=0;j<K;j++)if(a[j])printf("%s=%+.3f ",names[j],w[j]);
  puts("");for(auto z:w)printf("%.6g,",z);puts("");
  report(w,0);report(w,1);fflush(stdout);
 }
}

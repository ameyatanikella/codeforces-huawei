#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <vector>
#include <numeric>
#include <random>
#include <cstring>
#include <string>
using namespace std;
const int D=30;
struct Vec{float z[D];};
struct G{int idx,m,b,r;};
int main(int argc,char**argv){
 vector<Vec>x;vector<G>g;mt19937 r(73059);x.reserve(3000000);
 int from=getenv("FROM")?atoi(getenv("FROM")):0,until=getenv("UNTIL")?atoi(getenv("UNTIL")):6;
 double w[D]={},h[D]={};
 int mode=atoi(getenv("MODEL")?getenv("MODEL"):"0"),epochs=atoi(getenv("EPOCHS")?getenv("EPOCHS"):"8");
 bool yes[D]={};
 if(mode==0){fill_n(yes,D,true);yes[2]=false;}
 if(mode==1)for(int a:{0,3,4,9,10,11,12,14,16,17,18,19,20,24,29})yes[a]=true;
 if(mode==2)for(int a:{0,1,3,4,5,6,7,8,11,22,29})yes[a]=true;
 if(mode==3)for(int a:{0,5,6,9,10,12,14,16,18,19,20,24,29})yes[a]=true;
 if(mode==4)for(int a:{0,3,4,9,10,11,14,16,18,19})yes[a]=true;
 for(int a=1;a<argc;a++){
  FILE*f=fopen(argv[a],"rb");int m[4];
  if(!f)return 1;
  while(fread(m,4,4,f)==4){
   int j=(int)x.size();
   if(m[0]<from||m[0]>until){fseek(f,sizeof(Vec)*m[2],SEEK_CUR);continue;}
   g.push_back({j,m[2],m[1],m[3]});
   if(m[2]>64)return 1;
   x.resize(j+m[2]);if(fread(&x[j],sizeof(Vec),m[2],f)!=m[2])return 2;
  }
  fclose(f);
 }
 double avg[D]={};int ecount=0;
 for(int t=0;t<epochs;t++){
  shuffle(g.begin(),g.end(),r);
  double loss=0,picked=0;
  for(auto q:g){
   double grad[D]={};Vec*p=&x[q.idx];
   double ma=-1e99,z[66];
   for(int i=0;i<q.m;i++){
    double v=0;for(int k=0;k<D;k++)v+=w[k]*(p[i].z[k]-p[0].z[k]);
    z[i]=v;ma=max(ma,v);
   }
   picked+=ma==z[0];
   double total=exp(-ma);
   for(int i=1;i<q.m;i++){
    double a=exp(z[i]-ma);total+=a;
    for(int k=0;k<D;k++)grad[k]+=a*(p[i].z[k]-p[0].z[k]);
   }
   loss+=log(total)+ma;
   for(int k=0;k<D;k++)if(yes[k]){
    double a=grad[k]/total+w[k]*.000012;h[k]+=a*a;
    w[k]-=.28*a/sqrt(1.e-3+h[k]);
   }
   if(t>=epochs/2){for(int k=0;k<D;k++)avg[k]+=w[k];ecount++;}
  }
  fprintf(stderr,"%d %zu %.6f %.5f\n",t,g.size(),loss/g.size(),picked/g.size());
 }
 for(int i=0;i<D;i++)printf("%.4f%c",avg[i]/ecount,i+1<D?',':'\n');
}

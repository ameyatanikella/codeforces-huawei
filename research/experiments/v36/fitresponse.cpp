#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <filesystem>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
constexpr int D=43;
constexpr const char*label[D]={"join","reg","plus","tax","freq","arr","age","never","mx","mn","bal","vol","cu","cv","min","win","lu","lv","dist","span","short","back","prev","succ","fr0","fr1","static","staticIn","time","first","beta","avgT","warm","cold","odds","wall","var","score","hard","tokens","risk","incr","z"};
using Row=array<float,D>;
using W=array<double,D>;
struct Example{int t,seed,rev,start,n,answer;};
struct Data{
 vector<Example> groups;vector<Row> sample;
 void input(const string&path){
  FILE*f=fopen(path.c_str(),"rb");if(!f)abort();
  int hdr[5];while(fread(hdr,4,5,f)==5){
   int t=hdr[0],seed=hdr[1],r=hdr[2],n=hdr[3],ans=hdr[4];int idx=sample.size();
   groups.push_back({t,seed,r,idx,n,ans});
   if(ans>=0){
    sample.resize(idx+n);if(fread(sample.data()+idx,sizeof(Row),n,f)!=unsigned(n))abort();
   }
  }
  fclose(f);
 }
};
double score(const W&w,const Row&x){
 double a=0.;for(int i=0;i<D;i++)a+=w[i]*x[i];return a;
}
void report(string name,const Data&data,const W&w,int rev=-1,int epoch=-1){
 double ce=0,rank=0,top=0,five=0,tw=0;int count=0,seen=0;
 for(auto&[t,s,r,i,n,a]:data.groups){
  if((rev>=0&&rev!=r)||(epoch>=0&&epoch!=t))continue;
  ++count;if(a<0)continue;seen++;
  double y=score(w,data.sample[i+a]);double z=0,d=1.;
  for(int k=0;k<n;k++){
   double x=score(w,data.sample[i+k])-y;
   z+=exp(x);
   if(k==a)continue;d+=(x>1.e-7?1:x>=-1.e-7?.5:0.);
  }
  ce+=log(z);rank+=d;top+=d<=1;five+=d<=5;tw+=d<=12;
 }
 printf("%s r%d t%d n %d coverage %.4f CE %.5f rank %.3f top %.4f top5 %.4f top12 %.4f\n",name.c_str(),rev,epoch,count,double(seen)/count,ce/seen,rank/seen,top/count,five/count,tw/count);
}
W learn(const Data&data,vector<int> use,int rev,int mode=0){
 int m=use.size();double rate=.00075;
 W w{};
 for(int pass=0;pass<10;pass++){
  double H[32][32]={},count=0;
  for(auto&[t,s,r,i,n,a]:data.groups){
   if(a<0||r!=rev||(mode==1&&t>35)||(mode==2&&t<35))continue;
   const Row*base=data.sample.data()+i;
   double pr[505],sum=0,mean[D]={},hi=-1.e6;
   for(int k=0;k<n;k++){pr[k]=score(w,base[k]);hi=max(pr[k],hi);}
   for(int k=0;k<n;k++)sum+=pr[k]=exp(pr[k]-hi);
   ++count;
   for(int k=0;k<n;k++){
    double p=pr[k]/sum;
    for(int y=0;y<m;y++){
     double v=p*base[k][use[y]];if(v==0)continue;
     mean[y]+=v;for(int x=0;x<=y;x++)H[y][x]+=v*base[k][use[x]];
    }
   }
   for(int y=0;y<m;y++){
    H[y][m]+=base[a][use[y]]-mean[y];
    for(int x=0;x<=y;x++)H[y][x]-=mean[y]*mean[x];
   }
  }
  for(int i=0;i<m;i++){
   H[i][i]+=count*rate;H[i][m]-=count*rate*w[use[i]];
   for(int j=0;j<i;j++)H[j][i]=H[i][j];
  }
  for(int i=0;i<m;i++){
   double diag=H[i][i];for(int j=i;j<=m;j++)H[i][j]/=diag;
   for(int k=0;k<m;k++)if(i!=k){
    double v=H[k][i];for(int j=i;j<=m;j++)H[k][j]-=v*H[i][j];
   }
  }
  double gain=1.,move=0;
  for(int i=0;i<m;i++){move=max(move,abs(H[i][m]));gain=max(gain,abs(H[i][m])/4.);}
  for(int i=0;i<m;i++)w[use[i]]+=H[i][m]/gain;
  if(move<1.e-4)break;
 }
 return w;
}
int main(int argc,char**argv){
 Data fit,test;
 vector<string>paths;
 for(auto&e:filesystem::directory_iterator(argv[1]))if(e.path().extension()==".bin")paths.push_back(e.path().string());
 sort(paths.begin(),paths.end());
 for(auto&p:paths)(p.find("willow3_")!=string::npos?test:fit).input(p);
 printf("train %zu/%zu heldout %zu/%zu\n",fit.groups.size(),fit.sample.size(),test.groups.size(),test.sample.size());
 if(test.groups.empty()||fit.groups.empty())return 1;
 W hist{},stat{};hist[4]=1;stat[0]=.4;stat[1]=.6;stat[3]=-.15;
 report("static",test,stat);report("freq",test,hist);
 FILE*out=fopen("response_weights.txt","w");
 vector<int> all(D);iota(all.begin(),all.end(),0);
 for(int rev:{0,1}){
  auto go=[&](string name,vector<int> use,int mode=0){
   W w=learn(fit,use,rev,mode);
   printf("%s r%d",name.c_str(),rev);for(int j:use)printf(" %s=%.3f",label[j],w[j]);puts("");
   report(name,test,w,rev);
   for(int j=0;j<D;j++)fprintf(out,"%s%.6f",j?",":"",w[j]);fprintf(out,"\n");
   if(name=="full")for(int epoch:{13,30,50,70,90})report(name,test,w,rev,epoch);
   fflush(stdout);
  };
  vector<int> a{0,1,2,3,4,5,6,7,8,9,11,18,19,26,27};
  go("start",a);
  auto c=a;
  c.insert(c.end(),{37,38,39,40,41,42});go("deriv",c);
  a.insert(a.end(),{28,29,30,31,32,33,34,35,36});go("time",a);
  a.insert(a.end(),{37,38,39,40,41,42});go("full",a);
 }
 fclose(out);
}

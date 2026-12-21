#include <algorithm>
#include <cmath>
#include <vector>
#include <array>
#include <cstdio>
#include <iostream>
#include <numeric>
#include <string>
#include <sstream>
#include <fstream>
#include <filesystem>
using namespace std;
struct Record{
 double temp,f,hi,c,e,press,fraction,ci,cc,hit,accepted,total;
 int it;
 short pos[505],next[505],id[505];
 void links(int N){
  for(int i=0;i<N;i++)pos[id[i]]=i,next[id[i]]=i+1<N?id[i+1]:N;
 }
};
vector<Record> get(const string&name,int N){
 ifstream file(name+".err");FILE*f=fopen((name+".bin").c_str(),"rb");if(!file||!f)abort();
 vector<Record> trace;
 for(string line;getline(file,line);)if(line.starts_with("EPOCH ")){
  Record r;istringstream in(line.substr(6));
  if(!(in>>r.it>>r.fraction>>r.temp>>r.f>>r.hi>>r.c>>r.e>>r.press>>r.total>>r.ci>>r.cc>>r.hit>>r.accepted))abort();
  if(fread(r.id,sizeof(short),N,f)!=(unsigned)N)abort();
  r.links(N);trace.push_back(r);
 }
 fclose(f);return trace;
}
Record readOutput(string path,int n){
 ifstream f(path+".out");Record r{};
 for(int i=0;i<n;i++){
  int k;if(!(f>>k))abort();r.id[i]=k-1;
 }
 r.links(n);return r;
}
struct Row{
 int n=0;
 double temp=0,changes=0,volume=0,dist=0,agree=0,stable=0,hit=0,n_ci=0,n_hit=0,hot=0,frozen=0,locked=0,moved=0,rare=0,active=0,net=0,motion=0,seen=0,en=0,enc=0,sq=0,best=0,stay=0,late=0,other=0,past=0,target=0,survive=0,total=0,vol=0;
 int lo=-1,hi=-1;
 long long links=0,transfer=0,arrive=0,permanent=0,unseen=0,jumps=0;
};
void tally(const string&name,int seed,int n,const vector<Record>&t,const Record&goal,const Record&ind){
 int m=t.size();if(m<60)return;
 Row rows[20];
 vector<int> last(n,-1),travel(n,-1),step(n,-1);
 vector<vector<int>> prev(n,vector<int>(n+1,-1));
 int final=0,same=0;
 for(int i=0;i<n;i++)same+=goal.next[i]==ind.next[i],final+=t.back().next[i]==goal.next[i];
 for(int k=0;k<m;k++){
  auto&x=t[k];int b=min(19,int(20*x.fraction));auto&r=rows[b];
  if(r.lo<0)r.lo=k;
  r.hi=k;
  r.temp+=x.temp;r.en+=x.f;r.enc+=x.f-x.press*x.total;r.best+=x.hi;r.total+=x.total>0;
  r.n++;
  if(!k)continue;
  auto&p=t[k-1];
  r.n_ci+=x.ci-p.ci;r.n_hit+=x.hit-p.hit;
  r.hit+=x.accepted-p.accepted;r.hot+=x.cc-p.cc;
  double pc=x.f-p.f-x.press*(x.total-p.total);
  r.sq+=pc*pc/(x.temp*x.temp);
  for(int i=0;i<n;i++){
   int j=x.next[i];int diff=abs(int(x.pos[i])-p.pos[i]);
   r.dist+=abs(int(x.pos[i])-goal.pos[i]);r.volume+=diff;
   r.agree+=j==goal.next[i];r.other+=j==ind.next[i];
   bool clash=goal.next[i]!=ind.next[i];r.rare+=clash&&j==goal.next[i];
   if(j!=p.next[i]){
    last[i]=k;r.links++;
    if(prev[i][j]<0)r.unseen++;
    if(j==goal.next[i]){
     r.arrive++;
     if(prev[i][j]<0)r.transfer++;
    }
   }
   if(diff>=max(4,n/30)){travel[i]=k;r.jumps++;}
   if(diff)step[i]=k;
   prev[i][j]=k;
  }
 }
 for(int i=0;i<n;i++){
  auto bin=[&](int k){return min(19,int(20*t[max(0,k)].fraction));};
  if(last[i]>=0){
   rows[bin(last[i])].frozen++;
   if(goal.next[i]!=ind.next[i])rows[bin(last[i])].locked++;
   if(t.back().next[i]==goal.next[i])rows[bin(last[i])].permanent++;
  }
  if(travel[i]>=0)rows[bin(travel[i])].moved++;
  if(step[i]>=0)rows[bin(step[i])].motion++;
 }
 cout.precision(7);
 for(int b=0;b<20;b++){
  auto&r=rows[b];if(r.n<=0)continue;
  int k0=r.lo,k1=r.hi;
  double q=1./r.n,s=q/n;int a=0,sum=0,large=0,dist=0;
  for(int i=0;i<n;i++){
   a+=t[k0].next[i]!=t[k1].next[i];int d=abs(int(t[k0].pos[i])-t[k1].pos[i]);
   sum+=d;large+=d>=n/30;dist+=abs(int(goal.pos[i])-ind.pos[i]);
  }
  cout<<name<<','<<seed<<','<<n<<','<<m<<','<<b<<','<<double(same)/n<<','<<double(dist)/n<<','<<double(final)/n
      <<','<<r.temp*q<<','<<r.en*q<<','<<r.best*q<<','<<r.total*q<<','<<r.sq*s<<','<<r.hit*q<<','<<r.n_ci*q<<','<<r.hot*q<<','<<r.n_hit*q
      <<','<<r.agree*s<<','<<r.other*s<<','<<r.rare*q/max(1,n-same)<<','<<r.dist*s<<','<<r.volume*s
      <<','<<double(a)/n<<','<<double(sum)/n<<','<<double(large)/n<<','<<r.links*s<<','<<r.unseen*s<<','<<r.transfer*s<<','<<double(r.jumps)*s
      <<','<<r.frozen/n<<','<<r.locked/max(1,n-same)<<','<<r.moved/n<<','<<r.motion/n<<','<<double(r.permanent)/n<<'\n';
 }
}
int main(int argc,char**argv){
 cout<<"file,seed,n,epochs,b,same,dist,final,temp,F,best,illegal,heat,accepts,root,calls,close,agree,other,rare,tofinal,motion,edit,shift,big,turn,new,useful,jumps,freeze,settle,settleBig,settleSmall,end\n";
 filesystem::path dir(argv[1]);vector<string> inputs;
 for(auto&p:filesystem::directory_iterator(dir)){
  string name=p.path().filename();if(!name.ends_with("_thermalpath.out"))continue;
  inputs.push_back(name.substr(0,name.find("_thermalpath")));
 }
 sort(inputs.begin(),inputs.end());
 for(auto&name:inputs){
  int n=stoi(name.substr(name.find("_N")+2));if(n<180)continue;
  string s=(dir/(name+"_thermalpath")).string(),p=s+":ROUTE_RNG=93871";
  auto q=readOutput(s,n),r=readOutput(p,n);
  tally(name,0,n,get(s,n),q,r);tally(name,1,n,get(p,n),r,q);
 }
 return 0;
}

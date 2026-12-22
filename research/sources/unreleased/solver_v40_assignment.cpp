// v40 research prototype v40_assignment | C++23
// One input per process. Jobs 0..n-1, dummy endpoint n.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <array>
#include <queue>
#include <limits>
#include <ctime>
#include <cassert>
using namespace std;
using I=long long;
using U=uint64_t;
using V=vector<int>;
constexpr int M=505;
int n,low[M],high[M],len[M],pin[M];
I fixedBill,budget;
double Q,den,inv;
int gain[M][M],risk[M][M];
V pred[M],succ[M],winner;
double record=-1e12;
int integer(const char* key,int def){auto p=getenv(key);return p?atoi(p):def;}
double realvar(const char* key,double def){auto p=getenv(key);return p?atof(p):def;}
auto beginTime=chrono::steady_clock::now();
double sec(){return chrono::duration<double>(chrono::steady_clock::now()-beginTime).count();}
struct Dice{
 U z=0x9e3779b97f4a7c15ull;
 U next(){z^=z<<13;z^=z>>7;return z^=z<<17;}
 int operator()(int n){return ((next()>>32)*n)>>32;}
 double u(){return (next()>>11)*0x1p-53;}
} dice;
static char input[1<<24];
int cursor;
I number(bool milli=false){
 while(input[cursor]<=32)++cursor;
 I x=0;
 while(input[cursor]>='0')x=10*x+input[cursor++]-'0';
 int places=milli?3:0;
 if(input[cursor]=='.'){
  ++cursor;
  while(input[cursor]>='0'){if(places>0){x=10*x+input[cursor]-'0';--places;}++cursor;}
 }
 while(places-->0)x*=10;
 return x;
}
void readAll(){
 size_t got=fread(input,1,sizeof(input)-1,stdin);
 if(!got)exit(2);
 n=number();I init=number();budget=number();inv=1./budget;
 for(int i=0;i<n;i++){Q+=.001*number(true);len[i]=number();pin[i]=number();fixedBill+=init*pin[i]+number()*len[i];}
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)gain[i][j]=number(true);
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)risk[i][j]=number(true);
 int m=number();
 while(m--){int a=number()-1,b=number()-1;pred[b].push_back(a);succ[a].push_back(b);}
 for(int i=0;i<n;i++)low[i]=number()-1,high[i]=number()-1;
 den=Q+100.*(n-1);
 dice.z^=integer("ROUTE_RNG",12345)*0x9e0376ac551UL;
}
double objective(const V&p,bool check=true){
 if(int(p.size())!=n)return -1e15;
 I tok=0,b=fixedBill;
 int g=0,e=0,u=n;
 bool done[M]={};
 for(int k=0;k<n;k++){
  int j=p[k];
  if(check){
   if((unsigned)j>=(unsigned)n||done[j]||k<low[j]||k>high[j])return -1e15;
   for(int h:pred[j])if(!done[h])return -1e15;
   done[j]=true;
  }
  b+=tok*pin[j];tok+=len[j];
  g+=gain[u][j];e+=risk[u][j];u=j;
 }
 return b>budget&&check?-1e15:log(max(Q+.001*g,1.e-30))-b*inv-.000002*e;
}
double points(double v){return exp(v)*100/den;}
bool offer(const V&p){
 double x=objective(p);
 if(x>record+1.e-13){record=x;winner=p;return true;}
 return false;
}
void finish(){
 if(winner.empty())exit(3);
 for(int j=0;j<n;j++)printf("%d%c",winner[j]+1,j+1==n?'\n':' ');
}
using A=array<int,M>;
struct Assignment {
 // Integer shortest augmenting paths with feasible row and column potentials.
 static constexpr int BIG=20000000;
 int c[M][M],row[M],col[M],dest[M],src[M];
 I solve(int size){
  int dist[M],parent[M],order[M];
  fill_n(col,size,0);fill_n(src,size,-1);
  for(int u=0;u<size;u++){
   int x=*min_element(c[u],c[u]+size);row[u]=x;dest[u]=-1;
   for(int j=0;j<size;j++)if(c[u][j]==x&&src[j]<0){dest[u]=j;src[j]=u;break;}
  }
  for(int u=0;u<size;u++)if(dest[u]<0){
   for(int j=0;j<size;j++){
    dist[j]=c[u][j]-row[u]-col[j];parent[j]=u;order[j]=j;
   }
   int h=0,last=-1,d=0;
   for(;;){
    int b=h;
    for(int j=h+1;j<size;j++)if(dist[order[j]]<dist[order[b]]||(dist[order[j]]==dist[order[b]]&&src[order[j]]<0))b=j;
    int k=order[b];swap(order[h],order[b]);h++;
    d=dist[k];int a=src[k];if(a<0){last=k;break;}
    int offset=d-row[a];
    for(int j=h;j<size;j++){
     int v=order[j],r=c[a][v]+offset-col[v];
     if(r<dist[v])dist[v]=r,parent[v]=a;
    }
   }
   row[u]+=d;
   for(int j=0;j<h-1;j++){int k=order[j],z=d-dist[k];row[src[k]]+=z;col[k]-=z;}
   while(last>=0){int r=parent[last];src[last]=r;swap(dest[r],last);}
  }
  I result=0;
  for(int i=0;i<size;i++)result+=c[i][dest[i]];
  return result;
 }
} matching,slots;
double unit,qualityInv;
double utility[M][M];
bool before[M][M];
int topo[M];
void preprocess(){
 int in[M],a=0,b=0;
 for(int i=0;i<n;i++){in[i]=pred[i].size();if(!in[i])topo[b++]=i;}
 while(a<b){
  int j=topo[a++];
  for(int v:succ[j]){
   before[j][v]=true;
   for(int k=0;k<n;k++)before[k][v]|=before[k][j];
   low[v]=max(low[v],low[j]+1);
   if(--in[v]==0)topo[b++]=v;
  }
 }
 for(int k=n-1;k>=0;k--){
  int j=topo[k],l=0,h=0;for(int i=0;i<n;i++)l+=before[i][j],h+=before[j][i];
  low[j]=max(low[j],l);high[j]=min(high[j],n-1-h);
  for(int i:succ[j])high[j]=min(high[j],high[i]-1);
 }
 qualityInv=1./max(1.,Q+81.*(n-1));unit=.001+38*qualityInv;
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)utility[i][j]=(gain[i][j]*.001*qualityInv-risk[i][j]*.000002)/unit;
}
struct Plan{
 A next,rank;
};
V decode(const Plan&plan,double strength,double adjacency,double noise,double loyalty,const V*root=nullptr){
 int due[M]={},need[M],prior[M],back[M],early[M],late[M];
 bool used[M]={};
 for(int i=0;i<=n;i++)back[i]=n;
 for(int v=0;v<n;v++){
  due[high[v]]++;need[v]=pred[v].size();prior[v]=n;
  if(plan.next[v]<n)back[plan.next[v]]=v;
  early[v]=low[v];late[v]=high[v];
 }
 if(root)for(int i=0;i<n;i++)prior[(*root)[i]]=i?(*root)[i-1]:n;
 for(int pass=0;pass<5;pass++){
  int a[M],b[M];
  for(int i=0;i<n;i++){
   int j=plan.next[i];
   a[i]=early[i];b[i]=late[i];
   if(j<n&&max(low[i],early[j]-1)<=min(high[i],late[j]-1)){
    a[i]=max(low[i],early[j]-1);b[i]=min(high[i],late[j]-1);
   }
  }
  copy_n(a,n,early);copy_n(b,n,late);
 }
 V result;result.reserve(n);
 int u=n;
 for(int k=0;k<n;k++){
  int tight=k,needSlots=0;
  while(tight<n&&(needSlots+=due[tight])<tight-k+1)tight++;
  int best=-1;double peak=-1e50;
  for(int v=0;v<n;v++)if(!used[v]&&!need[v]&&low[v]<=k&&high[v]<=tight&&high[v]>=k){
   double w=utility[u][v] + (plan.next[u]==v?adjacency:0.)+(root&&prior[v]==u?loyalty:0.);
   if(back[v]<n&&!used[back[v]])w-=adjacency*.38;
   int off=plan.rank[v]-k;
   w-=strength*(off>0?off:-off*.12);
   w-=.05*min(15,max(0,max(early[v]-k,k-late[v])));
   w+=noise*dice.u()+.14/(1+high[v]-k);
   if(w>peak)peak=w,best=v;
  }
  if(best<0)return {};
  result.push_back(best);due[high[best]]--;used[best]=true;
  for(int v:succ[best])--need[v];u=best;
 }
 return result;
}
struct Prices{
 static constexpr int scale=8192;
 int charge[M][M],depart[M][M],arrive[M][M],slotPrice[M][M],slope[M];
 int distA[M][M],distB[M][M];
 int time[M][M],edge[M][M];
 int value[M][M],dual[M][M];
 int round=0;
 double bill=1.,rate=.14;
 void setup(){
  for(int u=0;u<n;u++){
   int forced=0;vector<I>diff;
   for(int v=0;v<n;v++)if(v!=u){
    if(before[v][u]||high[v]<=low[u])forced++;
    else if(!before[u][v]&&low[v]<high[u])diff.push_back(I(len[v])*pin[u]-I(len[u])*pin[v]);
   }
   sort(diff.begin(),diff.end());
   I p=0,base=0,a[M]={};
   for(int j=0;j<(int)diff.size();j++)a[forced+1+j]=p+=diff[j],base=min(base,p);
   for(int j=0;j<n;j++){
    charge[u][j]=int(min(800000.,.5*scale*bill*inv/unit*(a[j]-base)));
    slots.c[u][j]=Assignment::BIG;
    matching.c[u][j]=Assignment::BIG;
    edge[u][j]=int(-scale*utility[u][j]);
   }
  }
  matching.c[n][n]=Assignment::BIG;
 }
 void solve(Plan &r,const V*keep=nullptr,double noise=0,double lock=0,bool step=true){
  int preserve[M],old[M];fill_n(preserve,n+1,-1);
  if(keep)for(int k=0;k<n;k++){
   int u=(*keep)[k],v=k+1<n?(*keep)[k+1]:n;old[u]=k;
   if(dice.u()<lock)preserve[u]=v;
  }
  for(int u=0;u<n;u++){
   for(int t=low[u];t<=high[u];t++){
    int q=charge[u][t];
    depart[u][t]=q/4+distA[u][t];
    arrive[u][t]=q/4+distB[u][t];
    int val=q-2*(q/4)-distA[u][t]-distB[u][t]+slope[u]*t;
    if(keep)val+=int(min(2.,.0025*abs(t-old[u]))*scale);
    slots.c[u][t]=val;
   }
   matching.c[n][u]=low[u]?Assignment::BIG:arrive[u][0];
   matching.c[u][n]=high[u]<n-1?Assignment::BIG:depart[u][n-1];
   if(preserve[u]==n)matching.c[u][n]-=500000;
   for(int v=0;v<n;v++)if(u!=v&&!before[v][u]){
    int lo=max(low[u],low[v]-1),hi=min(high[u],high[v]-1);
    if(lo>hi)continue;
    int mn=Assignment::BIG;
    const int *a=depart[u],*b=arrive[v]+1;
    for(int t=lo;t<=hi;t++)mn=min(mn,a[t]+b[t]);
    int cost=edge[u][v]+mn;
    if(keep)cost+=int(noise*scale*(dice.u()-.5))-(preserve[u]==v?500000:0);
    matching.c[u][v]=cost;
   }
  }
  I slotCost=slots.solve(n),linkCost=matching.solve(n+1);
  for(int u=0;u<=n;u++){
   r.next[u]=matching.dest[u];
   if(u<n)r.rank[u]=slots.dest[u];
  }
  if(getenv("CHECK")){
   for(int u=0;u<=n;u++){
    for(int v=0;v<=n;v++)assert(matching.c[u][v]>=matching.row[u]+matching.col[v]);
    assert(matching.c[u][r.next[u]]==matching.row[u]+matching.col[r.next[u]]);
    if(u<n){
     assert(r.rank[u]>=low[u]&&r.rank[u]<=high[u]);
     for(int v=0;v<n;v++)assert(slots.c[u][v]>=slots.row[u]+slots.col[v]);
     assert(slots.c[u][r.rank[u]]==slots.row[u]+slots.col[r.rank[u]]);
    }
   }
  }
  if(!step)return;
  ++round;
  double delta=scale*rate/sqrt(round);
  auto update=[&](int *q,int observed,int slot){
   int a=min(observed,slot),b=max(observed,slot);
   if(a==b)return;
   // Dualize every cumulative position indicator. Remove the row constant.
   double w=(observed<slot?-1.:1.)*delta/max(4,b-a);
   for(int t=a+1;t<n;t++)q[t]+=int(w*(min(b,t)-a));
  };
  for(int u=0;u<n;u++){
   int j=r.next[u];
   int pos=n-1;
   if(j<n){
    int a=max(low[u],low[j]-1),b=min(high[u],high[j]-1);
    int best=Assignment::BIG;
    for(int t=a;t<=b;t++)if(depart[u][t]+arrive[j][t+1]<best)best=depart[u][t]+arrive[j][t+1],pos=t;
    update(distB[j],pos+1,r.rank[j]);
   }
   update(distA[u],pos,r.rank[u]);
   for(int v:succ[u]){
    int prior=dual[u][v];
    int now=max(0,prior+int(delta*clamp(r.rank[u]+1-r.rank[v],-40,40)/1100));
    dual[u][v]=now;slope[u]+=now-prior;slope[v]-=now-prior;
   }
  }
  update(distB[r.next[n]],0,r.rank[r.next[n]]);
  if(getenv("CHECK"))fprintf(stderr,"dual %d %lld %lld %.5f\n",round,slotCost,linkCost,sec());
 }
} model;
// A population shares a pool of observed transitions between predecessor-closed
// sets. Unlike keeping the complete best parent, each set can have many tails.
struct Routes{
 static constexpr int K=4800,H=16384;
 struct Arrival{int16_t v,prev,next; double z;};
 struct Set{U h;I length;int head;};
 struct Side{
  Set bin[K+1];Arrival path[K+1];int row[H],count,states;
  void clear(){fill_n(row,H,0);count=states=0;}
  int insert(U h,I length){
   int u=h>>(64-14);
   while(row[u]&&bin[row[u]].h!=h)u=(u+1)&(H-1);
   if(!row[u])row[u]=++count,bin[count]={h,length,-1};
   return row[u];
  }
 } s[2];
 int16_t job[M][K],traceV[M][K],traceP[M][K];
 int count=0,collected=0,size=clamp(3500,0,K-2);
 int dx[K];U code[M],hash[K];
 double benefit=0;
 Routes(){Dice d;for(int i=0;i<M;i++)code[i]=d.next();}
 void push(const int *a,bool force=false){
  if(!size)return;
  ++collected;
  int j=count<size?count++:force?count:dice(collected);
  if(!force&&j>=size)return;
  for(int t=0;t<n;t++)job[t][j]=a[t];
 }
 void apply(double stop){
  if(winner.empty()||!count||!size)return;
  int m=count;
  for(int i=0;i<n;i++)job[i][m]=winner[i];
  Side *x=s,*y=s+1;
  x->clear();x->bin[x->insert(0,0)].head=0;x->path[0]={(int16_t)n,-1,-1,0};
  fill_n(dx,m+1,1);fill_n(hash,m+1,0);
  double u=0;
  for(int i=1;i<n;i++)u+=.001*gain[winner[i-1]][winner[i]];
  double scale=.001/max(Q+u,1.);
  int last=-1;
  for(int k=0;k<n;k++){
   if((k&7)==0&&sec()>=stop)return;
   y->clear();
   for(int j=0;j<=m;j++){
    int v=job[k][j];auto&from=x->bin[dx[j]];
    int id=y->insert(hash[j]^=code[v],from.length+len[v]);
    dx[j]=id;
    if(from.head<0||k<low[v]||k>high[v])continue;
    auto&bin=y->bin[id];
    bool found=false;
    for(int i=bin.head;i>=0;i=y->path[i].next)if(y->path[i].v==v){found=true;break;}
    if(found)continue;
    double best=-1e30;int z=-1;
    for(int i=from.head;i>=0;i=x->path[i].next){
     auto &a=x->path[i];double w=a.z+scale*gain[a.v][v]-.000002*risk[a.v][v];
     if(w>best)best=w,z=i;
    }
    int a=y->states++;
    best-=from.length*pin[v]*inv;
    traceV[k][a]=v;traceP[k][a]=z;
    y->path[a]={(int16_t)v,(int16_t)z,(int16_t)bin.head,best};bin.head=a;
   }
   swap(x,y);
  }
  for(int a=0;a<x->states;a++)if(last<0||x->path[a].z>x->path[last].z)last=a;
  if(last<0)return;
  V candidate(n);
  for(int j=n-1;j>=0;j--)candidate[j]=traceV[j][last],last=traceP[j][last];
  double old=points(record);offer(candidate);benefit+=points(record)-old;
 }
} archive;
struct Lists{
 static constexpr int D=24;
 int cand[2][M][D],cnt[2][M];
 double row[M],col[M];
 bool active[M][M];
 int maskBefore[M][M];
 void build(){
  for(int u=0;u<n;u++)for(int v=0;v<n;v++)
   active[u][v]=u!=v&&!before[v][u]&&max(low[u],low[v]-1)<=min(high[u],high[v]-1);
  for(int pass=0;pass<6;pass++){
   for(int i=0;i<n;i++){
    double first=-2.,second=-2.;
    for(int j=0;j<n;j++){
     int u=pass&1?j:i,v=pass&1?i:j;
     if(!active[u][v])continue;
     double h=utility[u][v]-(pass&1?row[j]:col[j]);
     if(h>first)second=first,first=h;else second=max(second,h);
    }
    double&price=(pass&1?col[i]:row[i]);
    price=.5*price+.28*first+.22*second;
   }
  }
  for(int side=0;side<2;side++)for(int i=0;i<n;i++){
   pair<double,int>b[M];int m=0;
   for(int j=0;j<n;j++){
    int u=side?j:i,v=side?i:j;
    if(!active[u][v])continue;
    int a=max(low[u],low[v]-1),z=min(high[u],high[v]-1);
    auto tax=[&](int t){return model.charge[u][t]+model.charge[v][t+1];};
    while(a<z){int mid=(a+z)>>1;if(tax(mid)<tax(mid+1))z=mid;else a=mid+1;}
    double r=utility[u][v]-.76*(side?row[u]:col[v])-.32*tax(a)/Prices::scale;
    b[m++]={-r,j};
   }
   int len=cnt[side][i]=min(D,m);
   partial_sort(b,b+len,b+m);
   for(int j=0;j<len;j++)cand[side][i][j]=b[j].second;
  }
 }
} nearList;
struct Action{
 int a,b,c,dg,dr,dd;
 I dc;
 double value=-1.e20;
};
struct Engine{
 int a[M+2],loc[M],g,r,over,age[M][M],step=1,tabu=7;
 int bad[M],nb,old[M],out[M],group[M];
 int16_t early[M],late[M];
 I cost,token[M],price[M];
 double tax,beta,edgeW,riskW,fee;
 int chosen=0,inspected=0,strict=0,depth=0,origin;
 int range=12,size=96,ban=1;
 double threat=.12;
 A aim;
 V best;
 double highScore;
 int at(int i){return i<0?n:a[i];}
 void rebuild(int l,int h){
  I c=token[l],p=price[l];
  for(int k=l;k<h;k++){
   int u=a[k];loc[u]=k;
   token[k+1]=c+=len[u];price[k+1]=p+=pin[u];
   early[k]=low[u]-k;late[k]=k-high[u];
  }
 }
 void init(const V&p){
  copy_n(p.begin(),n,a);a[n]=n;rebuild(0,n);
  g=r=over=0;cost=fixedBill;
  for(int k=0;k<n;k++){
   int u=at(k-1),v=a[k];
   g+=gain[u][v];r+=risk[u][v];
   cost+=token[k]*pin[v];over+=max({0,int(early[k]),int(late[k])});
  }
 }
 double exact()const{return log(max(1.e-30,Q+.001*g))-cost*inv-.000002*r;}
 void save(){
  if(over||cost>budget)return;
  double val=exact();if(val<=highScore+1.e-13)return;
  highScore=val;best.assign(a,a+n);
  if(val>record+1.e-13){assert(objective(best)>-1e10);record=val;winner=best;}
 }
 void weak(){
  double best[M];int nodes[M];nb=min(n,1+n/6);
  for(int k=0;k<n;k++){
   int u=a[k],v=a[k+1];nodes[k]=u;
   best[u]=utility[u][v]-nearList.row[u]-nearList.col[v]-.24*max({0,int(early[k]),int(late[k])});
  }
  nth_element(nodes,nodes+nb-1,nodes+n,[&](int u,int v){return best[u]<best[v];});
  copy_n(nodes,nb,bad);
 }
 bool valid(int l,int m,int h){
  if(m-l<=h-m){
   for(int i=l;i<m;i++)for(int j:succ[a[i]])if(loc[j]>=m&&loc[j]<h)return false;
  }else for(int i=m;i<h;i++)for(int j:pred[a[i]])if(loc[j]>=l&&loc[j]<m)return false;
  return true;
 }
 int penalty(int l,int m,int h){
  int d=-over;
  if(!over)d=0;
  else{
   d=0;for(int k=l;k<h;k++)d-=max({0,int(early[k]),int(late[k])});
  }
  int worst=0;
  auto seg=[&](int a,int b,int sh){
   int mx=0,sum=0;
   for(int k=a;k<b;k++){
    int v=max(0,max(early[k]-sh,late[k]+sh));
    mx=max(mx,v);sum+=v;
   }
   worst=max(mx,worst);d+=sum;
  };
  seg(l,m,h-m);seg(m,h,l-m);
  return worst>strict?10000000:d;
 }
 inline void test(int l,int m,int h,Action&take){
  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],z=a[h];
  if(frozen[u]==x||frozen[v]==y||frozen[w]==z)return;
  int dg=gain[u][y]+gain[w][x]+gain[v][z]-gain[u][x]-gain[v][y]-gain[w][z];
  int dr=risk[u][y]+risk[w][x]+risk[v][z]-risk[u][x]-risk[v][y]-risk[w][z];
  I dc=(token[h]-token[m])*(price[m]-price[l])-(token[m]-token[l])*(price[h]-price[m]);
  double q=dg*edgeW-dr*riskW-dc*beta;
  if(q+over*fee<=take.value)return;
  if(age[u][y]>=step||age[w][x]>=step||age[v][z]>=step)return;
  int dd=penalty(l,m,h);
  if(dd>=10000000)return;
  q-=fee*dd;
  if(q>take.value&&valid(l,m,h))take={l,m,h,dg,dr,dd,dc,q};
 }
 inline void propose(Action&take,int root=-1){
  U d=dice.next();
  int side=d>>63;
  int u=root>=0?root:((d>>58&3)==0?bad[((d>>24&65535)*nb)>>16]:int((uint32_t(d)*U(n))>>32));
  int cnt=nearList.cnt[side][u];
  if(!cnt)return;
  int v;int dir=d>>50&1;
  if(!side&&(d>>54&15)<3&&aim[u]<n)v=aim[u];
  else{
   int rank=(((d>>32)&1023)*((d>>43)&1023)*cnt)>>20;
   if(period&&int(d>>36&15)<period){
    Pair r=ranked[side][u][rank];v=r.j;
    if(d>>56&3)dir=r.dir;
   }else v=nearList.cand[side][u][rank];
  }
  if(side)swap(u,v);
  int i=loc[u]+1,j=loc[v];
  if(i==j)return;
  bool right=dir;
  int len=1+int((d>>15&255)*(d>>7&255)*range>>16);
  int k;
  if(i<j)k=right?min(n,j+len):max(0,i-len);
  else k=right?min(i-1,j+len):max(i-len,j+1);
  if(k==i||k==j)return;
  int l=min({i,j,k}),h=max({i,j,k});
  int m=i+j+k-l-h;
  if(low[a[m]]>l+strict||high[a[m]]<l-strict||high[a[l]]<l+(h-m)-strict)return;
  test(l,m,h,take);
 }
 void commit(const Action&q){
  int l=q.a,m=q.b,h=q.c;
  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],z=a[h];
  age[u][x]=age[v][y]=age[w][z]=step+tabu;
  int tmp[M];
  if(m-l<=h-m){
   memcpy(tmp,a+l,4*(m-l));memmove(a+l,a+m,4*(h-m));memcpy(a+l+h-m,tmp,4*(m-l));
  }else{
   memcpy(tmp,a+m,4*(h-m));memmove(a+l+h-m,a+l,4*(m-l));memcpy(a+l,tmp,4*(h-m));
  }
  cost+=q.dc;over+=q.dd;g+=q.dg;r+=q.dr;rebuild(l,h);
  step++;chosen++;save();
 }
 void project(bool reset){
  if(!over)return;
  Plan h;
  for(int k=0;k<n;k++){h.rank[a[k]]=k;h.next[a[k]]=n;}
  h.next[n]=n;
  V v=decode(h,30,0,0,0);
  if(!v.empty()){
   double y=objective(v);
   if(y>highScore){best=v;highScore=y;offer(v);}
   if(reset)init(v);
  }
 }
 // Price a connected series of rotations by the value after the whole
 // series. Each continuation has to reconnect the weakest new boundary.
 int limitDepth=5,fanout=6;
 double reserve=.9,decay=.72;
 int totalTry=0,totalOK=0;
 int mark[M];int epoch=0;
 void undo(const Action&q){
  int l=q.a,h=q.c,m=l+h-q.b;
  rotate(a+l,a+m,a+h);
  cost-=q.dc;g-=q.dg;r-=q.dr;over-=q.dd;rebuild(l,h);
  age[at(l-1)][a[l]]=age[a[q.b-1]][a[q.b]]=age[a[h-1]][a[h]]=0;
  step--;chosen--;
 }
 void atGap(Action&pick,int s,int t,int k){
  if(t==k||s==t||s==k||k<0||k>n)return;
  int i=min({s,t,k}),h=max({s,t,k}),m=s+t+k-i-h;
  if(low[a[m]]>i+strict||high[a[m]]<i-strict||high[a[i]]<i+h-m-strict)return;
  test(i,m,h,pick);
 }
 bool grow(const Action&z,double room,double width,int depth){
  int l=z.a,m=z.b,h=z.c;
  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],t=a[h];
  auto margin=[&](int i,int j){
   return i==n||j==n?0.:nearList.row[i]+nearList.col[j]-utility[i][j];
  };
  double space=room+z.value;
  double loss=margin(u,y);int root=l;
  double q=margin(v,t);if(q>loss)loss=q,root=h;
  q=margin(w,x);if(q>loss)loss=q,root=l+h-m;
  if(space+reserve*max(0.,loss)<-.12*width||root<=0||root>=n)return false;
  commit(z);edgeW=.001/(max(Q+.001*g,1.)*unit);
  int s=a[root-1],d=a[root];
  Action pick{};pick.a=-1;
  double allowed=depth>1?(.09+.33*width):0.;
  pick.value=-space-allowed;
  int span=fanout;
  for(int i=0;i<span;i++){
   int side=i&1,weak=side?d:s,cnt=nearList.cnt[side][weak];if(!cnt)continue;
   int ix=i<4?(i>>1):dice(min(10,cnt));
   if(ix>=cnt)continue;
   int other=nearList.cand[side][weak][ix],p=loc[other]+side;
   if(p==root)continue;
   // Prefer near ends of both runs, with one long cut for diversification.
   int stride=side?-1:1;
   for(int k=1;k<=4;k++){
    int a=k<=2?k:3+dice(k==3?4:12);if((p-root)*stride<0&&abs(p-root)<=a)continue;
    atGap(pick,p,root,p+stride*a);
    atGap(pick,p,root,root-stride*a);
   }
   if(pick.a>=0&&pick.value+space>0.)break;
  }
  if(pick.a>=0&&pick.value+space>0.){commit(pick);return true;}
  if(depth>1&&pick.a>=0&&grow(pick,space,width*decay,depth-1))return true;
  undo(z);
  return false;
 }

 // Proposal scores include the true bill of crossing the intervening jobs
 // with either endpoint. Refresh small portions of the list incrementally.
 struct Pair{int j,dir;};
 Pair ranked[2][M][24];
 int period=0,rows=12;
 int warm=0;
 void update(int side,int u){
  double key[24];int size=0;
  for(int rank=0;rank<nearList.cnt[side][u];rank++){
   int other=nearList.cand[side][u][rank];
   int a0=side?other:u,b0=side?u:other;
   int i=loc[a0],j=loc[b0],prev=at(j-1),next=at(i+1);
   int x=i+(i<j),y=j-(i<j);
   I dt=token[j]-token[i+1],dp=price[j]-price[i+1];
   double cb=inv*(len[b0]*dp-pin[b0]*dt)/unit;
   double ca=inv*(pin[a0]*dt-len[a0]*dp)/unit;
   double placeA=.04*min(15,max({0,low[a0]-y,y-high[a0]}))+.8*clamp(ca,-.3,1.);
   double placeB=.04*min(15,max({0,low[b0]-x,x-high[b0]}))+.8*clamp(cb,-.3,1.);
   double v=utility[a0][b0]-.55*(nearList.row[a0]+nearList.col[b0])-.85*min(placeA,placeB);
   v-=.30*(utility[a0][next]+utility[prev][b0]-nearList.row[prev]-nearList.col[next]);
   v-=.001*abs(i-j)+2*(i+1==j)+.006*rank;
   int pos=size++;
   while(pos&&key[pos-1]<v){key[pos]=key[pos-1];ranked[side][u][pos]=ranked[side][u][pos-1];pos--;}
   key[pos]=v;ranked[side][u][pos]={other,placeB<=placeA};
  }
 }
 int recentC[32];int poolSize=0;
 int degree=1,gear=1;
 double floor=.07,ceiling=.49,allow=.62,pace=.7;
 A frozen;
 double keep=.2,baseI=.84;
 V search(const V&p,const A&target,double stop,double intensity=1.){
  if(p.empty()||n<3)return p;
  init(p);aim=target;step+=2000;best.clear();highScore=-1.e20;save();
  double t=sec(),duration=max(1.e-7,stop-t);

  double skip=intensity<1?baseI:0;
  frozen.fill(-1);
  if(skip>0)for(int k=0;k+1<n;k++)if(aim[a[k]]==a[k+1]&&dice.u()<keep)frozen[a[k]]=a[k+1];
  double release=.52,snapshot=0;
  double samples=min(640.,max(65.,duration*3200));
  int checks=0,distance=6;
  double amplitude=ceiling,stepGain=.12;
  if(period)for(int i=0;i<n;i++)for(int j=0;j<2;j++)update(j,i);
  double acceptance=.04*pow(.036,skip);amplitude=.36*pow(.32,skip);

  while(t<stop){
   double portion=(t-stop+duration)/duration;
   if(portion>=release&&release<1){frozen.fill(-1);release=2.;}
   double f=skip+(1.-skip)*portion;
   if(portion>snapshot){archive.push(a);snapshot+=1./samples;}
   strict=f>.975?0:distance;
   if(!strict&&over)project(true);
   tabu=ban;
   beta=inv/unit*(cost>budget?5.:1.+max(0.,1.1-1.6*f));
   fee=threat*(.4+f*f*f*6.6);
   riskW=.000002/unit;
   if(!(checks&7))weak();
   if(period)for(int j=0;j<rows;j++){
    update(warm/n,warm%n);if(++warm==2*n)warm=0;
   }
   if(!(checks&1))edgeW=.001/(max(Q+.001*g,1.)*unit);
   double target=pace*(.035*pow(.036,f));
   if(gear&&checks%4==3){
    double ratio=acceptance/target;
    amplitude=clamp(amplitude*exp(stepGain*clamp(1.-ratio,-1.,1.)),.012,.77);
   }
   if(!gear)amplitude=floor+(ceiling-floor)*(1-f)*(1-f);
   int count=0;
   double aperture=allow*(.36+1.55*f);
   for(int j=0;j<512;j+=degree){
    Action move;
    move.value=-amplitude-aperture;
    for(int r=0;r<degree;r++)propose(move);
    if(move.value>-amplitude){
     commit(move);count++;
     edgeW=.001/(max(Q+.001*g,1.)*unit);
    }else if(move.value>-amplitude-aperture&&limitDepth){
     totalTry++;
     if(grow(move,amplitude,.79*(1.-f),limitDepth)){count++;totalOK++;}
     edgeW=.001/(max(Q+.001*g,1.)*unit);
    }
   }
   inspected+=512;
   acceptance+=.13*(count/512.-acceptance);
   if(over&&checks%256==255)project(false);
   if(getenv("TRACE")&&!(checks%512))fprintf(stderr,"%.3f t %.5f f %.5f miss %d amp %.4f accept %.4f\n",f,points(exact()),points(highScore),over,amplitude,acceptance);
   checks++;t=sec();
  }
  if(getenv("TRACE"))fprintf(stderr,"chains %d hits %d\n",totalTry,totalOK);
  project(false);if(!best.empty())archive.push(best.data());return best.empty()?p:best;
 }
} engine;
Plan planOf(const V&p){
 Plan r;
 r.next[n]=p.front();
 for(int k=0;k<n;k++)r.next[p[k]]=k+1<n?p[k+1]:n,r.rank[p[k]]=k;
 r.rank[n]=n;
 return r;
}
V smithStart(double jitter){
 Plan d;d.next.fill(n);
 V u(n);iota(u.begin(),u.end(),0);
 double x[M];
 for(int j:u)x[j]=pin[j]/(len[j]+.01)*(1+jitter*dice.u());
 sort(u.begin(),u.end(),[&](int a,int b){return x[a]>x[b];});
 for(int k=0;k<n;k++)d.rank[u[k]]=k;
 return decode(d,40.,0.,0.,0.);
}
double groupDiff(const V&a,const V&b){
 auto x=planOf(a),y=planOf(b);
 int gap=0;
 for(int i=0;i<=n;i++)gap+=x.next[i]!=y.next[i];
 return gap;
}
struct Pool{
 struct Item{V p;double y;};
 vector<Item> pop;
 int maxSize=6,generated=0,children=0,admitted=0,repairs=0;
 double worstTime=0,initial=-1e12;
 bool add(const V&p){
  double y=objective(p);
  if(y<-1.e10)return false;
  int closest=-1;double gap=n+3;
  for(int i=0;i<int(pop.size());i++){
   double d=groupDiff(pop[i].p,p);
   if(d<gap)gap=d,closest=i;
  }
  if(closest>=0&&gap<.12*n){
   if(pop[closest].y>=y)return false;
   pop.erase(pop.begin()+closest);
  }else if(int(pop.size())>=maxSize){
   if(y<=pop.back().y)return false;
   if(closest>0&&y>pop[closest].y&&gap<.42*n)pop.erase(pop.begin()+closest);
   else pop.pop_back();
  }
  pop.push_back({p,y});sort(pop.begin(),pop.end(),[](auto&a,auto&b){return a.y>b.y;});
  offer(p);return true;
 }
 // Choose alternating cycles in the bipartite successor matching. The new
 // assignment can contain subtours. Connect them by trading two destinations.
 Plan eax(const V&a,const V&b){
  Plan h=planOf(a),q=planOf(b);A back,seen={},group;
  for(int u=0;u<=n;u++)back[h.next[u]]=u;
  int groups=0;
  for(int u=0;u<=n;u++)if(!seen[u]&&h.next[u]!=q.next[u]){
   int v=u;
   do{seen[v]=1;group[v]=groups;v=back[q.next[v]];}while(v!=u);
   groups++;
  }
  if(groups){
   A flip;int t=0;
   for(int i=0;i<groups;i++)t+=flip[i]=dice(2);
   if(!t)flip[dice(groups)]=1;
   if(t==groups&&groups>1)flip[dice(groups)]=0;
   for(int u=0;u<=n;u++)if(seen[u]&&flip[group[u]])h.next[u]=q.next[u];
  }
  int v=n;
  seen.fill(0);
  do{seen[v]=1;v=h.next[v];}while(v!=n);
  for(int k=0;k<n;k++)if(!seen[k]){
   int best=-1,other=-1;
   double value=-1.e50;
   int u=k;
   do{
    int s=h.next[u];
    for(int i=0;i<=n;i++)if(seen[i]){
     int j=h.next[i];
     double z=utility[i][s]+utility[u][j]-utility[i][j]-utility[u][s]-.0015*abs(h.rank[i]-h.rank[u])+.1*dice.u();
     if(i<n&&s<n&&!nearList.active[i][s])z-=2;
     if(j<n&&!nearList.active[u][j])z-=2;
     if(z>value)value=z,best=u,other=i;
    }
    u=s;
   }while(u!=k);
   do{seen[u]=1;u=h.next[u];}while(u!=k);
   swap(h.next[best],h.next[other]);repairs++;
  }
  int i=h.next[n];
  for(int k=0;k<n;k++){h.rank[i]=(h.rank[i]+q.rank[i]+k)/3;i=h.next[i];}
  return h;
 }
 // Follow a topological path from a to b by inserting the next missing
 // donor prefix. Evaluate interior states and project the best into windows.
 V link(const V&a,const V&b){
  V curr=a,ans;int l=n/8+(n>12?dice(n/4):0),r=n-1-l/2;
  double optimum=-1e100;
  for(int i=0;i<=r;i++){
   if(curr[i]==b[i])continue;
   auto j=find(curr.begin()+i,curr.end(),b[i]);
   rotate(curr.begin()+i,j,j+1);
   if(i<l||dice(5)>0)continue;
   int loss=0;
   for(int k=i+1;k<n;k++){
    int x=curr[k];
    loss+=max(0,max(low[x]-k,k-high[x]));
   }
   double f=objective(curr,false)-unit*(.08*loss+.2*dice.u());
   if(f>optimum)optimum=f,ans=curr;
  }
  if(ans.empty())ans=curr;
  if(objective(ans)>-1.e10)return ans;
  auto x=planOf(ans);
  return decode(x,5,.25,0,0);
 }
 void run(double stop,const V&fallback){
  int want=6;double per=min(.179,.129);
  double stage=max(0.,stop-sec())*.52;
  for(int i=0;i<want&&sec()<stop;i++){
   double t=sec();
   auto p=i?smithStart(dice.u()*4):fallback;
   if(p.empty())p=fallback;
   auto h=planOf(p);
   auto u=engine.search(p,h.next,min(stop,t+min(per,stage/want)));
   add(u);worstTime=max(worstTime,sec()-t);generated++;
  }
  if(pop.empty()){add(fallback);if(pop.empty())return;}
  if(sec()+.025<stop){archive.apply(min(stop,sec()+.025));if(!winner.empty())add(winner);}
  initial=record;
  double duration=.064;
  int style=2;
  while(sec()+.004<stop){
   int count=pop.size();
   int i=min(dice(count),dice(count)),j=dice(count);
   if(i==j)j=(j+1)%count;
   auto &a=pop[i].p,&b=pop[j].p;
   V p;
   Plan h;
   if(style==1||(style==2&&children%2)){
    p=link(a,b);h=planOf(b);
   }else{
    h=eax(a,b);
    p=decode(h,.028+.06*dice.u(),.55+.8*dice.u(),.09,.4,&a);
   }
   if(p.empty())p=a;
   double t=sec();
   auto u=engine.search(p,h.next,min(stop,t+duration),.65);
   if(!winner.empty()&&children%4==2&&sec()+.023<stop){
    auto focused=engine.search(winner,planOf(winner).next,min(stop,sec()+.022),.64);
    add(focused);
   }
   admitted+=add(u);children++;
   if(children%8==0&&archive.count&&sec()+.04<stop){
    archive.apply(min(stop,sec()+.025));if(!winner.empty())add(winner);
   }
  }
 }
} pool;
struct Destroy{
 int passes=0,accepted=0;double solverTime=0,initial=-1.e12;
 void run(double stop,const V&fallback){
  Plan h;
  V x;
  double top=-1.e20;
  int rounds=3;
  for(int k=0;k<rounds&&sec()<stop;k++){
   double start=sec();Plan q;
   model.solve(q);solverTime+=sec()-start;
   for(int j=0;j<5;j++){
    auto p=decode(q,.003+.008*j,.39+.32*j,.16,0);
    if(p.empty())continue;
    double y=objective(p);
    if(y>top)x=p,h=q,top=y;
   }
  }
  if(x.empty())x=fallback,h=planOf(x);
  offer(x);
  auto z=engine.search(x,h.next,min(stop,sec()+.62));
  initial=record;
  if(!winner.empty())z=winner;
  while(sec()+.06<stop){
   auto anchor=z;
   double t=sec();
   model.solve(h,&anchor,.15+.28*dice.u(),.85+.12*dice.u(),false);
   auto guide=planOf(anchor);
   for(int v=0;v<n;v++)h.rank[v]=(h.rank[v]+12*guide.rank[v])/13;
   solverTime+=sec()-t;
   double peak=-1.e20;
   V candidate;
   for(int j=0;j<4;j++){
    auto p=decode(h,.005+.042*j,.73+.18*dice.u(),.06,.23+.13*j,&anchor);
    if(p.empty())continue;
    double y=objective(p);
    if(y>peak)candidate=p,peak=y;
   }
   if(candidate.empty())candidate=anchor;
   auto nxt=engine.search(candidate,h.next,min(stop,sec()+.091),.64);
   if(objective(nxt)>objective(z))z=nxt,accepted++;
   else if(dice(5)==0&&!winner.empty())z=winner;
   passes++;if(passes%6==0&&archive.count&&sec()+.04<stop){archive.apply(min(stop,sec()+.025));if(!winner.empty())z=winner;}
  }
 }
} destroyer;
int main(){
 double limit=realvar("ROUTE_TL",4.70);
 readAll();preprocess();model.setup();nearList.build();
 V p=smithStart(0);offer(p);
 if(p.empty())return 1;
 int mode=0;
 if(n>1&&mode==0)destroyer.run(limit*.957,p);
 else if(n>1&&mode<=2)pool.run(limit*.957,p);
 else if(n>1)engine.search(p,planOf(p).next,limit*.957);
 if(winner.empty()&&n>1)engine.search(p,planOf(p).next,limit);
 archive.apply(limit*.994);
 fprintf(stderr,"archive %d %.7f\n",archive.count,archive.benefit);
 fprintf(stderr,"stats %d %d %d %d %.6f %.6f %d %d %.6f %.6f %.6f %d\n",pool.generated,pool.children,pool.admitted,pool.repairs,pool.worstTime,points(pool.initial),destroyer.passes,destroyer.accepted,destroyer.solverTime,points(destroyer.initial),points(record),engine.chosen);
 finish();
}

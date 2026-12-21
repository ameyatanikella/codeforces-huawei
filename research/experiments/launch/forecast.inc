// Beam of feasible schedules. Each prefix keeps its unresolved incoming
// arc counts, deadline histogram and the bill for advancing each remaining
// job past all others. A reversed search exchanges releases with deadlines.
struct Forecast{
 static constexpr int W=64;
 struct Node{
  short due[505],deg[505],last;
  float bill[505],score;
  uint64_t key;
 } stage[2][W];
 struct Child{
  float score,key;
  short parent,v;
  bool operator<(const Child &b)const{return key>b.key;}
 } best[505*W],link[505][W];
 uint64_t salt[505];
 float val[506][505],subtract[505][505];
 int L[505],H[505],to[505][5],cnt[505];
 vector<int> run(int width,bool rev,float price,float future,float wait,RNG&r,double stop){
  width=clamp(width,1,W);
  double sc=.001+38./QG_EST;
  auto*p=stage[0],*q=stage[1];
  *p=Node{};p[0].last=N;
  for(int i=0;i<N;i++){
   L[i]=rev?N-1-hi[i]:lo[i];H[i]=rev?N-1-lo[i]:hi[i];
   ++p->due[H[i]];p->deg[i]=(rev?succ[i]:pred[i]).size();salt[i]=r.next();
   val[N][i]=-(rev?res[i]:bid[i])/sc;
   for(int j=0;j<N;j++){
    int u=rev?j:i,v=rev?i:j;
    subtract[j][i]=twingrow.bill[u][v]*price;p->bill[i]+=subtract[j][i];
    val[i][j]=(sv(u,v)/QG_EST-.002*rv(u,v)-res[u]-bid[v])/sc;
   }
  }
  for(int i=0;i<N;i++){
   int idx[505];int m=0;
   for(int j=0;j<N;j++)if(rev?canBeAdj(j,i):canBeAdj(i,j))idx[m++]=j;
   cnt[i]=min(5,m);
   partial_sort(idx,idx+cnt[i],idx+m,[&](int a,int b){return val[i][a]>val[i][b];});
   copy_n(idx,cnt[i],to[i]);
  }
  int states=1;
  for(int k=0;k<N;k++){
   if(!(k&15)&&elapsed()>stop)return {};
   int m=0;
   for(int h=0;h<states;h++){
    Node& a=p[h];int tight=k,total=0;
    while(tight<N-1&&(total+=a.due[tight])<tight-k+1)++tight;
    float *row=val[a.last];
    for(int i=0;i<N;i++)if(!a.deg[i]&&L[i]<=k&&H[i]<=tight){
     float base=a.score+row[i]-a.bill[i];
     float f=0;
     if(future>0&&k+1<N){
      f=-.32;
      for(int j=0;j<cnt[i];j++){
       int x=to[i][j];
       if(L[x]<=k+1&&a.deg[x]==0){f=max(f,val[i][x]-a.bill[x]+subtract[i][x]);if(f>0)break;}
      }
     }
     float weight=base+wait/(H[i]+1-k)+future*f;
     best[m++]={base,weight,(short)h,(short)i};
    }
   }
   if(!m)return {};
   int lim=min(width*2,m);
   if(m>lim)nth_element(best,best+lim,best+m);
   sort(best,best+lim);
   int size=0;
   for(int j=0;j<lim&&size<width;j++){
    auto c=best[j];int i=c.v;Node& a=p[c.parent];
    uint64_t key=a.key^salt[i];
    bool seen=false;for(int t=0;t<size;t++)if(q[t].key==key&&q[t].last==i){seen=true;break;}
    if(seen)continue;
    Node& b=q[size];b=a;b.deg[i]=-1;--b.due[H[i]];
    for(int z:rev?pred[i]:succ[i])--b.deg[z];
    for(int z=0;z<N;z++)b.bill[z]-=subtract[i][z];
    b.key=key;b.last=i;b.score=c.score;link[k][size++]=c;
   }
   swap(p,q);states=size;
  }
  vector<int> out,tmp(N);double top=-1e100;
  for(int i=0;i<states;i++){
   for(int k=N-1,j=i;k>=0;--k){
    auto c=link[k][j];tmp[rev?N-1-k:k]=c.v;j=c.parent;
   }
   if(!validOrder(tmp))continue;
   double f=fullCost(tmp)<=B?scoreF(tmp):-1e4-fullCost(tmp)*INV_B;
   if(f>top)top=f,out=tmp;
  }
  return out;
 }
} forecast;

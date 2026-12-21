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
 double bill=realvar("BILL",1.),rate=realvar("RATE",.14);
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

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
 int count=0,collected=0,size=clamp(integer("BANK",3500),0,K-2);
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

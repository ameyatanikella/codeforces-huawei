// Inside-out search over recursively stripped contiguous intervals.
// Each transition removes a short fragment from either end, preserving
// its internal order and attaching it to either end of the child.
// q is the offset of the assembled interval in the resulting permutation.
// The set of enclosed jobs is fixed. Their summed output and price fully
// determine the bill of attaching a fragment. Only the end IDs and score
// enter future link costs. Beam pruning is approximate.
struct Nest{
 static constexpr int K=4,H=7,W=8,M=76,D=2*H+1;
 int mode=0,atoms=2,span=32,shift=3,width=4;
 struct Item{double value,rank;ll dc;short first,last;unsigned char trace;};
 struct Cell{int n;Item v[W];};
 Cell rows[K+1][505][D];
 unsigned char trail[M+1][505][D][W];
 struct Fragment{short low,high,pred,succ;};
 Fragment f[505][K+1];
 double J[505][505];
 ll calls=0,visits=0,built=0,changed=0,total=0,verified=0;
 int longest=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  atoms=mode&1?1:mode&2?4:mode&4?3:2;
  span=mode&8?15:mode&16?52:mode&32?76:32;
  shift=mode&64?1:mode&128?2:mode&256?5:mode&512?7:3;
  width=mode&1024?1:mode&2048?2:mode&4096?8:4;
 }
 void prepare(const State&s){
  for(int i=0;i<N;i++){
   int u=s.p[i];
   for(int j=0;j<N;j++){
    int v=s.p[j];J[i][j]=sv(u,v)*s.invQG-.002*rv(u,v);
   }
   J[i][N]=J[N][i]=0;
   for(int k=1;k<=min(K,N-i);k++){
    int a=-N,b=N,pr=-1,su=N;
    for(int j=i;j<i+k;j++){
     int v=s.p[j];
     a=max(a,lo[v]-j);b=min(b,hi[v]-j);
     for(int x:pred[v])if(s.pos[x]<i)pr=max(pr,s.pos[x]);
     for(int x:succ[v])if(s.pos[x]>=i+k)su=min(su,s.pos[x]);
    }
    f[i][k]={(short)a,(short)b,(short)pr,(short)su};
   }
  }
 }
 void assemble(vector<int>&p,const State&s,int l,int r,int q,int z,int first=-1){
  while(l<r){
   int tag=first<0?trail[r-l][l][q+H][z]:first;
   first=-1;
   if(!tag){for(int i=l;i<r;i++)p[i+q]=s.p[i];return;}
   --tag;
   z=tag%W;tag/=W;
   bool fromR=tag&1,toR=tag&2;
   int k=1+(tag>>2),i=fromR?r-k:l,h=q+(toR?r-k:l);
   for(int t=0;t<k;t++)p[h+t]=s.p[i+t];
   if(fromR)r-=k;else l+=k;
   q=h+(toR?-(r-l):k)-l;
  }
 }
 void check(const State&s,int l,int r,const Item&t,int q){
  // Verify both the cost identity and the precedence/windows of shifted pieces.
  auto p=s.p;
  assemble(p,s,l,r,q,0,t.trace);
  int pos[505];
  ll po=0,cc=0;
  double jj=0;
  for(int j=l;j<r;j++){
   int u=p[j+q];
   int orig=s.pos[u];
   if(orig<l||orig>=r||lo[u]>j+q||hi[u]<j+q)abort();
   cc+=po*PIN[u]-(s.PO[j]-s.PO[l])*PIN[s.p[j]];
   po+=O[u];pos[u]=j;
   if(j>l)jj+=J[s.pos[p[j-1+q]]][orig]-J[j-1][j];
  }
  for(int j=l;j<r;j++){
   int u=p[j+q];
   if(p[pos[u]+q]!=u||pos[u]!=j)abort();
   for(int v:pred[u])if(s.pos[v]>=l&&s.pos[v]<r&&pos[v]>=j)abort();
  }
  if(cc!=t.dc||fabs(jj-cc*INV_B-t.value)>1.e-10||
   s.pos[p[l+q]]!=t.first||s.pos[p[r-1+q]]!=t.last)abort();
  ++verified;
 }
 bool pass(State&s,RNG&rng,double stop){
  prepare(s);
  ++calls;
  int dl[505],dh[505];fill_n(dl,N,-H);fill_n(dh,N,H);
  double best=0;vector<int>result;
  double mix=mode&8192?0.:mode&16384?.9:.35;
  auto tryRoot=[&](int l,int r,const Item&t,double delta){
   if(t.dc+s.cost>B||delta<best+1.e-12)return;
   auto p=s.p;
   assemble(p,s,l,r,0,0,t.trace);
   if(!validOrder(p)||fullCost(p)!=s.cost+t.dc)abort();
   auto trueDelta=scoreF(p)-s.F();
   if(trueDelta>delta+1.e-9&&s.invQG<1.)abort();
   if(trueDelta>best+1.e-12)result=move(p),best=trueDelta,longest=max(longest,r-l);
  };
  bool done=false;
  for(int len=1;len<=min(N,span)&&!done;len++){
   for(int l=0;l+len<=N;l++){
    if(!(l&63)&&elapsed()>stop){done=true;break;}
    int r=l+len,a=l?l-1:N,b=r;
    dl[l]=max<int>(dl[l],f[r-1][1].low);
    dh[l]=min<int>(dh[l],f[r-1][1].high);
    double j0=J[a][l]+J[r-1][b];
    for(int q=max(-shift,-l);q<=min(shift,N-r);++q){
     ++visits;
     Cell &c=rows[len%(K+1)][l][H+q];c.n=0;
     auto save=[&](int x,int y,double val,ll dc,int tag){
      ++built;
      double outside=J[a][x]+J[y][b]-j0;
      double rank=val+mix*outside;
      if(mode&65536){
       double one=J[a][x],two=J[y][b];
       if(l)two=max(two,J[y][a]);
       if(r<N)one=max(one,J[b][x]);
       rank=val+mix*(one+two-j0);
      }
      Item t={val,rank,dc,(short)x,(short)y,(unsigned char)tag};
      if(!q&&tag&&val+outside>best+1e-12)tryRoot(l,r,t,val+outside);
      if(mode&32768&&!(rng.next()&4095))check(s,l,r,t,q);
      int m=-1;
      for(int z=0;z<c.n;z++){
       Item &old=c.v[z];
       if(old.first==x&&old.last==y){
        if(old.value>=val-1.e-12)return;
        c.v[z]=t;return;
       }
       if(m<0||old.rank<c.v[m].rank)m=z;
      }
      if(c.n<width)c.v[c.n++]=t;
      else if(rank>c.v[m].rank)c.v[m]=t;
     };
     if(dl[l]<=q&&q<=dh[l])save(l,r-1,0,0,0);
     for(int k=1;k<=min(len-1,atoms);k++){
      for(int side=0;side<4;side++){
       bool fromR=side&1,toR=side&2;
       if(fromR==toR&&k>1&&!(mode&131072))continue;
       int i=fromR?r-k:l,u=l+(!fromR?k:0),v=r-(fromR?k:0);
       int us=q+(!toR?k:0)+l-u;
       if(abs(us)>shift)continue;
       Fragment t=f[i][k];
       int move=q+(toR?r-k:l)-i;
       if(move<t.low||move>t.high)continue;
       ll dc=0;
       if(fromR!=toR){
        if(fromR?t.pred>=l:t.succ<r)continue;
        dc=(s.PO[v]-s.PO[u])*(s.PP[i+k]-s.PP[i])-(s.PO[i+k]-s.PO[i])*(s.PP[v]-s.PP[u]);
        if(fromR)dc=-dc;
       }
       Cell &h=rows[(len-k)%(K+1)][u][H+us];
       int cut=fromR?v:u;
       double add=-J[cut-1][cut]-dc*INV_B;
       for(int z=0;z<h.n;z++){
        Item w=h.v[z];
        int tag=1+((k-1)*4+side)*W+z;
        if(toR)save(w.first,i+k-1,w.value+add+J[w.last][i],w.dc+dc,tag);
        else save(i,w.last,w.value+add+J[i+k-1][w.first],w.dc+dc,tag);
       }
      }
     }
     for(int z=0;z<c.n;z++)trail[len][l][H+q][z]=c.v[z].trace;
    }
   }
  }
  if(result.empty())return false;
  ++changed;
  for(int i=0;i<N;i++)total+=result[i]!=s.p[i];
  s.init(result);offerBest(s);
  return true;
 }
 void run(State&s,RNG&rng,double stop){
  init();
  while(elapsed()<stop&&pass(s,rng,stop)){}
  fprintf(stderr,"nest %lld %lld %lld %lld %lld %d %lld\n",calls,visits,built,changed,total,longest,verified);
 }
};

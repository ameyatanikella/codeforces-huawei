// Temporarily contract a path into intact chains. Both incoming and
// outgoing lists now index endpoints. No constituent can separate until
// the outer iteration finishes, including in a recursive repair.
struct Lump{
 int mode=0;
 long attempts=0,rounds=0,steps=0,taken=0,levels=0,checked=0,earned=0;
 double spent=0;
 int heads[505],tails[505],size=0;
 int out[505][24],in[505][12],no[505],ni[505],front[505],back[505],fixed[505];
 void group(const State&s,RNG&r){
  ++rounds;
  double d[505],scratch[505];
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];
   unsigned e=junction[u][v];
   double gap=((e&524287)*.001*s.invQG-(e>>19)*.000002-res[u]-bid[v])/scal;
   double prior=0;
   if(!(mode&16))for(int j=0;j<recent.count;j++)prior+=recent.next[u][j]==v;
   if(mode&32)gap=0;
   d[i]=scratch[i]=gap+.018*prior+(mode&8?.4:.08)*r.uni();
  }
  int cut=(mode&1?55:mode&2?23:mode&4?14:mode&64?16+r.range(50):36)*N/100;
  nth_element(scratch,scratch+cut,scratch+N-1);
  fill_n(front,N,0);fill_n(back,N,0);fill_n(fixed,N,-1);
  size=0;
  for(int i=0,b=0;i<N;i++){
   if(i+1<N&&d[i]>scratch[cut]&&i-b<12){
    fixed[s.p[i]]=s.p[i+1];continue;
   }
   int v=heads[size]=s.p[b],u=tails[size]=s.p[i];
   front[v]=back[u]=i-b+1;
   ++size;b=i+1;
  }
  levels+=size;
  for(int j=0;j<size;j++){
   int u=tails[j],v=heads[j],a=0,b=0;
   for(int t=0;t<PREFN[u];t++){
    int y=PREF[u*24+t]&65535;
    if(front[y]&&y!=v)out[u][a++]=y;
   }
   for(int t=0;t<nr[v];t++){
    int x=invQ[v][t];
    if(back[x]&&x!=u)in[v][b++]=x;
   }
   no[u]=a;ni[v]=b;
  }
 }
 bool boundary(const State&s,int i)const{return i==N||(i>=0&&i<N&&front[s.p[i]]);}
 int jump(const State&s,int i,int j,int n,bool side)const{
  int k=side?j:i;
  for(int t=0;t<n;t++){
   if(side){
    if(k==N)return j;
    k+=front[s.p[k]];
   }else{
    if(!k)return i;
    k-=back[s.p[k-1]];
   }
   if(i>j&&(k>=i||k<=j))return j;
  }
  return k;
 }
 void verify(const State&s,const WindowPenalty&w){
  ++checked;
  ll g,e;fullGEi(s.p,g,e);
  if(s.cost>B||fullCost(s.p)!=s.cost||g!=s.Gi||e!=s.Ei)abort();
  int d=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   if(s.pos[u]!=i||w.distance(u,i)>8)abort();
   if(fixed[u]!=-1&&s.at(i+1)!=fixed[u])abort();
   for(int p:pred[u])if(s.pos[p]>=i)abort();
   d+=w.multiplier[u]*w.distance(u,i);
   if(w.total&&w.prefix[i+1]!=d)abort();
  }
  if(d!=w.total)abort();
 }
 bool propose(const State&s,Move&m,RNG&r){
  int slot=r.range(size),u=tails[slot],v=heads[slot];
  if(r.range(2)){
   if(!no[u])return false;
   v=out[u][r.range(min(no[u],8))];
  }else{
   if(!ni[v])return false;
   u=in[v][r.range(min(ni[v],8))];
  }
  int i=s.pos[u]+1,j=s.pos[v];
  if(i==j||i==j+1)return false;
  int k=jump(s,i,j,1+(r.range(8)==0?r.range(4):0),r.range(2));
  if(k==i||k==j)return false;
  m.a=min({i,j,k});m.c=max({i,j,k})-1;m.b=i+j+k-m.a-m.c-1;
  deltaBlock(s,m);
  return true;
 }
} lump;

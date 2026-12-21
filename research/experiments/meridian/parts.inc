// Build a matching on runs of links that the current route and
// previous good routes share. This is only a proposal graph. The live
// tour is still free to split any run and pays every original charge.
struct Parts{
 static constexpr int K=4,W=16;
 struct Cell{
  int n=0,x[K];float z[K];
  void clear(){n=0;}
  void add(float v,int j){
   if(n==K&&v<=z[K-1])return;
   int p=min(n,K-1);
   while(p&&v>z[p-1])x[p]=x[p-1],z[p]=z[p-1],p--;
   x[p]=j;z[p]=v;n=min(n+1,K);
  }
 } out[505],in[505];
 struct Part{
  int a,b,l,h,first,last;
  float cost[W];
  int size()const{return b-a;}
 } row[505];
 int mode=0,size=0,back[505],fwd[505],next[505],prev[505];
 bool ready=false,face=false;
 double due=.19;
 alignas(32) float rank[505][505];
 float right[505],left[505];
 void run(const State&s,double f){
  if(recent.count<6||f>=.972)return;
  ready=true;due=f+((mode&1)?.024:.053);face=mirrored;size=0;
  int width=(mode&2?8:mode&4?14:11);
  double r=1./(.001+38*min(.01,s.invQG));
  for(int i=0,a=0;i<N;i++){
   int u=s.p[i],v=s.at(i+1);prev[u]=s.at(i-1);next[u]=v;
   out[u].clear();in[u].clear();
   if(v>=0&&i-a<8){
    int cnt=0;
    for(int j=0;j<recent.count;j++)cnt+=recent.next[u][j]==v;
    double q=r*(sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v]);
    if(16.*cnt/recent.count+clamp(5.*q,-4.,3.)>width)continue;
   }
   auto &p=row[size];
   p.a=a;p.b=i+1;p.first=s.p[a];p.last=u;
   p.l=0;p.h=N-p.size();
   for(int k=a;k<=i;k++){
    int y=s.p[k];
    back[y]=k-a+1;fwd[y]=i+1-k;
    p.l=max(p.l,lo[y]-k+a);p.h=min(p.h,hi[y]-k+a);
    if(!(mode&8)){
     for(int h:pred[y])if(s.pos[h]<a)p.l=max(p.l,s.pos[h]+1);
     for(int h:succ[y])if(s.pos[h]>i)p.h=min(p.h,s.pos[h]-p.size());
    }
   }
   double first=1e9;
   ll op=s.PO[i+1]-s.PO[a],pin=s.PP[i+1]-s.PP[a];
   double xx[W];
   for(int h=0;h<W;h++){
    int k=(h*N+N/2)/W;
    int d=max({0,p.l-(h+1)*N/W,h*N/W-p.h});
    double z=(s.PO[k]*pin-s.PP[k]*op)*INV_B*r;
    xx[h]=z+.103*min(d,12)+.002*d;
    first=min(first,xx[h]);
   }
   for(int h=0;h<W;h++)p.cost[h]=xx[h]-first;
   left[size]=float(res[u]*r);right[size]=float(bid[p.first]*r);
   ++size;a=i+1;
  }
  for(int i=0;i<size;i++){
   auto &a=row[i];int u=a.last;
   for(int j=0;j<size;j++){
    auto &b=row[j];int v=b.first;
    float &z=rank[i][j];z=-1e3f;
    if(i==j||weight[u][v]<-10)continue;
    float price=.95f;
    for(int k=0;k<W;k++)price=min(price,a.cost[k]+b.cost[k]);
    float gap=min(12,max({0,a.l+a.size()-b.h,b.l-a.h-a.size()}));
    float drift=min(1.,double(abs(b.a-a.b))/N);
    z=r*(sv(u,v)*s.invQG-.002*rv(u,v))-(mode&16?.24f:.64f)*price-.03f*gap-.19f*drift;
   }
  }
  for(int t=0;t<(mode&32?0:4);t++)for(int i=0;i<size;i++){
   float best=-1.e3,second=best;
   for(int j=0;j<size;j++){
    float x=t&1?rank[j][i]-left[j]:rank[i][j]-right[j];
    if(x>second){second=min(best,x);best=max(best,x);}
   }
   if(best<-20)continue;
   if(second<-20)second=best;
   float &p=t&1?right[i]:left[i];
   p+=.67f*(.57f*best+.43f*second-p);
  }
  for(int i=0;i<size;i++){
   int u=row[i].last;
   for(int j=0;j<size;j++){
    if(j==i+1||rank[i][j]<-20)continue;
    int v=row[j].first;
    float gain=rank[i][j]-.84f*(left[i]+right[j]);
    out[u].add(gain,v);in[v].add(gain,u);
   }
  }
 }
 int count(const State&s,int u,bool before)const{
  int k=1;
  if(before){
   int i=s.pos[u];
   while(k<back[u]&&k<=i&&prev[s.p[i+1-k]]==s.p[i-k])k++;
  }else{
   int i=s.pos[u];
   while(k<fwd[u]&&i+k<N&&next[s.p[i+k-1]]==s.p[i+k])k++;
  }
  return k;
 }
 int offer(int u,int e,uint64_t x)const{
  if(!ready||face!=mirrored||mode&64||int((x>>50)&7)>((mode&128)?5:2))return e;
  auto &q=out[u];if(!q.n)return e;
  return q.x[((x>>54&255)*q.n)>>8];
 }
};
static Parts parts;

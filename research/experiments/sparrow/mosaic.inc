// Variable-scale search in a contracted graph. Each part keeps its own
// agent count, output total, input price, placement interval and projected
// DAG edges. Only joins between parts contribute to marginal edge rewards.
struct Mosaic{
 struct Block{
  int a,b,L,H,x,y;
  ll o,p;
  vector<int> before,after;
  int dist(int k)const{return max(0,max(L-k,k-H));}
 } block[505];
 struct Arc{
  int to[16],n;double value[16];
  void add(double v,int j){
   if(n>=12&&v<=value[11])return;
   int p=min(n,11);
   if(n<12)n++;
   while(p&&value[p-1]<v)value[p]=value[p-1],to[p]=to[p-1],p--;
   value[p]=v;to[p]=j;
  }
 };
 struct Change{int a,b,c,next,diff;ll bill;double gain;};
 int n,z[505],pos[505],part[505],offset[505],prefix[505];
 ll po[505],pp[505],cost;
 float edge[505][505],red[505][505];
 int tag[505][505],mark=0,roots=0,accepts=0,records=0;
 Arc out[505],in[505];
 double unit,rate,charge,temp,head,credit;
 int mode,K,D;
 void update(int a,int b){
  for(int j=a;j<b;j++){
   int x=z[j];auto&g=block[x];
   pos[x]=j;
   prefix[j+1]=prefix[j]+g.dist(offset[j]);
   offset[j+1]=offset[j]+g.b-g.a;
   po[j+1]=po[j]+g.o;pp[j+1]=pp[j]+g.p;
  }
  prefix[b]=prefix[b];
 }
 void setup(State&s,RNG&r,double density){
  unit=.001+38*min(.01,s.invQG);
  rate=INV_B/unit;
  auto gain=[&](int u,int v){
   unsigned h=junction[u][v];return ((h&524287)*.001*s.invQG-.000002*(h>>19))/unit;
  };
  double quality[505],best[505];
  for(int k=0;k<N-1;k++){
   int x=s.p[k],y=s.p[k+1];
   double val=gain(x,y)-(mode&1?0:1)*(res[x]+bid[y])/unit;
   if(net.n&&!(mode&128))val+=.32*netStrength(x,y);
   quality[k]=best[k]=val+(mode&2?.17:.075)*clamp(shock[r.next()&65535],-2.,3.);
  }
  int goal=clamp(int((N-1)*density),1,N-2);
  nth_element(best,best+goal,best+N-1);
  int a=0;n=0;
  for(int j=0;j<N;j++){
   if(j<N-1&&quality[j]>best[goal]&&j-a<11)continue;
   auto&g=block[n];
   g.before.clear();g.after.clear();
   g.a=a;g.b=j+1;g.x=s.p[a];g.y=s.p[j];g.L=0;g.H=N;
   for(int t=a;t<=j;t++){
    int v=s.p[t];part[v]=n;
    g.L=max(g.L,lo[v]-t+a);g.H=min(g.H,hi[v]-t+a);
   }
   g.o=s.PO[j+1]-s.PO[a];g.p=s.PP[j+1]-s.PP[a];z[n]=n;n++;a=j+1;
  }
  for(int v=0;v<N;v++)for(int u:succ[v])if(part[v]!=part[u]){
   block[part[v]].after.push_back(part[u]);block[part[u]].before.push_back(part[v]);
  }
  po[0]=pp[0]=prefix[0]=offset[0]=0;update(0,n);
  cost=s.cost;
  for(int i=0;i<=n;i++){
   out[i].n=in[i].n=0;edge[i][n]=edge[n][i]=red[i][n]=red[n][i]=0;
  }
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   auto&g=block[i];auto&h=block[j];
   int x=g.y,y=h.x;
   double val=edge[i][j]=gain(x,y);
   red[i][j]=(res[x]+bid[y])/unit-val;
   if(i==j||!canBeAdj(x,y)||g.L+g.b-g.a>h.H||g.H+g.b-g.a<h.L)continue;
   double ca=((po[j]-po[i])*g.p-(pp[j]-pp[i])*g.o)*rate;
   double cb=((po[i+1]-po[j])*h.p-(pp[i+1]-pp[j])*h.o)*rate;
   int d=offset[j]-(i<j?g.b-g.a:0),p=offset[i+1]-(j<i?h.b-h.a:0);
   double fee=min(clamp(ca,-.45,1.2)+.12*min(8,g.dist(d)),clamp(cb,-.45,1.2)+.12*min(8,h.dist(p)));
   double v=-red[i][j]-.65*fee-.19*abs(i-j)/n;
   out[i].add(v,j);in[j].add(v,i);
  }
 }
 int at(int k)const{return k<0||k>=n?n:z[k];}
 bool legal(int a,int b,int c)const{
  if(b-a<c-b){
   for(int x=a;x<b;x++)for(int y:block[z[x]].after)if(pos[y]>=b&&pos[y]<c)return false;
  }else{
   for(int x=b;x<c;x++)for(int y:block[z[x]].before)if(pos[y]>=a&&pos[y]<b)return false;
  }
  return true;
 }
 void apply(Change m){
  rotate(z+m.a,z+m.b,z+m.c);
  cost+=m.bill;
  update(m.a,m.c);
  if(m.diff)for(int i=m.c+1;i<=n;i++)prefix[i]+=m.diff;
 }
 bool grow(RNG&r,int g,int depth,double room,double &net0){
  int u=at(g-1),v=at(g);
  Change want{};
  double best=depth?-.05-temp:0.,high=0,real=0;
  int f=min(out[u].n,K),h=min(in[v].n,K);
  int span=f+h;
  bool first=depth==D;
  double jitter=first?temp*1.08:temp*.32;
  int trials=first?min(span,mode&32?5:10):span;
  int rotateStart=r.range(2);
  for(int q=0;q<trials;q++){
   int t=f==h?(q>>1)+(((q+rotateStart)&1)?f:0):q;
   int i=g,j=g;
   if(t<f)j=pos[out[u].to[t]];
   else i=pos[in[v].to[t-f]]+1;
   if(i==j||i==j+1)continue;
   int xi=at(i-1),yi=at(i),xj=at(j-1),yj=at(j);
   double old=edge[xi][yi]+edge[xj][yj],base=edge[xi][yj]-old;
   ll q0=po[j]-po[i],q1=pp[j]-pp[i];
   int tries=mode&64?6:4;
   for(int y0=0;y0<tries;y0++){
    int gap=1+(y0>>1);
    int k=y0&1?i-gap:j+gap;
    if(i<j?(k<0||k>n):(k>=i||k<=j))continue;
    int a=min({i,j,k}),c=max({i,j,k}),b=i+j+k-a-c;
    int x=at(k-1),y=at(k);
    ll dc=(po[k]-po[i])*q1-(pp[k]-pp[i])*q0;
    double true0=base+edge[xj][y]+edge[x][yi]-edge[x][y]-dc*rate;
    double rem=true0+room;
    int debt=prefix[c]-prefix[a];double bound=rem+charge*debt;
    if(bound<best-.98||cost+dc>B)continue;
    if(tag[xi][yj]==mark||tag[xj][y]==mark||tag[x][yi]==mark)continue;
    int la=offset[b]-offset[a],lb=offset[c]-offset[b],change=-debt;
    auto calc=[&](int l,int h,int by){
     for(int t=l;t<h;t++){
      int d=block[z[t]].dist(offset[t]+by);
      if(d>6)return false;
      change+=d;
      if(rem-change*charge<=best-.98)return false;
     }
     return true;
    };
    if(!calc(a,b,lb)||!calc(b,c,-la))continue;
    rem-=charge*change;
    double z0=red[xi][yj],z1=red[xj][y],z2=red[x][yi];
    double mx=max({z0,z1,z2});
    double adv=rem+(depth?min(.88,credit*mx):0);
    if(adv<best-.22&&rem<=0)continue;
    double key=rem>1e-12?1.5+rem:adv;
    key+=jitter*clamp(shock[r.next()&65535],-2.,3.);
    if(key<=best||!legal(a,b,c))continue;
    int hole=z0==mx?xi:z1==mx?xj:x;
    if(hole==n&&rem<=0)continue;
    best=key;want={a,b,c,hole,change,dc,true0};high=rem;real=true0;
   }
  }
  if(!want.c)return false;
  for(int k:{want.a,want.b,want.c})tag[at(k-1)][at(k)]=mark;
  apply(want);
  if(high>1e-12||(depth>0&&grow(r,pos[want.next]+1,depth-1,high,net0))){
   net0+=real;return true;
  }
  want.b=want.a+want.c-want.b;want.diff=-want.diff;want.bill=-want.bill;
  apply(want);return false;
 }
 void run(State&s,RNG&r,double end,int opt){
  if(N<12)return;
  mode=opt;
  D=mode&256?12:mode&512?3:7;K=mode&1024?4:7;
  credit=mode&2048?.8:.96;
  double T=mode&4096?.08:mode&8192?.025:.047;
  int epoch=0;
  while(elapsed()<end){
   s=BEST;
   double density=mode&4?.35:mode&8?.72:mode&16?.94:.27+.46*r.uni();
   setup(s,r,density);
   epoch++;
   double high=0,acc=0;
   int count=mode&16384?8192:mode&32768?512:2048;
   for(int z0=0;z0<count;z0++){
    if(!(z0&15)&&elapsed()>=end)break;
    roots++;mark++;
    double f=double(z0)/count;
    temp=T*(1.-.7*f);charge=mode&65536?.8:.045+.20*f*f;
    int g=r.range(n+1);
    for(int u=0;u<2;u++){
     int k=r.range(n+1);
     if(red[at(k-1)][at(k)]+.10*(r.uni()-.5)>red[at(g-1)][at(g)])g=k;
    }
    double x=0;
    if(!grow(r,g,D,coins[r.next()&4095]*temp,x))continue;
    accepts++;acc+=x;
    if(prefix[n]||acc<=high+1.e-9)continue;
    auto p=s.p;
    int at0=0;
    for(int i=0;i<n;i++){
     auto &u=block[z[i]];for(int j=u.a;j<u.b;j++)p[at0++]=s.p[j];
    }
    if(mode&131072){
     if(!validOrder(p)||fullCost(p)!=cost)abort();
    }
    if(validOrder(p)&&cost<=B&&scoreF(p)>BEST_F+1e-12){
     State t;t.init(p);offerBest(t);records++;high=acc;
    }
   }
  }
  fprintf(stderr,"epochs %d roots %d accepted %d records %d\n",epoch,roots,accepts,records);
 }
} mosaic;

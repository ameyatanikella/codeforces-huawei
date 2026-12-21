// Form X Y by splitting a whole corridor into two stable subsequences.
// The offset of R depends on the final length of L. Keep the interval
// of possible lengths explicitly instead of guessing an insertion site.
struct SplitJoin{
 int mode=0;
 long long tried=0,ready=0,steps=0,finals=0,wins=0,plus=0,nonlocal=0;
 int width=8;
 double spanScale;
 struct Node{
  int x,y,n,lo,hi;
  ll ro,rp,dc;
  double val;
  uint64_t bits[8];
 };
 struct Edge{double key,val;ll dc;int p,l,h;bool r;};
 void setup(const State&s){
  mode=atoi(envs("MODE","0"));
  width=mode&1?2:mode&2?16:mode&4?32:8;
  spanScale=.001+38*min(.01,s.invQG);
 }
 bool jump(State&s,RNG&r,double temp,double price){
  tried++;
  int u=r.range(N),v=-1;
  if(mode&8){
   double mx=-1e30;
   for(int z=0;z<5;z++){
    int k=r.range(N-1),i=s.p[k],j=s.p[k+1];
    double gap=res[i]+bid[j]-sv(i,j)*s.invQG+.002*rv(i,j);
    if(gap>mx)mx=gap,u=r.range(2)?i:j;
   }
  }
  if(r.range(2)&&nr[u]){v=u;u=invQ[v][r.range(min(nr[v],mode&16?10:5))];}
  else if(PREFN[u])v=PREF[24*u+r.range(min(PREFN[u],mode&16?12:6))]&65535;
  if(v<0||u==v||s.pos[u]+1==s.pos[v])return false;
  bool rev=s.pos[u]>s.pos[v];
  if(((mode&32)&&rev)||((mode&64)&&!rev))return false;
  if(!canBeAdj(u,v))return false;
  int U=s.pos[u],V=s.pos[v],dist=abs(U-V);
  if(dist<3||dist>(mode&128?30:mode&256?105:505))return false;
  auto at=[&](int i){return i<0||i>=N?N:s.p[i];};
  const double slope=.001*s.invQG,fee=INV_B*price;
  auto value=[&](int i,int j){
   unsigned a=junction[i][j];
   return (a&524287)*slope-(a>>19)*.000002-(i<N?res[i]:0)-(j<N?bid[j]:0);
  };
  auto pick=[&](bool left,int cap){
   if((mode&512)||r.range(4)==0)return 1;
   if((mode&1024)||r.range(5)==0)return 1+r.range(cap);
   double mx=-1e30;int best=1;
   for(int i=1;i<=cap;i++){
    int t=left?U-i:V+i-1;
    double f=left?value(at(t),at(U+1)):value(at(V-1),at(t+1));
    f-=value(at(t),at(t+1));f+=shock[r.next()&65535]*spanScale*.064;
    if(f>mx)mx=f,best=i;
   }
   return best;
  };
  int maxlen=mode&2048?16:7;
  int m=pick(true,min({U+1,maxlen,rev?dist-1:N}));
  int n=pick(false,min({N-V,maxlen,rev?dist-m:N}));
  int A=U-m+1,E=U+1,H=V,J=V+n;
  int a=rev?H:A,b=rev?J:E,c=rev?A:H,d=rev?E:J;
  int L=c-b,q=m+n;
  if(L<1)return false;
  int left=0,right=L;
  for(int i=0;i<q;i++){
   int h=i<m?s.p[A+i]:s.p[H+i-m];
   left=max(left,lo[h]-a-i);right=min(right,hi[h]-a-i);
   if(left>right)return false;
   if(rev&&i<m)for(int j=H;j<J;++j)if(isAnc(h,s.p[j]))return false;
  }
  int pre=at(a-1),post=at(d),front=at(A),back=at(J-1);
  ll po=s.PO[b]-s.PO[a],pp=s.PP[b]-s.PP[a];
  ll qo=s.PO[d]-s.PO[c],qp=s.PP[d]-s.PP[c];
  ll extra=rev?qo*pp-po*qp:0;
  bool mayL[505],mayR[505];
  int need=0,can=0;
  for(int t=0;t<L;t++){
   int z=s.p[b+t];bool l=true,h=true;
   for(int j=a;j<b;j++)l&=!isAnc(z,s.p[j]);
   for(int j=c;j<d;j++)h&=!isAnc(s.p[j],z);
   l&=a+t>=lo[z];h&=a+q+t<=hi[z];
   if(!l&&!h)return false;
   if(!h)need++;
   if(l)can++;
   mayL[t]=l;mayR[t]=h;
  }
  left=max(left,need);right=min(right,can);if(left>right)return false;
  ready++;
  double first=value(u,v)-value(pre,s.p[a])-value(s.p[b-1],s.p[b])
                 -value(s.p[c-1],s.p[c])-value(s.p[d-1],post)-extra*fee;
  for(int j=b+1;j<c;++j)first-=value(s.p[j-1],s.p[j]);
  Node pool[2][32];
  Node *cur=pool[0],*nxt=pool[1];int cnt=1;
  cur[0]={pre,back,0,left,right,0,0,extra,first,{}};
  int id=r.next()&65535;
  double random=mode&4096?spanScale*.045:0;
  for(int t=0;t<L;++t){
   int z=s.p[b+t];ll oz=O[z],pz=PIN[z];
   ll rightDC=qo*pz-oz*qp;
   int span=0;
   Edge moves[64];
   auto offer=[&](int i,int l,int h,int x,int y,ll inc,bool side){
    auto&o=cur[i];
    double next=o.val-inc*fee+value(side?o.y:o.x,z);
    double key=next;
    if(t+1==L)key+=value(x,front)+value(y,post);
    else{
     if(!(mode&8192)){
      double close=mode&16384?.77:.25;
      key+=close*(value(x,front)+value(y,post));
     }
     if(random)key+=random*shock[(++id)&65535];
    }
    moves[span++]={key,next,o.dc+inc,i,l,h,side};
   };
   for(int i=0;i<cnt;i++){
    auto&o=cur[i];int k=o.n,g=t-k;steps++;
    if(mayL[t]&&k<o.hi&&lo[z]<=a+k&&a+k<=hi[z]){
     const uint64_t*anc=&ANC_BS[z*ANC_W];
     uint64_t bad=0;
     for(int h=0;h<ANC_W;h++)bad|=anc[h]&o.bits[h];
     if(!bad)offer(i,max(o.lo,k+1),o.hi,z,o.y,oz*(pp+o.rp)-(po+o.ro)*pz,0);
    }
    if(mayR[t]){
     int l=max(o.lo,lo[z]-a-q-g),h=min({o.hi,hi[z]-a-q-g,L-g-1});
     if(l<=h)offer(i,l,h,o.x,z,rightDC,1);
    }
   }
   if(!span)return false;
   int take=min(width,span);
   if(span>width)nth_element(moves,moves+width,moves+span,[](const Edge&a,const Edge&b){return a.key>b.key;});
   cnt=0;
   for(int j=0;j<take;j++){
    auto mv=moves[j];auto&o=cur[mv.p];auto&z0=nxt[cnt++];z0=o;
    z0.lo=mv.l;z0.hi=mv.h;z0.dc=mv.dc;z0.val=mv.val;
    if(mv.r){
     z0.y=z;z0.ro+=oz;z0.rp+=pz;z0.bits[z>>6]|=1ULL<<(z&63);
    }else z0.x=z,z0.n++;
   }
   swap(cur,nxt);
  }
  double best=-coins[r.next()&4095]*temp;
  vector<int>ans;
  bool complex=false;
  for(int i=0;i<cnt;i++){
   auto&o=cur[i];
   double upper=o.val+value(o.x,front)+value(o.y,post);
   finals++;
   if(!(mode&32768)&&(upper<=best||s.cost+o.dc>B))continue;
   auto p=s.p;
   int k=a,j=a+o.n+q;
   bool rs=false,split=false;
   for(int y=b;y<c;y++){
    int z=s.p[y];
    if((o.bits[z>>6]>>(z&63))&1)p[j++]=z,rs=true;
    else p[k++]=z,split|=rs;
   }
   for(int y=A;y<E;y++)p[k++]=s.p[y];
   for(int y=H;y<J;y++)p[k++]=s.p[y];
   if(mode&32768){
    ll g,e;fullGEi(p,g,e);
    double delta=(g-s.Gi)*slope-(e-s.Ei)*.000002-o.dc*fee;
    if(fullCost(p)!=s.cost+o.dc||!validOrder(p)||abs(delta-upper)>1e-8){
     fprintf(stderr,"check %d %d %d %d rev %d %.13g %.13g %lld %lld\n",a,b,c,d,rev,delta,upper,fullCost(p)-s.cost,o.dc);abort();
    }
   }
   if(upper<=best||s.cost+o.dc>B)continue;
   double obj=scoreF(p)-s.F()-(price-1)*INV_B*o.dc;
   if(obj>best&&validOrder(p)){best=obj;ans=std::move(p);complex=split;}
  }
  if(ans.empty())return false;
  nonlocal+=complex;
  wins++;plus+=best>0;
  s.init(ans);offerBest(s);
  return true;
 }
 void run(State&s,RNG&r,double deadline){
  setup(s);double start=elapsed(),duration=max(1.e-7,deadline-start);
  while(elapsed()<deadline){
   double f=(elapsed()-start)/duration;
   double temp=mode&65536?0.:spanScale*(mode&131072?.14:.066)*pow(.023,f);
   for(int i=0;i<24;i++)jump(s,r,temp,1.);
  }
  fprintf(stderr,"tried %lld beam %lld steps %lld complete %lld accepted %lld improve %lld split %lld\n",tried,ready,steps,finals,wins,plus,nonlocal);
 }
};

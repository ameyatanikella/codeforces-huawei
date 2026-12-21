// Score alternate third cuts for a targeted join in a batch. A move that
// seems poor may become strong when one of its new edges is repaired.
struct Rake{
 int opt=0,rate=0,count=4;
 double scale,credit,limit;
 void start(){
  opt=atoi(envs("MODE","0"));
  rate=opt&1?12:opt&2?4:opt&4?16:8;
  count=opt&8?7:opt&16?2:4;
  credit=opt&32?.61:opt&64?1.03:.88;
  limit=opt&128?.16:opt&256?.58:.32;
 }
 bool propose(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){
  uint64_t a=r.next(),b=r.next();
  int u=int((uint64_t(uint32_t(a))*N)>>32);
  if(int(a>>56&15)<activeP&&na)u=active[((a>>16&65535)*na)>>16];
  else if(!(a&3)&&BADN)u=BADA[((a>>16&65535)*BADN)>>16];
  int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
  int ref=-1;
  if(int(a>>46&7)<oldP&&recent.count>=4){
   ref=(a>>56)*recent.count>>8;
   v=recent.next[u][ref];
   if(v<0||s.at(i)==v){
    ref=recent.alternative(u,ref,(a>>4)&255);v=recent.next[u][ref];
    if(v<0)return false;
   }
   e=v;
  }
  int j=s.pos[v];if(i==j||i-1==j)return false;
  bool first=e>>16&&(a>>40&3)?bool(e>>17):bool(a>>42&1);
  int x=i==N?N:s.p[i],y=!j?N:s.p[j-1];
  ll q=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
  int g=1,f=1;
  if(ref>=0&&!(opt&512)){
   while(j+g<N&&recent.next[s.p[j+g-1]][ref]==s.p[j+g])++g;
   while(i>f&&recent.next[s.p[i-f-1]][ref]==s.p[i-f])++f;
  }else if(int(a>>43&7)<coalP)g=coalFwd[v],f=coalBwd[u];
  uint32_t l=junction[u][v],h=junction[u][x]+junction[y][v];
  const double slope=s.invQG*.001;
  double th=1./invT;
  double best=-limit*scale,coin0=coins[a>>52]*th;
  int kept=-1;
  auto debt=[&](int a,int b,unsigned t){
   if(a==N||b==N)return 0.;
   return res[a]+bid[b]-(t&524287)*slope+(t>>19)*.000002;
  };
  double d0=debt(u,v,l);
  for(int t=0;t<count;t++){
   bool side=bool(t&1)!=first;
   int gap=(side?g:f)+(t>>1);
   if((opt&1024)&&t>=2)gap=(t>>1);
   if((opt&2048)&&t>=2)gap=1+int((b>>17)&7);
   int k=side?j+gap:i-gap;
   double coin=(opt&4096)?coin0:coins[b&4095]*th;
   b=(b>>9)|(b<<55);
   if(i<j?(k<0||k>N):(k<=j||k>=i))continue;
   int a0=min({i,j,k}),d=max({i,j,k}),c=i+j+k-a0-d;
   if(a0-hi[s.p[a0]]+d-c>8||lo[s.p[c]]-a0>8)continue;
   int o=k?s.p[k-1]:N,z=k<N?s.p[k]:N;
   unsigned lo1=junction[y][z],lo2=junction[o][x];
   uint32_t ge=l+lo1+lo2,old=h+junction[o][z];
   int dg=int(ge&524287)-int(old&524287),dr=int(ge>>19)-int(old>>19);
   ll cost=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;
   double raw=slack+dg*slope-dr*2e-6-cost*price*INV_B+coin;
   if(raw<best-1.04*scale)continue;
   double val=raw;
   if(raw<0)val+=min(-raw-.000001,credit*max({d0,debt(y,z,lo1),debt(o,x,lo2)}));
   if(val>best){
    best=val;carry=coin;kept=k;m.dGi=dg;m.dEi=dr;m.dC=cost;
    m.a=a0;m.b=c;m.c=d-1;
    if(raw>0&&!(opt&8192))break;
   }
  }
  return kept>=0;
 }
} rake;

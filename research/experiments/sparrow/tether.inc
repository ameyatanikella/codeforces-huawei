// Search all landing sites for a directed segment. Rank sites by their
// two new joins, the broken edge, the exact change in bill and the option
// to repair one bad connection. Index by all three cuts so later repair
// chains can move the same segment or fill the same gap. Stored IDs are
// proposals, never proofs of current feasibility.
struct Tether{
 struct Rec{short x,y,u,v;};
 struct Ring{
  Rec q[4];int n=0;
  void push(Rec c){q[n++&3]=c;}
 };
 int mode=0,period=512,tick=0,draw=0,used=0,frequency=16;
 Ring head[505],tail[505],place[505];
 Rec stream[512];
 ll jobs=0,scans=0,cheap=0,offers=0,chosen=0,extra=0,expanded=0,closed=0;
 int cheapwins=0;
 bool from=false;
 void init(){
  mode=atoi(envs("MODE","0"));
  period=mode&1?256:mode&2?2048:512;
  frequency=mode&4?4:mode&8?64:16;
 }
 void clear(){
  used=0;
  for(int i=0;i<N;i++)head[i].n=tail[i].n=place[i].n=0;
 }
 void collect(const State&s,RNG&r,int it,double f,double price,double invT){
  if((it&(period-1))||f<(mode&16?.36:.02))return;
  jobs++;
  int a=(tick++%N);
  if((mode&32)&&BADN&&(r.next()&1))a=s.pos[BADA[r.range(BADN)]];
  int len=(tick/N)%4==0?1:1+r.range(4);
  if(mode&64)len=1;
  if(mode&128)len=coalFwd[s.p[a]];
  if(mode&256)len=2+r.range(9);
  len=min(len,N-a);
  int b=a+len,x=s.p[a],y=s.p[b-1];
  int low=0,high=N-len,relax=mode&512?0:mode&1024?8:2;
  for(int t=a;t<b;t++){
   int u=s.p[t];
   low=max(low,lo[u]-relax-t+a);high=min(high,hi[u]+relax-t+a);
   for(int v:pred[u])if(s.pos[v]<a)low=max(low,s.pos[v]+1);
   for(int v:succ[u])if(s.pos[v]>=b)high=min(high,s.pos[v]-len);
  }
  if(low>=high)return;
  int left=a?s.p[a-1]:N,right=b<N?s.p[b]:N;
  auto val=[&](int u,int v){
   unsigned q=junction[u][v];
   return (q&524287)*s.invQG*.001-(q>>19)*.000002;
  };
  auto loss=[&](int u,int v,double value){return u==N||v==N?0.:res[u]+bid[v]-value;};
  double l0=loss(left,right,val(left,right));
  double rank=-1e20;
  int at=-1;
  double p=(s.PP[b]-s.PP[a])*INV_B;
  double o=(s.PO[b]-s.PO[a])*INV_B;
  double slope=mode&2048?0.:mode&4096?.54:mode&8192?2.1:price;
  double mc=mode&16384?0.:mode&32768?1.14:.71;
  double temp=(mode&65536?0.:mode&131072?1.9:.5)/invT;
  unsigned mask=r.next()&65535;
  bool less=false;
  for(int k=low;k<=high+len;k++){
   if(k>=a&&k<=b)continue;
   if((k<a?k:k-len)<low||(k<a?k:k-len)>high)continue;
   scans++;
   int u=k?s.p[k-1]:N,v=k<N?s.p[k]:N;
   double dx=val(u,x),dy=val(y,v),old=val(u,v);
   double bill=(s.PO[k]-s.PO[a])*p-(s.PP[k]-s.PP[a])*o;
   if((mode&262144)&&bill>0.)continue;
   double alternative=max({l0,loss(u,x,dx),loss(y,v,dy)});
   double option=mc*clamp(alternative-l0,0.,scal);
   double merit=dx+dy-old+option-slope*bill+temp*shock[(mask+k)&65535];
   if(merit>rank)rank=merit,at=k,less=bill<0.;
  }
  if(at<0)return;
  cheap+=less;offers++;
  int u=s.at(at-1),v=s.at(at);
  Rec z={(short)x,(short)y,(short)u,(short)v};
  head[x].push(z);tail[y].push(z);
  if(v>=0)place[v].push(z);
  stream[used++&511]=z;
 }
 bool resolve(const State&s,Rec q,int&a,int&b,int&k,int side){
  a=s.pos[q.x];b=s.pos[q.y]+1;
  if(b<=a||b-a>18)return false;
  int i=q.u<0?0:s.pos[q.u]+1,j=q.v<0?N:s.pos[q.v];
  if((mode&524288)&&i!=j)return false;
  k=side?j:i;
  return k<a||k>b;
 }
 bool propose(const State&s,RNG&r,Move&m){
  if(!used)return false;
  int total=min(used,(mode&1048576)?32:512);
  for(int t=0;t<3;t++){
   int a,b,k;
   if(!resolve(s,stream[(used-1-r.range(total))&511],a,b,k,r.range(2)))continue;
   m.a=min(a,k);m.b=k<a?a:b;m.c=max(b,k)-1;
   deltaBlock(s,m);++chosen;from=true;
   return true;
  }
  return false;
 }
 int list(const State&s,int g,Chronicle::Trio*t,int n){
  if(!used||(mode&2097152))return n;
  auto attempt=[&](Ring&h,int slot){
   int count=min(h.n,mode&4194304?4:2);
   for(int j=0;j<count;j++){
    Rec q=h.q[(h.n-1-j)&3];int a,b,k;
    if(!resolve(s,q,a,b,k,slot==2?1:j%2))continue;
    if(a!=g&&b!=g&&k!=g)continue;
    int i=a,jj=b,z=k;
    if(k==g||b==N)i=k,jj=a,z=b;
    if(a==0&&k!=g)i=b,jj=k,z=a;
    if(i<=0||jj>=N||(i!=g&&jj!=g))continue;
    if(n<91)t[n++]={i,jj,z},++extra;
   }
  };
  attempt(head[s.p[g]],0);attempt(tail[s.p[g-1]],1);
  if(!(mode&8388608))attempt(place[s.p[g]],2);
  return n;
 }
 void show(long a,long b){
  fprintf(stderr,"tether %ld %ld %lld %lld %lld %lld %lld %d %lld %lld %lld\n",a,b,jobs,scans,cheap,offers,chosen,cheapwins,extra,expanded,closed);
 }
} tether;

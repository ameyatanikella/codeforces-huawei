// Pair independent transfers of equal size between two neighborhoods.
// Their long shifts cancel. Only two short stretches change positions.
// Record a transfer by agent identities since the walk keeps moving.
struct Balance{
 struct Slot{short u,t;int seen;};
 struct Bin{Slot q[6];int ptr=0;};
 Bin table[2][8][17][17];
 int mode=0,epoch=0,stale=0,offset=0;
 long long offered=0,tested=0,pairable=0,competitive=0,usable=0,scored=0,kept=0;
 void init(){ mode=atoi(envs("MODE","0"));stale=epoch; }
 void report(){
  if(mode&32768)fprintf(stderr,"seen %lld match %lld usable %lld priced %lld valid %lld score %lld kept %lld\n",offered,tested,pairable,competitive,usable,scored,kept);
 }
 bool pair(State&s,WindowPenalty&w,const Move&p,const Move&q,int d,double coin,double price,double pressure){
  // Block at x moves right up to X, block at y moves left up to Y.
  int x=p.a,X=p.c+1,y=q.b,Y=q.a;
  int l=min(x,Y),m=max(x+d,Y),h=min(y,X),k=max(y+d,X);
  if(m>=h||!(Y<x||Y>x+d)||!(X<y||X>y+d))return false;
  if(m-l>(mode&1?84:42)||k-h>(mode&1?84:42))return false;
  ++pairable;
  ll op=s.PO[x+d]-s.PO[x],pp=s.PP[x+d]-s.PP[x];
  ll oq=s.PO[y+d]-s.PO[y],pq=s.PP[y+d]-s.PP[y];
  Move z;
  z.dGi=p.dGi+q.dGi;z.dEi=p.dEi+q.dEi;
  z.dC=p.dC+q.dC+(1-int(X>y)-int(Y<x))*(oq*pp-op*pq);
  double raw=deltaF(s,z,1,price)+coin;
  int old=w.total?w.prefix[m]-w.prefix[l]+w.prefix[k]-w.prefix[h]:0;
  if(!(mode&32768)&&raw+old*pressure<=0)return false;
  ++competitive;
  auto route=s.p;
  auto deposit=[&](int first,int last,int origin,int target,int donor){
   int at=first;
   if(target<origin){
    copy_n(s.p.data()+donor,d,route.data()+at);
    copy_n(s.p.data()+target,origin-target,route.data()+at+d);
   }else{
    copy_n(s.p.data()+origin+d,target-origin-d,route.data()+at);
    copy_n(s.p.data()+donor,d,route.data()+last-d);
   }
  };
  deposit(l,m,x,Y,y);deposit(h,k,y,X,x);
  if(mode&32768){
   ll g,e;fullGEi(route,g,e);
   if(fullCost(route)-s.cost!=z.dC||g-s.Gi!=z.dGi||e-s.Ei!=z.dEi){
    fprintf(stderr,"balance failure %d %d %d %d d %d dc %lld %lld g %lld %d e %lld %d\n",x,X,y,Y,d,fullCost(route)-s.cost,z.dC,g-s.Gi,z.dGi,e-s.Ei,z.dEi);abort();
   }
  }
  if(raw+old*pressure<=0)return false;
  int diff=-old;
  for(int i=l;i<k;i++){
   if(i==m)i=h;
   int a=route[i],gap=WindowPenalty::distance(a,i);
   if(gap>8)return false;
   diff+=w.multiplier[a]*gap;
  }
  if(raw<=diff*pressure||tide.avoid(s,z,raw))return false;
  ++usable;
  int pos[505];
  for(int j=0;j<N;j++)pos[route[j]]=j;
  for(int j=0;j<d;j++){
   int u=s.p[x+j],v=s.p[y+j];
   for(int b:succ[u])if(pos[b]<pos[u])return false;
   for(int a:pred[v])if(pos[a]>pos[v])return false;
  }
  ++scored;
  s.init(route);w.init(s);w.prefix[0]=0;
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
  if(mode&32768){
   for(int a=0;a<N;a++)for(int b:succ[a])if(pos[a]>=pos[b])abort();
  }
  tide.record(s);
  if(!w.total)offerBest(s);
  kept++;return true;
 }
 bool tryOne(State&s,WindowPenalty&w,const Move&m,double raw,double coin,double price,double pressure,double stage){
  if(m.type||!isfinite(raw)||stage<(mode&2?.08:mode&4?.58:.26))return false;
  if(raw+coin<-(mode&8?.40:mode&16?.04:.16)*scal)return false;
  int a=m.a,b=m.b,c=m.c+1;
  bool r=b-a<=c-b;int n=min(b-a,c-b);
  if(n>(mode&32?8:4)||c-a<n+4)return false;
  if((mode&64)&&!precedenceBlock(s,m))return false;
  ++epoch;++offered;
  int u=s.p[r?a:b],v=r?(c==N?N:s.p[c]):s.p[a];
  int off=(mode&128)?((epoch>>5)&31):0;
  int i=(a+off)>>5,j=(c+off)>>5;
  auto &put=table[r][n-1][i][j],&get=table[!r][n-1][i][j];
  bool duplicate=false;
  for(int t=0;t<6;t++)duplicate|=put.q[t].seen>stale&&put.q[t].u==u&&put.q[t].t==v;
  if(!duplicate){
   put.q[put.ptr++]={short(u),short(v),epoch};
   if(put.ptr==6)put.ptr=0;
  }else if(mode&256)return false;
  int life=mode&512?1000:mode&1024?90000:16000;
  double factor=mode&2048?1.65:mode&4096?.57:1.;
  for(int t=0;t<(mode&8192?2:6);t++){
   Slot old=get.q[(get.ptr+5-t)%6];
   if(old.seen<=max(stale,epoch-life))continue;
   int h=s.pos[old.u],g=old.t==N?N:s.pos[old.t];
   if(h+n>N||(r?g>=h:g<=h+n))continue;
   Move w2;w2.a=r?g:h;w2.b=r?h:h+n;w2.c=(r?h+n:g)-1;
   deltaBlock(s,w2);tested++;
   if(pair(s,w,r?m:w2,r?w2:m,n,coin*factor,price,pressure))return true;
  }
  return false;
 }
} balance;

// Two disjoint blocks from anywhere in the incumbent can become one
// contiguous pair at a third position. Their best position is a
// maximum of lines on the same two prefix arrays as a single transfer.
struct Dyad {
 int rate=atoi(envs("RATE","64")),li=atoi(envs("LEN","8")),cold=atoi(envs("PURE","0")),sides=atoi(envs("PLACE","0")),mode=atoi(envs("MODE","0"));
 double shear=atof(envs("SHEAR",".065")),eps=atof(envs("EPS",".18")),temp=atof(envs("HEAT","1.25")),gate=atof(envs("TUNE","1.05")),air=atof(envs("AIR","1"));
 ll calls=0,seen=0,tries=0,good=0,wins=0,skips=0;
 int low[3],high[3],ans[505];
 int aa,bb,cc,dd,kk;
 double value(const State&s,int i,int j){
  uint32_t x=sr(s.at(i),s.at(j));return (x&131071)*.001*s.invQG-(x>>17)*.000002;
 }
 struct Block{int l,r,lower,upper;ll o,p;double f;};
 Block find(const State&s,RNG&r,int k,int len,bool right,double unit){
  Block z{};double high=-1e30;
  int L=-10000,H=10000;
  for(int i=1;i<=len;++i){
   int a=right?k:k-i,b=right?k+i:k,t=right?b-1:a;
   int v=s.p[t];
   L=max(L,lo[v]-t);H=min(H,hi[v]-t);
   double gain=value(s,a-1,b)-value(s,a-1,a)-value(s,b-1,b);
   double f=gain+unit*(eps*shock[r.next()&65535]-shear*i);
   if(f>high){high=f;z={a,b,L+a,H+a,s.PO[b]-s.PO[a],s.PP[b]-s.PP[a],gain};}
  }
  return z;
 }
 bool attempt(State&s,WindowPenalty&w,RNG&r,double T,double price,double pres){
  ++calls;
  int u=r.range(N);if(na&&r.range(3)==0)u=active[r.range(na)];
  if(!PREFN[u])return false;
  int v=tableQ[u][r.range(32)]&65535;
  if(recent.count&&r.range(6)==0){v=recent.next[u][r.range(recent.count)];if(v<0)return false;}
  int i=s.pos[u]+1,j=s.pos[v];
  if(j==i||j+1==i||j==i+1)return false;
  int p=min(li,i),q=min(li,N-j);
  if(j<i){
   if(i-j<3)return false;
   p=min(p,i-j-2);
  }
  double unit=.001+38*min(.01,s.invQG);
  auto A=find(s,r,i,p,false,unit);
  if(j<i)q=min(q,A.l-j-1);
  auto D=find(s,r,j,q,true,unit);
  int a=A.l,b=A.r,c=D.l,d=D.r,x=b-a,y=d-c;
  if(!(b<c||d<a))return false;
  int lo=max(A.lower,D.lower-x),hi=min(A.upper,D.upper-x);
  if(lo>hi+16)return false;
  int llow=min(a,c),rr=max(b,d);
  ll cross=A.o*D.p-A.p*D.o;
  ll bill=-s.PO[a]*A.p+s.PP[a]*A.o-s.PO[c]*D.p+s.PP[c]*D.o;
  double base=A.f+D.f+value(s,b-1,c);
  double best=mode?T*temp*shock[r.next()&65535]:-T*gate*coins[r.next()&4095];
  int h=-1;ll expens=0;double slack=pres*min(w.total,10);
  int flex=pres?8:0;
  auto scan=[&](int l,int rgt,int offset,ll pay){
   l=max(l,lo+offset-flex);rgt=min(rgt,hi+offset+flex);
   for(int t=l;t<=rgt;t++){
    ++seen;
    ll cost=pay+s.PO[t]*(A.p+D.p)-s.PP[t]*(A.o+D.o);
    int slot=t-offset;
    double f=base+value(s,t-1,a)+value(s,d-1,t)-value(s,t-1,t)-cost*price*INV_B;
    f-=pres*air*4*(max({0,lo-slot,slot-hi}));
    if(mode)f+=T*temp*shock[r.next()&65535];
    if(f+slack>=best&&s.cost+cost<=B)best=f+slack,h=t,expens=cost;
   }
  };
  scan(0,llow-1,0,bill+(a<c?cross:0));
  scan(min(b,d)+1,max(a,c)-1,a<c?x:y,bill+(c<a?cross:0));
  scan(rr+1,N,x+y,bill+(a<c?cross:0));
  if(h<0)return false;
  ++tries;
  int L=min(llow,h),R=max(rr,h),z=L;
  for(int j=L;j<=R;){
   if(j==h){
    copy(s.p.begin()+a,s.p.begin()+b,ans+z);z+=x;
    copy(s.p.begin()+c,s.p.begin()+d,ans+z);z+=y;
   }
   if(j==R)break;
   if(j==a)j=b;else if(j==c)j=d;else ans[z++]=s.p[j++];
  }
  int dg=0,de=0,delta=0,op=s.at(L-1),np=op;
  int *where=high0;
  for(int t=L;t<=R;t++){
   int v=t==R?s.at(R):ans[t],o=s.at(t);
   uint32_t j=sr(np,v),k=sr(op,o);
   dg+=int(j&131071)-int(k&131071);de+=int(j>>17)-int(k>>17);
   np=v;op=o;
   if(t==R)break;
   where[v]=t;
   int d=WindowPenalty::distance(v,t);
   if(d>(pres?8:0))return false;
   if(pres&&!w.freeAll)delta+=w.multiplier[v]*d-w.D[t];
  }
  for(int t=L;t<R;t++)for(int v:pred[ans[t]]){
   if(s.pos[v]>=L&&where[v]>=t)return false;
  }
  ++good;
  double gain=dlogqFast(s.G,s.invQG,dg*.001)-price*expens*INV_B-.000002*de-pres*delta;
  if(gain+T*gate*coins[r.next()&4095]<=1.e-13)return false;
  Move m;m.a=L;m.c=R-1;m.dC=expens;m.dGi=dg;m.dEi=de;
  copy(ans+L,ans+R,s.p.begin()+L);
  s.rebuild(L,R-1);s.cost+=expens;s.Gi+=dg;s.Ei+=de;s.syncGE();
  if(pres)w.update(s,m,delta);
  ++wins;return true;
 }
 int high0[505];
};

// Every precedence violation from rotating X Y has its tail in X and
// its head in Y. Fix them all in a second rotation by moving a short
// interval containing all the heads or all the tails. Try multiple
// insertion locations beyond the blocking jobs.
struct Tunnel{
 int mode=0;
 long long trials=0,clean=0,starts=0,wins=0,deep=0;
 bool open(State&s,WindowPenalty&w,const Move&m,double root,double price,double pressure,double f){
  if(m.type||!isfinite(root)||f<(mode&1?.12:.28))return false;
  if(root<-(mode&2?.35:.105)*scal)return false;
  ++trials;
  int a=m.a,b=m.b,c=m.c+1,x=b-a,y=c-b;
  int U=N,V=N,R=-1,S=-1;
  auto visit=[&](int i,int j){
   U=min(U,i+y);R=max(R,i+y);V=min(V,j-x);S=max(S,j-x);
  };
  if(x<y){for(int i=a;i<b;i++)for(int v:succ[s.p[i]]){int j=s.pos[v];if(j>=b&&j<c)visit(i,j);}}
  else{for(int j=b;j<c;j++)for(int u:pred[s.p[j]]){int i=s.pos[u];if(i>=a&&i<b)visit(i,j);}}
  if(R<0)return false;
  int width=mode&4?4:mode&8?1:2;
  if(min(R-U,S-V)>=width)return false;
  int first=w.delta(s,m,w.before(m),[](int){return false;});
  if(first==w.forbidden)return false;
  double room=root-first*pressure;
  if(room<-.53*scal)return false;
  clean++;
  auto old=array<ll,3>{s.cost,s.Gi,s.Ei};
  turn(s,w,m,first);
  Move best;
  int fee=0;double high=0,base=0;
  bool pass=false;
  for(int dir=0;dir<2;dir++){
   bool right=dir==0;
   if((mode&16)&&(right!=(x<y)))continue;
   if((mode&32)&&(right==(x<y)))continue;
   int l=right?V:U,h=right?S:R;
   for(int i=max({0,h-width+1,right?0:S+1});i<=l;i++){
    for(int j=h+1;j<=min({N,i+width,right?U:N});j++){
     int p=s.p[i],q=s.p[j-1];
     int start=right?R+1:0,end=right?N:V;
     start=max(start,lo[p]+(right?j-i:0)-8);
     end=min(end,hi[p]+(right?j-i:0)+8);
     if(start>end)continue;
     auto check=[&](int k){
      if(k<start||k>end)return;
      Move z;
      z.a=right?i:k;z.b=right?j:i;z.c=(right?k:j)-1;
      if(z.a==a&&z.c+1==c&&z.b==a+y)return;
      deltaBlock(s,z);
      double raw=room+deltaF(s,z,1,price);
      int before=w.before(z);
      if(raw+pressure*before<=high-((mode&64)&&!pass?.61*scal:0.))return;
      int extra=w.delta(s,z,before,[](int){return false;});
      if(extra==w.forbidden)return;
      double val=raw-extra*pressure,peak=val;
      if(val<=0&&(mode&64)&&!pass){
       auto debt=[&](int a,int b){
        if(a<0||b==N)return 0.;
        int x=s.p[a],y=s.p[b];
        return res[x]+bid[y]-sv(x,y)*s.invQG+.002*rv(x,y);
       };
       peak+=min(.61*scal,.91*max({debt(z.a-1,z.b),debt(z.b-1,z.c+1),debt(z.c,z.a)}));
      }
      if((val<=0||pass)&&peak<=high)return;
      if(tide.avoid(s,z,val)||!precedenceBlock(s,z))return;
      if(s.cost+z.dC==old[0]&&s.Gi+z.dGi==old[1]&&s.Ei+z.dEi==old[2])return;
      pass=val>0;high=peak;base=raw;fee=extra;best=z;
     };
     if(mode&128)for(int k=start;k<=end;k++)check(k);
     else{
      for(int t=0;t<min(nr[p],6);t++)check(s.pos[invQ[p][t]]+1);
      for(int t=0;t<min(PREFN[q],8);t++)check(s.pos[PREF[q*24+t]&65535]);
      check(right?c:a);check(right?start:end);
     }
    }
   }
  }
  if(best.b){
   starts++;
   if(pass)turn(s,w,best,fee);
   else{
    prevDepth=layers;
    pass=chainStep(s,w,best,base,price,pressure,prevDepth);
    deep+=pass;
   }
   if(pass){
    if(mode&32768){
     for(int u=0;u<N;u++)for(int v:succ[u])if(s.pos[u]>=s.pos[v])abort();
     if(s.cost!=fullCost(s.p)||(w.total==0&&!validOrder(s.p)))abort();
    }
    ++wins;tide.record(s);
    if(!w.total)offerBest(s);
    return true;
   }
  }
  Move inv=m;inv.b=a+y;inv.dC=-m.dC;inv.dGi=-m.dGi;inv.dEi=-m.dEi;
  turn(s,w,inv,-first);return false;
 }
 void report(){
  if(mode&32768)fprintf(stderr,"trials %lld legal %lld chains %lld accepted %lld deep %lld\n",trials,clean,starts,wins,deep);
 }
} tunnel;

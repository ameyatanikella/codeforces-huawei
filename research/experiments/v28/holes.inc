// A provisional missing agent moves between holes. Charge it once on closure.
static int stepH,reachH;
static double detour,penaltyH;
static bool hole(State&s,WindowPenalty&w,int anchor,double room,double price){
 static State t;
 int i=anchor,x=s.p[i];if(w.D[i])return false;
 bool used[505]={};used[i]=true;
 t=s;
 auto incident=[&](const State&r,int j,int u){
  return PIN[u]*r.PO[j]+O[u]*(r.PP[N]-r.PP[j+1]);
 };
 ll start=incident(s,i,x);
 double q=price*INV_B;
 for(int d=0;d<stepH;d++){
  int a=t.at(i-1),b=t.at(i+1);
  Move best;int to=-1;
  double top=-detour*scal;
  for(int z=0;z<reachH*2;z++){
   int v=z&1?b:a;
   if(v<0||(z/2>=(z&1?nr[v]:PREFN[v])))continue;
   int y=z&1?invQ[v][z/2]:(PREF[v*24+z/2]&65535);
   int j=t.pos[y];
   if(used[j]||abs(i-j)<2||w.D[j]||i<lo[y]||i>hi[y])continue;
   Move h{1,min(i,j),0,max(i,j)};
   deltaSwap(t,h);
   double val=room+(t.Gi+h.dGi-s.Gi)*.001*s.invQG-.000002*(t.Ei+h.dEi-s.Ei)-q*(t.cost+h.dC-s.cost);
   if(val>0&&t.cost+h.dC<=B&&lo[x]<=j&&j<=hi[x]){
    double f=val-(t.Gi+h.dGi-s.Gi)*.001*s.invQG+logq((t.Gi+h.dGi)*.001)-logq(s.G);
    if(f>0){
     auto legal=[&](int v,int k,int other,int l){
      for(int u:pred[v])if((u==other?l:t.pos[u])>=k)return false;
      for(int u:succ[v])if((u==other?l:t.pos[u])<=k)return false;
      return true;
     };
     if(legal(x,j,y,i)&&legal(y,i,x,j)){
      applyMove(t,h);swap(s,t);w.init(s);return true;
     }
    }
   }
   int l=t.at(j-1),r=t.at(j+1);
   ll pending=incident(t,j,x)+(i<j?PIN[x]*(O[y]-O[x]):O[x]*(PIN[y]-PIN[x]));
   double missing=(sv(l,x)+sv(x,r))*s.invQG-.002*(rv(l,x)+rv(x,r));
   double priceH=res[x]+bid[x]+(l<0?-bid[x]:res[l])+(r<0?-res[x]:bid[r]);
   double score=val+q*(pending-start)+penaltyH*priceH-missing;
   if(score<=top)continue;
   bool ok=true;
   for(int u:pred[y])if(u!=x&&t.pos[u]>=i)ok=false;
   for(int u:succ[y])if(u!=x&&t.pos[u]<=i)ok=false;
   if(ok)best=h,to=j,top=score;
  }
  if(to<0)break;
  applyMove(t,best);i=to;used[i]=true;
 }
 return false;
}

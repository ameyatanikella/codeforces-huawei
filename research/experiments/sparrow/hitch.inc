// A directed repair with one missing predecessor and one free tip.
// Permit disconnected intermediate states. Close and charge the reorder
// only if the changed assignments together form one complete path.
struct Hitch{
 OPTS
 int x[22],l[22],idx[22],dest[22],seq[22];
 bool seal(State&s,WindowPenalty&w,int n,int dg,int de,double price,double pressure,double coin){
  ATTEMPT
  for(int i=0;i<n;++i){
   int j=i;
   while(j&&l[j-1]>x[i])l[j]=l[j-1],idx[j]=idx[j-1],j--;
   l[j]=x[i];idx[j]=i;
  }
  for(int i=0;i<n;++i)dest[idx[i]]=i;
  ll crossed=0,sum=s.PO[l[0]];
  int rank=0;
  for(int i=0;i<n-1;i++){
   int j=dest[(idx[rank]+1)%n];
   if(j==n-1)return false;
   seq[i]=j;
   int a=l[j],b=l[j+1];
   crossed+=(sum-s.PO[a])*(s.PP[b]-s.PP[a]);
   sum+=s.PO[b]-s.PO[a];rank=j+1;
  }
  if(dest[(idx[rank]+1)%n]!=n-1)return false;
  CONNECT
  Move m;m.a=l[0];m.c=l[n-1]-1;
  m.dC=crossed;m.dGi=dg;m.dEi=de;
  double gain=deltaF(s,m,1,price)+coin;
  int old=w.before(m);
  bool test=CHECK;
  if(!test&&gain+pressure*old<=0)return false;
  int slot=l[0],change=-old,out[505];
  for(int i=0;i<n-1;i++){
   int j=seq[i];
   for(int k=l[j];k<l[j+1];++k){
    int u=s.p[k];out[slot]=u;
    if(!w.freeAll)change+=w.multiplier[u]*w.distance(u,slot);
    ++slot;
   }
   if(!test&&gain<=pressure*change)return false;
  }
  VERIFY
  if(gain<=pressure*change||tide.avoid(s,m,gain))return false;
  int next[505];
  for(int k=m.a;k<=m.c;k++)next[out[k]]=k;
  for(int k=m.a;k<=m.c;k++)for(int v:succ[out[k]])
   if(s.pos[v]<=m.c&&next[v]<=k)return false;
  copy(out+m.a,out+slot,s.p.begin()+m.a);
  s.rebuild(m.a,m.c);s.cost+=crossed;s.Gi+=dg;s.Ei+=de;s.syncGE();
  w.update(s,m,change);tide.record(s);if(!w.total)offerBest(s);
  SUCCESS
  return true;
 }
 bool go(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  int h=1+r.range(N-1);
  if(BADN&&r.range(4)<3)h=min(N-1,s.pos[BADA[r.range(BADN)]]+1);
  int tip=x[0]=h,dg=0,de=0;
  auto E=[&](int i,int j){return junction[s.p[i-1]][s.p[j]];};
  auto gain=[&](uint32_t v){return (v&524287)*.001*s.invQG-(v>>19)*2.e-6;};
  double coin=coins[r.next()&4095]/invT;
  int depth=mode&2?5:mode&4?17:9,tries=mode&8?1:mode&16?7:3;
  CALL
  for(int n=2;n<=depth;n++){
   int u=s.p[tip-1],j=-1;
   double best=-1e90;
   for(int attempt=0;attempt<tries;attempt++){
    uint64_t bits=r.next();
    int v=tableQ[u][bits&31]&65535;
    if((mode&32)&&recent.count&&((bits>>9)&1))v=recent.next[u][(bits>>36)%recent.count];
    if(v<0||v==u)continue;
    int k=s.pos[v];if(!k)continue;
    int t=0;while(t<n-1&&x[t]!=k)++t;
    if(t!=n-1)continue;
    double claim=gain(E(tip,k))-gain(E(k,k));
    if(mode&64)claim+=res[s.p[k-1]]-res[u];
    if(mode&128)claim-=scal*.35*abs(tip-k)/N;
    claim+=coins[bits>>16&4095]*(mode&256?.18:.07)*scal;
    if(claim>best)best=claim,j=k;
   }
   if(j<0)break;
   x[n-1]=j;
   auto add=E(tip,j),old=E(tip,tip);
   dg+=int(add&524287)-int(old&524287);de+=int(add>>19)-int(old>>19);
   tip=j;
   if(n%2==0||j==h+1)continue;
   add=E(tip,h);old=E(tip,tip);
   if(seal(s,w,n,dg+int(add&524287)-int(old&524287),de+int(add>>19)-int(old>>19),price,pressure,coin))return true;
  }
  return false;
 }
} hitch;

// Alternate between a desired outgoing arc and its installed predecessor
// to find cuts competing for the same jobs. Launch a short, independent
// walk from this connected set. Its chains can cross the boundary. Return
// the best complete schedule from the excursion to the main walk.
struct Circuit{
 int plan=0,at[505],visits=0,n=0,tails[505];
 long calls=0,tried=0,steps=0,taken=0,records=0,saved=0,checked=0;
 double spent=0;
 State keep;
 WindowPenalty tab;
 void insert(int u){
  if(u>=0&&at[u]!=visits)at[u]=visits,tails[n++]=u;
 }
 void gather(const State&s,RNG&r){
  ++visits;n=0;insert(BADN&&!(plan&32)?BADA[r.range(BADN)]:r.range(N));
  int span=min(N,plan&1?8:plan&2?55:20);
  if(plan&4){
   int l=clamp(s.pos[tails[0]]-r.range(span),0,N-span);
   for(int j=l;j<l+span;j++)insert(s.p[j]);
   return;
  }
  for(int t=0;n<span&&t<n;t++){
   int u=tails[t],a=s.pos[u],v=s.at(a+1);
   if(plan&8){insert(v);insert(s.at(a-1));}
   for(int j=0;j<3;j++){
    if(PREFN[u]){
     int y=PREF[24*u+r.range(min(6,PREFN[u]))]&65535;
     insert(s.at(s.pos[y]-1));
    }
    if(v>=0&&nr[v])insert(invQ[v][r.range(min(nr[v],6))]);
   }
   if(recent.count){
    int y=recent.next[u][r.range(recent.count)];
    if(y>=0)insert(s.at(s.pos[y]-1));
   }
  }
 }
 bool propose(const State&s,RNG&r,Move&m){
  int u=tails[r.range(n)],i=s.pos[u]+1,j;
  if(i<N&&nr[s.p[i]]&&r.range(2)){
   int v=s.p[i];
   j=i;i=s.pos[invQ[v][r.range(min(nr[v],7))]]+1;
  }else{
   int v=tableQ[u][r.range(32)]&65535;
   if(recent.count&&r.range(6)==0)v=recent.next[u][r.range(recent.count)];
   if(v<0)return false;
   j=s.pos[v];
  }
  if(i==j||i==j+1)return false;
  bool side=r.range(2);
  int len=r.range(2)?1:r.range(2)?1+r.range(5):side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]];
  if(i<j){
   m.a=side?i:max(0,i-len);m.b=side?j:i;m.c=(side?min(j+len,N):j)-1;
  }else{
   m.a=j;m.b=side?min(i-1,j+len):max(j+1,i-len);m.c=i-1;
  }
  if(m.b==m.a||m.b>m.c)return false;
  deltaBlock(s,m);return true;
 }
 void validate(const State&s,const WindowPenalty&w){
  ll g,r;fullGEi(s.p,g,r);++checked;
  if(g!=s.Gi||r!=s.Ei||s.cost!=fullCost(s.p)||s.cost>B)abort();
  int v=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   if(s.pos[u]!=i||w.distance(u,i)>8)abort();
   for(int p:pred[u])if(s.pos[p]>=i)abort();
   v+=w.multiplier[u]*w.distance(u,i);
   if(w.total&&v!=w.prefix[i+1])abort();
  }
  if(v!=w.total)abort();
 }
 int run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double deadline){
  double start=elapsed(),best=BEST_F;++calls;
  gather(s,r);
  int rounds=plan&16?256:plan&64?4096:1024;
  int moved=0,chosen=0;
  keep=s;tab=w;
  auto merit=[&](){return s.F()-pressure*w.total-(price-1.)*s.cost*INV_B;};
  double top=merit();
  double old=extension;
  for(int k=0;k<rounds;++k){
   if(!(k&255)&&elapsed()>deadline)break;
   double t=(plan&128?.95:plan&256?2.85:1.78)/invT;
   t*=max(.12,1.-double(k)/rounds);
   Move m;
   if(!propose(s,r,m))continue;
   ++tried;
   int before=w.before(m);
   double delta=deltaF(s,m,1,price);
   double room=delta+coins[r.next()&4095]*t;
   if(!(plan&512))room+=relief.add(s,m);
   if(room+before*pressure<=-(plan&1024?.6:.28)*scal||!precedenceBlock(s,m))continue;
   int d=w.delta(s,m,before,[](int){return false;});
   if(d==w.forbidden)continue;
   if(room>d*pressure){
    if(tide.avoid(s,m,room-pressure*d))continue;
    turn(s,w,m,d);
   }else{
    extension=t*recovery;prevDepth=layers;
    if(!chainStep(s,w,m,room,price,pressure,prevDepth))continue;
   }
   ++moved;++steps;tide.record(s);
   if(!w.total)offerBest(s);
   if((plan&65536)&&!(moved&15))validate(s,w);
   double q=merit();
   if(q>top){
    keep=s;tab=w;chosen=moved;top=q;++saved;
   }
  }
  if(!(plan&2048)||!moved){s=keep;w=tab;}else chosen=moved;
  extension=old;
  if(plan&65536)validate(s,w);
  if(chosen){tide.record(s);++taken;}
  records+=BEST_F>best+1.e-13;
  spent+=elapsed()-start;
  return !!chosen;
 }
} circuit;

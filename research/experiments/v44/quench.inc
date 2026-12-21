// Make a small number of uphill changes and then work off the excess
// by descent around every affected boundary, not just the newest one.
struct Patch44{
 int list[100],n;
 int old[505],cuts[4],stamp[505],serial=0;
 Move pick;
 int diff=0;
 double level,scale;
 void push(const State&s,int k){
  if(k>=0&&k<N&&n<95){
   int u=s.p[k];
   if(stamp[u]!=serial)stamp[u]=serial,list[n++]=u;
  }
 }
 double arc(int i,int j,const State&s){
  if(i==N||j==N)return 0.;
  uint32_t h=junction[i][j];
  return (h&524287)*.001*s.invQG-(h>>19)*.000002;
 }
 int select(const State&s,RNG&r){
  int pos=0;double best=-1e15;
  for(int j=0;j<n;j++){
   int u=list[j],v=s.at(s.pos[u]+1);if(v<0)v=N;
   double q=(v==N?0:res[u]+bid[v]-arc(u,v,s))+level*shock[r.next()&65535];
   if(q>best)best=q,pos=j;
  }
  int u=list[pos];list[pos]=list[--n];stamp[u]=0;return s.pos[u]+1;
 }
 bool find(const State&s,const WindowPenalty&w,RNG&r,int g,
           double price,double pressure,double T,bool heat,bool guard){
  int u=s.p[g-1],v=g<N?s.p[g]:N;
  int f=min(PREFN[u],WIDTH),d=v==N?0:min(nr[v],WIDTH);
  double best=heat?-BURDEN*scale:1e-12;
  unsigned seed=r.next();pick.b=0;
  double prior=arc(u,v,s);
  for(int z=0;z<f+d;z++){
   int i=g,j=g;
   if(z<f)j=s.pos[PREF[24*u+z]&65535];
   else i=s.pos[invQ[v][z-f]]+1;
   if(i==j||i==j+1)continue;
   int m=min(i,j),h=max(i,j),t=i==g?u:s.p[i-1],b=i==g?v:(i<N?s.p[i]:N),x=j==g?u:(j?s.p[j-1]:N),y=j==g?v:s.p[j];
   if(guard&&t<N&&old[t]==y)continue;
   double perm=arc(t,y,s)-prior-(i==g?arc(x,y,s):arc(t,b,s));
   double P=(s.PP[j]-s.PP[i])*(price*INV_B),Q=(s.PO[j]-s.PO[i])*(price*INV_B);
   for(int a=0;a<2*DEPTH;a++){
    int l=1+a/2;
    int k=(a&1)?i-l:j+l;
    if(i>j?(k<=m||k>=h):(k<0||k>N))continue;
    int p=k?s.p[k-1]:N,o=k<N?s.p[k]:N;
    if(guard&&((x<N&&old[x]==o)||(p<N&&old[p]==b)))continue;
    double noise=heat?T*shock[(seed+=11389u)&65535]:0;
    double q=perm+arc(x,o,s)+arc(p,b,s)-arc(p,o,s)-(s.PO[k]-s.PO[i])*P+(s.PP[k]-s.PP[i])*Q+noise;
    Move a0;a0.a=min(m,k);a0.c=max(k,h)-1;a0.b=i+j+k-a0.a-a0.c-1;
    int delta=w.before(a0);
    if(q+pressure*delta<=best)continue;
    int v0=w.delta(s,a0,delta,[](int){return false;});
    if(v0==w.forbidden||q-pressure*v0<=best||!precedenceBlock(s,a0))continue;
    deltaBlock(s,a0);
    double z0=deltaF(s,a0,1,price)-pressure*v0+noise;
    if(z0>best)best=z0,pick=a0,diff=v0;
   }
  }
  return pick.b!=0;
 }
 int improvements=0,changed=0,destroyed=0,total=0;
 bool tryIt(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double T,double room){
  ++total;
  ++serial;n=0;scale=.001+38*min(.01,s.invQG);level=RANK*scale;
  for(int k=0;k<N;k++)old[s.p[k]]=s.at(k+1);
  int idx=BADN&&r.range(16)<BIAS?s.pos[BADA[r.range(BADN)]]:r.range(N);
  push(s,idx);push(s,idx-1);push(s,idx+1);
  State save=s;WindowPenalty win=w;
  double start=s.F()-(price-1.)*s.cost*INV_B-pressure*w.total;
  int gain=0,hot=0;
  for(int i=0;n&&i<STEPS;++i){
   int g=select(s,r);bool heat=hot<KICK;
   if(!find(s,w,r,g,price,pressure,T,heat,hot&&i<LOCK))continue;
   hot+=heat;
   turn(s,w,pick,diff);
   int l=pick.a,m=pick.a+pick.c+1-pick.b,h=pick.c+1;
   for(int j:{l,m,h}){
    push(s,j-1);push(s,j-2);push(s,j);
   }
   ++gain;
  }
  if(!gain)return false;
  ++destroyed;
  double q=s.F()-(price-1.)*s.cost*INV_B-pressure*w.total-start;
  if(q> -room&&s.cost<=B&&(!w.total||room>0)){
   improvements+=q>1e-12;++changed;
   if(!w.total)offerBest(s);
   return true;
  }
  s=save;w=win;return false;
 }
};

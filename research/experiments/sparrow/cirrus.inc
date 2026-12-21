// Combine successor permutations via alternating cycles. Cutting one of
// these cycles at two points also allows useful partial exchanges. Closing
// such a fragment introduces exactly one join not in that parent's cycle.
struct Cirrus{
 int mode=0,every=4096,period=0;
 int to[505],pos[505],cut[505],idx[505],from[505],dest[505];
 int g[505],order[505],label[505],cycle[505],begin0[505],width[505],alt[505];
 int size=0,parts=0,n=0,odd=0;
 int seq[505],sites[505],route[505],ans[505],where[505];
 int16_t spare[505];
 ll calls=0,whole=0,frags=0,closed=0,scored=0,valid=0,wins=0,changed=0,legit=0,partial=0;
 double raw=0;
 void init(){
  mode=atoi(envs("MODE","0"));every=mode&1?1024:mode&2?16384:4096;
 }
 void show(){
  fprintf(stderr,"cirrus %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %.8f\n",calls,whole,frags,closed,scored,valid,wins,changed,legit,partial,raw);
 }
 bool build(const State&s,const int16_t*other){
  for(int i=0;i<=N;i++){
   int a=i?s.pos[other[i-1]]+1:0,b=i<N?s.pos[other[i]]:N;
   to[a]=b;
  }
  size=0;
  for(int i=0;i<=N;i++)if(!i||i==N||to[i]!=i)idx[i]=size,cut[size++]=i;
  --size;
  for(int i=0;i<=size;i++){
   from[i]=cut[i]?s.p[cut[i]-1]:N;
   alt[i]=cut[i]==N?N:s.p[cut[i]];
   g[i]=idx[to[cut[i]]];dest[i]=i;label[i]=-1;
  }
  n=parts=odd=0;
  for(int i=0;i<=size;i++)if(label[i]<0&&g[i]!=i){
   int j=i;begin0[parts]=n;
   do{label[j]=parts;cycle[n++]=j;j=g[j];}while(j!=i);
   width[parts]=n-begin0[parts];odd+=width[parts]%2==0;
   parts++;
  }
  return n>=4;
 }
 // The score of each changed link is additive. The exact bill is a sum
 // over intact segments, with their unchanged internal terms cancelled.
 bool move(State&s,WindowPenalty&w,RNG&r,double f,double price,double pressure,double invT){
  if(net.n<8||f<(mode&4?.53:.302)||f>.973)return false;
  ++calls;
  int back=mode&8?55:mode&16?760:195;
  const int16_t*other=net.p[net.n-1-r.range(min(net.n,back))];
  if((mode&32)&&!BEST.p.empty()&&r.range(2)){copy_n(BEST.p.data(),N,spare);other=spare;}
  if(!build(s,other))return false;
  double coin=(mode&64?.0:mode&128?1.42:.64)*coins[r.next()&4095]/invT;
  int best=0,debt=0,took=0;double high=-coin;
  auto trial=[&](int q,bool patch){
   if(q<3||(!patch&&q==n))return;
   if(patch)++frags;else ++whole;
   int at=0,len=0;ll base=0,dc=0;
   for(int i=0;i<size;i++){
    int y=dest[at];if(y==size)return;
    int a=cut[y],b=cut[y+1];
    if(!w.freeAll&&(w.HIK[a]+len-a>8||w.LOK[a]+a-len>8))return;
    seq[i]=y;dc+=(base-s.PO[a])*(s.PP[b]-s.PP[a]);
    base+=s.PO[b]-s.PO[a];len+=b-a;at=y+1;
   }
   if(dest[at]!=size||s.cost+dc>B)return;
   ++closed;
   Move x;x.dC=dc;
   for(int i=0;i<q;i++){
    int y=sites[i];
    unsigned a=junction[from[y]][alt[dest[y]]],b=junction[from[y]][alt[y]];
    x.dGi+=int(a&524287)-int(b&524287);
    x.dEi+=int(a>>19)-int(b>>19);
   }
   double gain=deltaF(s,x,1,price);
   if(!(mode&65536)&&gain+pressure*w.total<=high)return;
   int diff=-w.total,k=0;
   auto refuse=[&](int z){return !(mode&65536)&&gain-pressure*z<=high;};
   for(int i=0;i<size;i++){
    int y=seq[i],a=cut[y],b=cut[y+1];
    if(!w.freeAll){
     if(k==a){if(w.total)diff+=w.prefix[b]-w.prefix[a];}
     else if(!w.run(a,b-1,k-a,diff,refuse))return;
    }
    k+=b-a;
   }
   ++scored;
   gain-=pressure*diff;
   if(!(mode&65536)&&gain<=high)return;
   k=0;
   for(int i=0;i<size;i++){
    int a=cut[seq[i]],b=cut[seq[i]+1];
    for(int j=a;j<b;j++)where[s.p[j]]=k,route[k++]=s.p[j];
   }
   if(mode&65536){
    vector<int> p(route,route+N);
    ll u,v;fullGEi(p,u,v);int cost=0;
    for(int j=0;j<N;j++)cost+=WindowPenalty::distance(p[j],j)*w.multiplier[p[j]];
    if(u!=s.Gi+x.dGi||v!=s.Ei+x.dEi||fullCost(p)!=s.cost+dc||cost!=w.total+diff)abort();
   }
   if(gain<=high||tide.avoid(s,x,gain))return;
   for(int i=0;i<N;i++)for(int v:succ[i])if(where[i]>=where[v])return;
   ++valid;
   best=q;high=gain;debt=w.total+diff;took=patch;
   copy_n(route,N,ans);
  };
  auto clear=[&](int q){for(int j=0;j<q;j++)dest[sites[j]]=sites[j];};
  // Only even permutations of cuts can represent a single path.
  int bound=mode&256?48:mode&512?4:14;
  if(parts>1&&!(mode&1024)){
   int lim=parts<7?min(bound,(1<<parts)-2):bound;
   for(int rep=0;rep<lim;rep++){
    int q=0,parity=0;
    unsigned mask=(parts<=6&&bound>=(1<<parts)-2)?rep+1:unsigned(r.next());
    for(int j=0;j<parts;j++){
     bool use=(mask>>(j&31))&1;
     if(parts>6&&rep<3)use=rep==0?j==0:rep==1?j!=0:j==1;
     if(!use)continue;
     parity^=(width[j]+1)&1;
     for(int t=begin0[j];t<begin0[j]+width[j];t++)dest[cycle[t]]=g[cycle[t]],sites[q++]=cycle[t];
    }
    if(!parity)trial(q,false);
    clear(q);
   }
  }
  if(!(mode&2048))for(int rep=0;rep<bound;rep++){
   int end=cycle[r.range(n)],c=label[end],lim=width[c];
   if(lim<4)continue;
   int first=end,steps=0;double top=-1e20;
   int u=from[end],j=g[end];
   int length=mode&4096?min(lim-1,9):lim-1;
   for(int k=1;k<=lim;k++){
    int left=lim-k+1;
    if(left>=3&&left<=length&&(left&1)){
     int v=alt[j];unsigned e=junction[u][v];
     double score=(e&524287)*.001*s.invQG-(e>>19)*.000002-(v==N?0:bid[v]);
     double rnd=shock[r.next()&65535]*scal*(mode&8192?.14:.04);
     if(score+rnd>top)first=j,steps=left,top=score+rnd;
    }
    j=g[j];
   }
   if(!steps)continue;
   int q=0;
   for(int j=first;j!=end;j=g[j])dest[j]=g[j],sites[q++]=j;
   dest[end]=first;sites[q++]=end;
   if((mode&16384)&&parts>1)for(int j=0;j<parts;j++)if(j!=c&&(width[j]&1)&&(r.next()&1)){
    for(int t=begin0[j];t<begin0[j]+width[j];t++)dest[cycle[t]]=g[cycle[t]],sites[q++]=cycle[t];
   }
   trial(q,true);clear(q);
  }
  if(!best)return false;
  vector<int> p(ans,ans+N);s.init(p);w.total=debt;w.init(s);
  if(w.total)for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
  tide.record(s);
  if(!debt){++legit;offerBest(s);}
  wins++;changed+=best;partial+=took;raw+=high;
  return true;
 }
} cirrus;

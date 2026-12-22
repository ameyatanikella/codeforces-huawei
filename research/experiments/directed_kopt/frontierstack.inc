// Recently changed endpoints get the next sweep. For a fixed boundary
// move one block through the adjacent one. Incremental frontiers stop
// at the first forbidden precedence or window crossing.
struct ActiveSweep{
 int mode=0,seen[505],size=0,list[1010],where[1010];
 bool start=true;
 long runs=0,tested=0,rooted=0,accepted=0,records=0,verified=0,phases=0;
 double spent=0;
 void push(int u){
  if(where[u]>=0)list[where[u]]=list[--size],where[list[size]]=where[u];
  where[u]=size;list[size++]=u;
 }
 int take(const State&s,RNG&r){
  if(start){
   start=false;
   fill_n(where,1010,-1);fill_n(seen,N,-2);
  }
  if(!size||(runs&3)==1){
   int shift=r.range(N);
   for(int j=0;j<N;j++){
    int x=(j+shift)%N;
    int y=s.at(s.pos[x]+1);
    if(seen[x]!=y){
     push(2*x);if(y>=0)push(2*y+1);
     seen[x]=y;
    }
   }
  }
  if(!size||(mode&1024))return r.range(2*N);
  int k=mode&2048?r.range(size):size-1;
  int x=list[k];where[x]=-1;
  if(k!=--size)where[list[k]=list[size]]=k;
  return x;
 }
 template<bool right>bool scan(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,int head){
  int h=s.pos[head]+(right?0:1);
  int spread=mode&1?4:mode&2?20:mode&4?N:9;
  int free=2*N;
  uint64_t stop[8]={};
  auto insert=[&](int j){
   int at=right?N-1-s.pos[j]:s.pos[j];
   stop[at>>6]|=1ULL<<(at&63);
  };
  double temp=(mode&8?.45:mode&16?1.7:.92)/invT;
  double coin=coins[r.next()&4095]*temp;
  double best=mode&32?-.23*scal:0;
  Move choice;int diff=0;
  for(int len=1;len<=spread;len++){
   int b=right?h-len:h+len;if(b<=0||b>=N)break;
   int l=right?b:b-1,x=s.p[l];
   if constexpr(right){
    for(int j:pred[x])insert(j);
    free=min(free,l-lo[x]+8);
   }else{
    for(int j:succ[x])insert(j);
    free=min(free,hi[x]-l+8);
   }
   int base=right?N-b:b,top=N-base;
   int ix=base>>6;
   uint64_t word=stop[ix]&(~0ULL<<(base&63));
   while(!word&&ix+1<(N+63)/64)word=stop[++ix];
   if(word)top=(ix<<6)+__builtin_ctzll(word)-base;
   if(mode&64)top=min(top,24);
   top=min(top,free);
   if(!(mode&128)&&len>4&&len!=(right?coalBwd[s.p[h-1]]:coalFwd[s.p[h]])&&r.range(3))continue;
   bool progress=false;
   for(int z=1;z<=top;z++){
    int i=right?b-z:b+z-1,u=s.p[i];
    if(right?i+len>hi[u]+8:i-len<lo[u]-8)break;
    Move m;m.a=right?i:h;m.b=b;m.c=right?h-1:i;
    ++tested;deltaBlock(s,m);
    int prior=w.before(m);
    double inc=m.dGi*.001*s.invQG-m.dEi*.000002-m.dC*price*INV_B;
    if(mode&256)coin=coins[r.next()&4095]*temp;
    if(inc+coin+prior*pressure+(mode&512?0.:.57*scal)<=best)continue;
    double x0=(mode&512?0.:relief.add(s,m))+coin;
    if(inc+x0+prior*pressure<=best)continue;
    auto refuse=[&](int charge){return inc+x0<=best+pressure*charge;};
    int p=w.delta(s,m,prior,refuse);
    if(p==w.forbidden||refuse(p))continue;
    double actual=deltaF(s,m,1,price)+x0-p*pressure;
    if(actual<=best||tide.avoid(s,m,actual))continue;
    if(mode&65536){
     if(!precedenceBlock(s,m))abort();
     ++verified;
    }
    choice=m;best=actual;diff=p;progress=true;
   }
   if(progress&&best>0&&!(mode&4096))break;
  }
  if(!choice.b)return false;
  double saved=BEST_F;
  if(best<=0||(mode&8192)){
   prevDepth=layers;++rooted;
   if(chainStep(s,w,choice,best+diff*pressure,price,pressure,prevDepth)){
    ++phases;
   }else if(best<=0)return false;
   else turn(s,w,choice,diff);
  }else turn(s,w,choice,diff);
  if(mode&65536){
   ll g,e;fullGEi(s.p,g,e);int t=0;
   for(int i=0;i<N;i++){
    int v=s.p[i];if(s.pos[v]!=i)abort();
    for(int a:pred[v])if(s.pos[a]>=i)abort();
    t+=w.multiplier[v]*w.distance(v,i);
   }
   if(t!=w.total||s.Gi!=g||s.Ei!=e||s.cost!=fullCost(s.p)||s.cost>B)abort();
  }
  ++accepted;tide.record(s);if(!w.total)offerBest(s);
  records+=BEST_F>saved+1.e-12;
  return true;
 }
 bool run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  ++runs;int t=take(s,r);
  if(t&1)return scan<true>(s,w,r,invT,price,pressure,t>>1);
  return scan<false>(s,w,r,invT,price,pressure,t>>1);
 }
} activeSweep;

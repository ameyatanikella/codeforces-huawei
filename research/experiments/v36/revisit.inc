// Allow the walk to branch from an earlier high-value state under the
// current prices. The time, proposal memory and archive all advance.
struct Recall{
 struct Entry{
  short p[505],off[505],count;
  short key[505];
  int revisits;
  double score,tokens;
 };
 static const int M=512;
 Entry vault[M];
 int next=0,rounds=0,moved=0;
 ll volume=0,totalAge=0;
 double diff=0,merc=0;
 int history=atoi(envs("DEPOT","96")),frequency=atoi(envs("HIT","32768"));
 double begin=atof(envs("START",".23")),finish=atof(envs("FINISH",".968"));
 double variance=atof(envs("VAR","1.8")),toll=atof(envs("BIAS","0.65")),avoid=atof(envs("SEEN","1.35")),bias=atof(envs("BILL","1"));
 int style=atoi(envs("STYLE2","0")),delay=atoi(envs("WAIT","1"));
 bool move(State&s,RNG&r,WindowPenalty&w,int it,double frac,double price,double pressure,double temp){
  if(frac<begin||frac>finish)return false;
  Entry &q=vault[next&(M-1)];q.revisits=0;q.count=0;q.score=s.F();q.tokens=s.cost*INV_B;
  for(int i=0;i<N;i++){
   int u=q.p[i]=s.p[i];
   if(w.D[i])q.key[q.count]=u,q.off[q.count++]=w.distance(u,i);
  }
  next++;
  if( it&(frequency-1)||next<=delay)return false;
  rounds++;
  double spread=temp*variance,high=-1.e60;
  int id=0,best=0;
  for(int j=0;j<min(next,history);j++){
   if(j&&j<delay)continue;
   Entry &p=vault[(next-j-1)&(M-1)];
   int fine=0;
   for(int k=0;k<p.count;k++)fine+=p.off[k]*w.multiplier[p.key[k]];
   double d=((p.score-q.score)-(p.tokens-q.tokens)*(price-1.)*bias-(fine-w.total)*pressure)/spread;
   if(style==1&&j&&d<-sqrt(N))continue;
   if(style==2&&j)d=clamp(d,-6.,3.)-.15*abs(d);
   double merit=shock[r.next()&65535]+d-avoid*p.revisits;
   if(!j)merit+=log(1.+min(next,history))*toll;
   if(merit>high)high=merit,id=j,best=fine;
  }
  if(!id)return false;
  Entry &p=vault[(next-id-1)&(M-1)];p.revisits++;
  int count=0;for(int i=0;i<N;i++)count+=p.p[i]!=s.p[i];
  if(!count)return false;
  moved++;volume+=count;totalAge+=id;
  diff+=p.score-q.score-(p.tokens-q.tokens)*(price-1.)-(best-w.total)*pressure;
  merc+=p.tokens-q.tokens;
  s.init(vector<int>(p.p,p.p+N));w.init(s);w.total=best;
  if(w.total)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  if(!best)offerBest(s);
  return true;
 }
} revisit;

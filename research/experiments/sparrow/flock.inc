// Sample a permutation of pieces using exact partial sums. If i is the
// first unused piece then the next piece must lie in [i,i+k). This
// preserves all relative orders at distance k or greater. The mask tells
// which closer pieces have already gone. Each transition subtracts the
// incoming edge of that piece in the reference and prices its inversions
// with all the skipped pieces. Work in log space for positive temperature.
struct Flock{
 static constexpr int M=60,K=9,Count=M*(1<<(K-1));
 static constexpr double fail=-1.e13;
 int m=0,k=0,mode=0,range=0,near=0,group=0,period=0;
 int b[M+1],wait[M][505],own[505],maxStart[M],minStart[M];
 unsigned long long need[M];
 ll out[M],fee[M];
 double edge[M+1][M+1];
 struct Cell{double score[K];} mem[Count];
 double unit=0,slope=0,tau=0,price0=0,pressure0=0;
 RNG r{7571922441ULL};
 double used=0,limit=0,from=0,to=0,heat=0,total=0;
 long calls=0,viable=0,moved=0,positive=0,records=0,delta=0,legal=0;
 ll steps=0,trials=0,samples=0,checks=0;
 void init(double end){
  mode=atoi(envs("MODE","0"));
  k=mode&1?4:mode&2?6:mode&4?7:mode&8?8:5;
  range=mode&16?14:mode&32?48:27;
  group=mode&64?1:mode&128?2:mode&256?3:0;
  period=mode&512?8192:mode&1024?131072:32768;
  heat=mode&2048?0.:mode&4096?.51:mode&8192?1.38:mode&16384?2.1:.96;
  from=mode&32768?.06:mode&65536?.53:mode&131072?.74:.231;
  to=mode&262144?.71:.974;
  limit=end*(mode&524288?.14:mode&1048576?.02:.066);
 }
 void report(long it,long ok){
  fprintf(stderr,"flock %ld %ld %ld %ld %ld %ld %ld %ld %ld %lld %lld %lld %lld %.7f %.7f\n",it,ok,calls,viable,moved,positive,records,delta,legal,steps,trials,samples,checks,total,used);
 }
 int cell(int i,int mask)const{return (i<<(k-1))+(mask>>1);}
 void advance(int &i,int&mask,int d)const{
  mask|=1<<d;int shift=__builtin_ctz(~unsigned(mask));mask>>=shift;i+=shift;
 }
 double earn(int u,int v)const{
  if(u<0||v<0)return 0.;
  unsigned e=junction[u][v];
  return (e&524287)*slope-(e>>19)*.000002;
 }
 void pieces(const State&s){
  int center=r.range(N),width=group?(group==1?2:group==2?3:4):1;
  if(!(mode&2097152)&&BADN&&r.range(4))center=s.pos[BADA[r.range(BADN)]];
  int start=clamp(center-(range*width)/2,0,max(0,N-range*width));
  b[0]=start;
  m=0;
  while(m<range&&b[m]<N){
   int j=b[m],u=s.p[j],len=1;
   if(group==1)len=max(1,min(6,coalFwd[u]));
   if(group==2)len=1+r.range(5);
   if(group==3){
    while(len<9&&j+len<N&&trust[s.p[j+len-1]]>=8)len++;
   }
   b[m+1]=min(N,j+len);m++;
  }
 }
 void setup(const State&s,const WindowPenalty&w,double rate,double pressure,double temp,int grace){
  price0=rate*INV_B;pressure0=pressure;tau=temp;slope=.001*s.invQG;
  for(int i=0;i<m;i++)for(int j=b[i];j<b[i+1];j++)own[s.p[j]]=i;
  for(int i=0;i<m;i++){
   int first=b[i],last=b[i+1],len=last-first;
   fee[i]=s.PP[last]-s.PP[first];out[i]=s.PO[last]-s.PO[first];
   int before=w.total?w.prefix[last]-w.prefix[first]:0;
   need[i]=0;int low=b[0],high=b[m]-len;
   for(int j=first;j<last;j++){
    int u=s.p[j];low=max(low,lo[u]-grace+first-j);high=min(high,hi[u]+grace+first-j);
    for(int v:pred[u])if(s.pos[v]>=b[0]&&own[v]!=i)need[i]|=1ULL<<own[v];
   }
   minStart[i]=low;maxStart[i]=high;
   for(int p=low;p<=high;p++){
    int amount=0;
    if(!w.freeAll)for(int j=0;j<len;j++){
     int v=s.p[first+j];amount+=w.distance(v,p+j)*w.multiplier[v];
    }
    wait[i][p]=amount-before;
   }
  }
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
   int u=s.at(i==m?b[0]-1:b[i+1]-1),v=s.at(b[j]);
   edge[i][j]=earn(u,v)-earn(s.at(b[j]-1),v);
  }
 }
 // Given the previous tail, return the best remaining score, or its
 // log partition value times temperature. Select a continuation only
 // during a separate sampling traversal of the completed table.
 double combine(int prev,int i,int mask,int *pick=nullptr){
  if(i==m)return edge[prev][m];
  const auto &a=mem[cell(i,mask)];
  double hi=fail,y[K];int choice=-1,lim=min(k,m-i);
  for(int d=0;d<lim;d++){
   double x=a.score[d];if(x>fail*.5)x+=edge[prev][i+d];y[d]=x;
   if(x>hi)hi=x,choice=d;
  }
  if(choice<0)return fail;
  if(!tau){if(pick)*pick=choice;return hi;}
  double z=0;
  for(int d=0;d<lim;d++)if(y[d]>fail*.5)z+=y[d]=exp((y[d]-hi)/tau);else y[d]=0;
  if(pick){
   double t=r.uni()*z;
   for(int d=0;d<lim;d++)if((t-=y[d])<0){choice=d;break;}
   *pick=choice;
  }
  return hi+tau*log(z);
 }
 double partition(){
  for(int i=m-1;i>=0;i--){
   int width=min(m-i,k);
   for(int mask=(1<<width)-2;mask>=0;mask-=2){
    auto &v=mem[cell(i,mask)];++steps;
    int t=b[i],hh=mask;
    while(hh){int j=i+__builtin_ctz(hh);t+=b[j+1]-b[j];hh&=hh-1;}
    ll u=0,p=0;
    for(int d0=0;d0<width;d0++){
     v.score[d0]=fail;
     if(mask>>d0&1)continue;
     int j=i+d0;
     if(t>=minStart[j]&&t<=maxStart[j]&&!(need[j]>>i&~static_cast<unsigned long long>(mask))){
      int a=i,h=mask;advance(a,h,d0);
      double z=combine(j,a,h);
      if(z>fail*.5)v.score[d0]=z-price0*(out[j]*p-fee[j]*u)-pressure0*wait[j][t];
      ++trials;
     }
     u+=out[j];p+=fee[j];
    }
   }
  }
  return combine(m,0,0);
 }
 void order(vector<int>&p,const State&s){
  int last=m,i=0,mask=0,t=b[0];p=s.p;
  while(i<m){
   int d=-1;combine(last,i,mask,&d);
   if(d<0)abort();
   int j=i+d;
   for(int h=b[j];h<b[j+1];h++)p[t++]=s.p[h];
   advance(i,mask,d);last=j;
  }
  if(t!=b[m])abort();
  ++samples;
 }
 double measure(const State&s,const WindowPenalty&w,const vector<int>&p,int grace){
  int at[505],debt=0;
  for(int i=0;i<N;i++){
   int u=p[i];at[u]=i;
   int dist=w.distance(u,i);
   if(dist>grace&&i>=b[0]&&i<b[m])return fail;
   debt+=w.multiplier[u]*dist;
  }
  for(int i=0;i<N;i++)for(int v:succ[i])if(at[i]>=at[v])return fail;
  for(int i=0;i<m;i++)for(int j=i+k;j<m;j++)if(at[s.p[b[i]]]>at[s.p[b[j]]])return fail;
  ll g,e;fullGEi(p,g,e);
  return (g-s.Gi)*slope-(e-s.Ei)*.000002-(fullCost(p)-s.cost)*price0-pressure0*(debt-w.total);
 }
 void verify(const State&s,const WindowPenalty&w,int grace,double z){
  int ids[M];iota(ids,ids+m,0);vector<int> p=s.p;
  vector<double> list;
  do{
   int t=b[0];bool ok=true;
   for(int j=0;j<m&&ok;j++){
    for(int i=0;i<j;i++)if(ids[i]>=ids[j]+k)ok=false;
    int x=ids[j];
    for(int i=b[x];i<b[x+1];i++)p[t++]=s.p[i];
   }
   if(ok){
    double a=measure(s,w,p,grace);
    if(a>fail*.5)list.push_back(a);
   }
  }while(next_permutation(ids,ids+m));
  if(list.empty()){if(z>fail*.5)abort();return;}
  double high=*max_element(list.begin(),list.end());
  if(tau>0){
   double a=0;
   for(double v:list)a+=exp((v-high)/tau);
   high+=tau*log(a);
  }
  if(abs(high-z)>1.e-9){
   fprintf(stderr,"partition mismatch k%d m%d %.10f %.10f\n",k,m,high,z);abort();
  }
  checks+=list.size();
  for(int t=0;t<5;t++){
   order(p,s);
   double a=measure(s,w,p,grace);
   if(a<fail*.5||a>z+1.e-10||(!tau&&abs(a-z)>1.e-9))abort();
  }
 }
 void audit(State&s){
  WindowPenalty w;
  for(int u=0;u<N;u++)w.multiplier[u]=4+r.range(17);
  w.init(s);
  for(int q=0;q<6;q++){
   group=q%4;range=6+(q&1);pieces(s);
   double t=q%3==0?0.:(.13+.2*r.uni())*(.001+38*s.invQG);
   int grace=q&2?0:8;
   setup(s,w,.65+.87*r.uni(),r.uni()*.00035,t,grace);
   double z=partition();verify(s,w,grace,z);
  }
  report(0,0);
 }
 bool attempt(State&s,WindowPenalty&w,double phase,double deadline,double price,double pressure,double temp){
  if(phase<from||phase>=to||used>=(.11+phase)*limit)return false;
  double t=elapsed();
  if(t+.012>deadline)return false;
  ++calls;pieces(s);
  int grace=mode&4194304?0:8;
  setup(s,w,mode&8388608?1.:price,pressure,heat*temp,grace);
  double z=partition();
  used+=elapsed()-t;
  if(z<fail*.5)return false;
  ++viable;vector<int> p;order(p,s);if(p==s.p)return false;
  if(mode&16777216){
   double value=measure(s,w,p,grace);
   if(value<fail*.5||value>z+1.e-9||(!tau&&abs(z-value)>1.e-9))abort();
   ++checks;
  }
  State v;v.init(p);if(v.cost>B)return false;
  int debt=0;
  if(!w.freeAll)for(int i=0;i<N;i++){
   int u=p[i];debt+=w.distance(u,i)*w.multiplier[u];
  }
  double gain=v.F()-s.F()-pressure*(debt-w.total)-(price-1.)*INV_B*(v.cost-s.cost);
  if(!debt){
   ++legal;
   if(v.F()>BEST_F+1.e-12)++records;
   offerBest(v);
  }
  if(mode&33554432)return false;
  if(!heat&&gain<=1.e-12)return false;
  if((mode&67108864)&&gain+temp*coins[r.next()&4095]<0.)return false;
  if(tide.at-tide.full[tide.index(v.cost,v.Gi,v.Ei)]<=32&&!(mode&134217728))return false;
  ++moved;positive+=gain>0.;total+=gain;
  for(int i=0;i<N;i++)delta+=s.at(s.pos[p[i]]+1)!=v.at(i+1);
  s=std::move(v);w.init(s);w.total=debt;
  if(debt)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  tide.record(s);
  return true;
 }
} flockTrial;

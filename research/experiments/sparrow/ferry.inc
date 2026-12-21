// When restoring a join from a previous path, retain the two old ranks.
// The same u -> v can be formed by transporting the end of u's block
// or the beginning of v's. Prefer the move that restores their old ranks.
struct Ferry{
 int mode=0,rate=0;
 double phase=0;
 ll seen=0,swaps=0,agree=0,saved=0,unseen=0,away=0,toward=0,ac=0,other=0;
 bool asked=false,following=false;
 void init(){mode=atoi(envs("MODE","0"));rate=mode&1?5:mode&2?12:16;}
 void audit(){
  if(!(mode&16777216))return;
  for(int t=0;t<recent.count;t++)for(int u=0;u<N;u++){
   int v=recent.next[u][t],p=recent.rank0[u][t];
   if(v<0?p!=N-1:recent.rank0[v][t]!=p+1)abort();
  }
 }
 bool select(const State&s,int u,int v,int t,bool rnd,uint64_t bits,bool fan){
  if(t<0||u==v)return rnd;
  ++seen;asked=true;
  int i=s.pos[u]+1,j=s.pos[v],m=recent.rank0[v][t];
  bool target=abs(i-m-(i>j))<abs(j-m+(i>j));
  if(i+j==2*m)target=rnd;
  bool out=rnd;
  if(i+j!=2*m){agree+=target==rnd;++unseen;}
  bool enable=!(mode&4)&&int((bits>>10)&15)<rate;
  if((fan&&(mode&8))||(!fan&&(mode&16)))enable=false;
  if(mode&32)enable&=phase>.48;
  if(mode&64)enable&=phase<.55;
  if(mode&128)enable&=abs(i-j)>N/10;
  if(mode&256)enable&=abs(i-j)<=N/10;
  if(mode&512)enable&=abs(i+j-2*m)>6;
  if(mode&1024)enable&=abs(i+j-2*m)*2>abs(i-j);
  if(enable){
   out=target;
   if(mode&2048)out=!target;
   if(mode&4096){
    ll p=s.PP[i]-s.PP[j],o=s.PO[i]-s.PO[j];
    double damp=(mode&8192?.75:3.)*INV_B/(.001+38*s.invQG);
    double cost=damp*(o*(PIN[u]+PIN[v])-p*(O[u]+O[v]));
    out=(abs(j-m+(i>j))-abs(i-m-(i>j)))/double(4+abs(i-j))>cost;
   }
   if(mode&16384){
    int a=max({0,lo[v]-i+(i>j),i-(i>j)-hi[v]});
    int k=j-(i<=j),b=max({0,lo[u]-k,k-hi[u]});
    if(a!=b)out=a<b;
   }
   if(mode&32768){
    auto beyond=[&](int k){return abs(s.pos[k]-recent.rank0[k][t]);};
    int left=beyond(u),right=beyond(v);
    if(i>1)left+=beyond(s.p[i-2]);
    if(j+1<N)right+=beyond(s.p[j+1]);
    if(left!=right)out=left<right;
   }
   if(mode&65536){
    if(i<j){for(int w:succ[u])if(s.pos[w]<j){out=true;break;}
            for(int w:pred[v])if(s.pos[w]>=i){out=false;break;}}
    else{for(int w:pred[u])if(s.pos[w]>=j){out=true;break;}
         for(int w:succ[v])if(s.pos[w]<i){out=false;break;}}
   }
   ++saved;swaps+=out!=rnd;
  }
  following=target==out;
  if(following)++toward;else ++away;
  return out;
 }
 void accept(){if(asked){if(following)++ac;else ++other;}}
 void show(long it,long ok){
  fprintf(stderr,"ferry %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",it,ok,seen,swaps,agree,saved,unseen,away,toward,ac,other);
 }
} ferry;

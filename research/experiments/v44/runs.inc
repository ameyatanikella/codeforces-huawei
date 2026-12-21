// Open one interval at its left boundary. Choose the remaining jobs
// directly, skipping runs and resuming them in any order. Charge each
// token inversion as soon as the later job in the reference is emitted.
struct Tangle{
 using U=uint64_t;
 bool search(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  int l=r.range(N-2);
  if(BADN&&r.range(16)<BIAS)l=s.pos[BADA[r.range(BADN)]]+1;
  int n=min(N-l,SPAN);
  if(n<4)return false;
  int seq[64],ans[64],at[65],head[65],old[65];
  double share[65];
  U dep[64]={},pref[65]={},all=(1ULL<<n)-1;
  double slope=s.invQG*.001;
  auto id=[&](int k){return k<0||k>=N?N:s.p[k];};
  for(int i=0;i<=n;i++){
   int a=at[i]=id(l+i-1),b=head[i]=id(l+i);
   int e=old[i]=junction[a][b];
   share[i]=.5*((e&524287)*slope-(e>>19)*.000002+(a==N?0.:res[a])-(b==N?0.:bid[b]));
   if(i<n)for(int u:pred[b]){
    int z=s.pos[u]-l;
    if(z>=0)dep[i]|=1ULL<<z;
   }
   if(a!=N)for(int j=0;j<min(LOOK,PREFN[a]);j++){
    int y=s.pos[PREF[24*a+j]&65535]-l;
    if(unsigned(y)<unsigned(n))pref[i]|=1ULL<<y;
   }
   if(i<n&&EXTRA>0)pref[i]|=(((1ULL<<EXTRA)-1)<<i)&all;
  }
  int budget=LIMIT,diff=0,length=0;
  double coin=coins[r.range(4096)]/invT,best=-1e9;
  Move take;
  auto dfs=[&](auto&&self,U rem,int k,int prev,int g,int e,ll c,int pay,double credit,int changed)->void{
   if(--budget<0)return;
   if(k&&rem==(all&(~0ULL<<k))){
    Move m;m.a=l;m.c=l+k-1;m.dC=c;
    auto y=junction[at[prev]][head[k]];
    m.dGi=g+int(y&524287)-(old[k]&524287);
    m.dEi=e+int(y>>19)-(old[k]>>19);
    if(changed+1<MINCUT)return;
    double score=coin+deltaF(s,m,1,price)-pressure*pay;
    if(score<=0)return;
    score+=NOISE*shock[r.next()&65535]/invT;
    if(score>best){
     length=k;best=score;take=m;diff=pay;
     copy_n(seq,k,ans);
    }
    return;
   }
   U first=rem&~(rem<<1);
   if(__builtin_popcountll(first)>RUNS||changed>=MAXCUT)return;
   U choices=(first|pref[prev])&rem;
   if(!k)choices&=~1ULL;
   int num=0;
   struct Step{double rank,credit;ll cost;int j,q,g,e;};
   Step top[10];
   while(choices){
    int j=__builtin_ctzll(choices);choices&=choices-1;
    if(dep[j]&rem)continue;
    int v=head[j],z=WindowPenalty::distance(v,l+k);
    if(z>8)continue;
    int q=pay+z*w.multiplier[v]-w.D[l+j];
    unsigned y=junction[at[prev]][v];
    int a=g+int(y&524287)-(old[j]&524287),b=e+int(y>>19)-(old[j]>>19);
    ll dc=c;U mask=rem&((1ULL<<j)-1);
    while(mask){
     int left=__builtin_ctzll(mask),right=__builtin_ctzll(~mask&(~0ULL<<left));
     dc+=O[v]*(s.PP[l+right]-s.PP[l+left])-PIN[v]*(s.PO[l+right]-s.PO[l+left]);
     mask&=~0ULL<<right;
    }
    double f=a*slope-b*.000002-dc*(price*INV_B)-pressure*q;
    // Unclosed path lacks the share at its exposed end. Partition edge
    // value between the two ends, canceling all internal shares.
    double correction=credit+share[j]-share[prev];f+=correction;
    if(f+coin<-CAP*scal)continue;
    f+=TEMP*shock[r.next()&65535]/invT;
    if(num==WIDTH&&f<=top[num-1].rank)continue;
    int i=min(num,WIDTH-1);num=min(num+1,WIDTH);
    while(i&&top[i-1].rank<f)top[i]=top[i-1],i--;
    top[i]={f,correction,dc,j,q,a,b};
   }
   for(int t=0;t<num&&budget>0;++t){
    auto x=top[t];seq[k]=head[x.j];
    self(self,rem^(1ULL<<x.j),k+1,x.j+1,x.g,x.e,x.cost,x.q,x.credit,changed+(x.j!=prev));
   }
  };
  dfs(dfs,all,0,0,0,0,0,0,0.,0);
  if(!length)return false;
  copy_n(ans,length,s.p.begin()+l);
  s.rebuild(l,take.c);s.cost+=take.dC;s.Gi+=take.dGi;s.Ei+=take.dEi;s.syncGE();
  w.update(s,take,diff);
  return true;
 }
};

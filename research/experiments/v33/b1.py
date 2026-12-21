exec(open('base.py').read())
pre('static State stash[64];','''// Thread a pair of promising links through three cuts in circular order.
static bool triples(const State&s,RNG&r,Move&m,int samples,int K,int variant,double price){
 uint64_t a=r.next();int u=int((uint64_t(uint32_t(a))*N)>>32);
 if(BADN&&(a&3)==0)u=BADA[((a>>16&65535)*BADN)>>16];
 int i=s.pos[u]+1,n=min(PREFN[u],K);
 if(!n)return false;
 int j=s.pos[PREF[u*24+int(((a>>36&65535)*n)>>16)]&65535];
 if(i==j||i-1==j)return false;
 int x=i==N?N:s.p[i],y=!j?N:s.p[j-1];
 int na=y==N?0:min(PREFN[y],K),nb=x==N?0:min(nr[x],K);
 uint64_t b=r.next();
 int top=-1;double peak=-1.e8;
 ll q=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
 for(int t=0;t<samples;t++,b>>=8){
  bool rev=variant==1?false:variant==2?true:(b&1)!=0;
  if(rev?!nb:!na)continue;
  int k=rev?s.pos[invQ[x][(int(b&255)*nb)>>8]]+1:s.pos[PREF[y*24+((int(b&255)*na)>>8)]&65535];
  if(i<j?(k>=i&&k<=j):(k<=j||k>=i))continue;
  int L=min({i,j,k}),D=max({i,j,k}),C=i+j+k-L-D;
  if(C-L>hi[s.p[C]]+9&&false)continue;
  if(L+8<lo[s.p[C]]||D-9>hi[s.p[C-1]])continue;
  int o=k?s.p[k-1]:N,d=k==N?N:s.p[k];
  uint32_t A=junction[y][d]+junction[o][x],Z=junction[o][d];
  double score=(int(A&524287)-int(Z&524287))*.001*s.invQG-(int(A>>19)-int(Z>>19))*2e-6;
  ll c=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;
  score-=price*c*INV_B;
  if(score>peak)peak=score,top=k;
 }
 if(top<0)return false;
 m.a=min({i,j,top});m.c=max({i,j,top})-1;m.b=i+j+top-m.a-m.c-1;deltaBlock(s,m);
 return true;
}'''.replace('  if(C-L>hi[s.p[C]]+9&&false)continue;\n',''))
pre(' const double lose=2.4;', ''' const int every=atoi(envs("EVERY","32")),samples=atoi(envs("SAMPLES","4")),K=atoi(envs("K","8")),variant=atoi(envs("V","0"));''')
rep('  if(shortlist&&iters%GRate==0){','''  if(shortlist&&(iters&(every-1))==7){
   if(!triples(s,rng,m,samples,K,variant,price))continue;
  }else if(shortlist&&iters%GRate==0){''')
put()

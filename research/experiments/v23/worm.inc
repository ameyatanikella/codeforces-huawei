// Flag one seam. Project intermediate moves onto the objective with its
// contribution discounted. The best closure is taken at ordinary full cost.
static int incoming[505][24],nin[505];
static long probes,steps,won,jumps;
static void pairsW(double inv){
 for(int v=0;v<N;v++){
  auto&n=nin[v];n=0;double Q[24];
  for(int u=0;u<N;u++)if(canBeAdj(u,v)){
   double k=sv(u,v)*inv-rv(u,v)*.002;
   if(n>=24&&k<=Q[23])continue;
   int j=min(n,23);
   while(j&&k>Q[j-1]){Q[j]=Q[j-1];incoming[v][j]=incoming[v][j-1];--j;}
   Q[j]=k;incoming[v][j]=u;n=min(n+1,24);
  }
 }
}
static void tunnel(State&s,RNG&r,double stop){
 if(N<20||s.cost>B||elapsed()>=stop)return;
 pairsW(s.invQG);
 double scale=.001+38.*s.invQG,begin=elapsed(),base=BEST_F;
 const double hold=atof(envs("HOLD",".9")),warm=atof(envs("WARM",".14")),cool=atof(envs("COOL",".04"));
 const int span=atoi(envs("SPAN","9")),life=atoi(envs("LIFE","100")),reach=atoi(envs("REACH","9"));
 State z,b;
 for(int i=0;i<N;i++)BESTV[i]=.001;
 for(int t=0;;t++){
  double now=elapsed();if(now>=stop)break;
  double f=(now-begin)/(stop-begin),temp=scale*(warm*(1-f)+cool*f),it=1./temp;
  if((t&127)==0){
   if((t&2047)==0)s=BEST;
   refreshBad(s);
   for(int i=0;i<N;i++)rerank(s,i);
  }
  int g=(r.next()&3)?1+r.range(N-1):s.pos[BADA[r.range(BADN)]]+1;
  if(g>=N)continue;
  int avoid=-1,n=0,best=0;
  double top=-1e100,old=s.F();
  for(int tries=0;tries<life&&n<span;tries++){
   ++probes;
   int u=s.p[g-1],v=s.p[g],h,k,side;
   uint64_t a=r.next();
   int len=1+int(((a>>32)*reach)>>32);
   side=a&1;
   if(!(a&6)){
    h=r.range(N+1);
   }else if(a&8){
    int w=min(16,PREFN[u]);if(!w)continue;
    h=s.pos[PREF[24*u+r.range(1+r.range(w))]&65535];
   }else{
    int w=min(16,nin[v]);if(!w)continue;
    h=s.pos[incoming[v][r.range(1+r.range(w))]]+1;
    if(h==g)continue;
    k=h;
    h=k<g?(side?g+len:k-len):(side?k-len:g+len);
    if(h<0||h>N||h==g||h==k||(k>g&&(h>=k||h<=g)))continue;
    goto have;
   }
   if(h==g)continue;
   k=h>g?(side?h+len:g-len):(side?h+len:g-len);
   if(k<0||k>N||k==g||k==h||(h<g&&(k>=g||k<=h)))continue;
   have:
   Move m;
   m.a=min(g,min(h,k));m.c=max(g,max(h,k))-1;m.b=g+h+k-m.a-m.c-1;
   deltaBlock(s,m);
   if(s.cost+m.dC>B)continue;
   int x=s.at(h-1),y=s.at(h),p=s.at(k-1),q=s.at(k);
   auto edge=[&](int i,int j){return sv(i,j)*s.invQG-.002*rv(i,j);};
   double eh=edge(u,y),ek=edge(p,v),em=edge(x,q);
   if(x<0||q<0)em=1;
   if(y<0)eh=1;
   if(p<0)ek=1;
   int link=(em<=eh&&em<=ek)?x:eh<=ek?u:p;
   if(link==avoid&&n)continue;
   double delta=deltaF(s,m,1)+hold*(edge(u,v)-min({em,eh,ek}));
   if(delta<0&&r.uni()>=fastAccept(delta*it))continue;
   if(!feasibleBlock(s,m))continue;
   if(!n)z=s;
   applyMove(s,m);n++;steps++;tries=0;
   int last=g;g=1+s.pos[link];avoid=u;
   if(g<1||g>=N){g=last;break;}
   double y0=s.F();
   if(y0>top){b=s;top=y0;best=n;}
   if(y0>old+1e-10)break;
  }
  if(n){
   if(top>=old||r.uni()<fastAccept((top-old)/temp*.9)){
    s=b;if(top>old+1e-10){++won;jumps+=best>1;offerBest(s);}
   }else s=z;
  }
 }
 BADN=0;
 if(getenv("LOG"))fprintf(stderr,"%ld %ld %ld %ld %.8f",probes,steps,won,jumps,BEST_F-base);
 s=BEST;
}

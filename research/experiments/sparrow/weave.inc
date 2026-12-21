// Sample a whole interleaving, conditional on two ordered chains. A DP
// cell is identified by the two prefix sizes and the last chain used.
// Prefix token counts are exact and independent of the way in.
struct Weave{
 struct Row{
  int x[506],need[506],n;
  ll o[506];
 } a,b;
 struct Cell{double l,h;};
 struct Back{unsigned prev[2];};
 Cell F[506];Back trace[506][506];
 int id[506],which[506],turns=0,changed=0,wins=0,total=0,mode=0;
 double part[2048];unsigned odds[2048];
 void start(int m){
  mode=m;
  for(int i=0;i<2048;i++){
   double x=exp(-i/96.);
   part[i]=log1p(x);odds[i]=unsigned(4294967295.*x/(1+x));
  }
 }
 bool sample(State&s,RNG&r,int l,int h,double temp,double price,double fee,WindowPenalty&w){
  ++turns;
  int t=r.range(2),window=mode&1?1:mode&2?12:4,step=h-l;
  if(mode&4){
   for(int k=l;k<h;k++)which[s.p[k]]=0;
   int m=mode&8?2:1+r.range(min(22,step/8+1));
   for(int i=0;i<m;i++){
    int j=l+r.range(step);
    if(BADN&&r.range(2)){
     int a=s.pos[BADA[r.range(BADN)]]+1;if(a>=l&&a<h)j=a;
    }
    for(int z=j+r.range(5);j<=min(z,h-1);j++)which[s.p[j]]=1;
   }
  }else if(mode&8){
   int mid=l+1+r.range(step-1);
   for(int k=l;k<h;k++)which[s.p[k]]=int(k>=mid);
  }else{
   for(int k=l;k<h;){
    int d=1+r.range(window*2-1);
    if(mode&16)d=max(1,coalFwd[s.p[k]]);
    while(d--&&k<h)which[s.p[k++]]=t;
    t^=1;
   }
  }
  a.n=b.n=0;
  a.o[0]=b.o[0]=s.PO[l];
  int src=l?s.p[l-1]:N,end=h<N?s.p[h]:N;
  a.x[0]=b.x[0]=src;
  for(int k=l;k<h;k++){
   int u=s.p[k];auto &q=which[u]?b:a;
   int i=++q.n;id[u]=i;q.x[i]=u;q.o[i]=q.o[i-1]+O[u];
   int need=0;
   for(int v:pred[u])if(s.pos[v]>=l&&which[v]!=which[u])need=max(need,id[v]);
   q.need[i]=need;
  }
  if(!a.n||!b.n)return false;
  const double slope=s.invQG*.001,neg=-1.e30;
  double inv=96./max(temp,1.e-18),lambda=price*INV_B;
  auto link=[&](int x,int y){unsigned e=junction[x][y];return (e&524287)*slope-(e>>19)*.000002;};
  auto merge=[&](double p,double q,unsigned &coin){
   double y=abs(p-q)*inv;
   if(y>=2047||p<-.5e30||q<-.5e30){
    coin=q>p?~0u:0u;
    return max(p,q);
   }
   int t=int(y+.5);
   coin=q>p?~odds[t]:odds[t];
   return max(p,q)+temp*part[t];
  };
  for(int i=0;i<=a.n;i++){
   int u=a.x[i];
   for(int j=0;j<=b.n;j++){
    if(!i&&!j){F[j]={0,neg};continue;}
    int k=l+i+j-1,v=b.x[j];
    Cell y{neg,neg};
    ll toks=a.o[i]+b.o[j]-s.PO[l];
    if(i&&a.need[i]<=j&&(F[j].l>neg/2||F[j].h>neg/2)){
     int pen=w.distance(u,k);
     if(pen<=8){
      double x=merge(F[j].l+link(a.x[i-1],u),F[j].h+link(v,u),trace[i][j].prev[0]);
      y.l=x-(toks-O[u])*PIN[u]*lambda-fee*w.multiplier[u]*pen;
     }
    }
    if(j&&b.need[j]<=i&&(F[j-1].l>neg/2||F[j-1].h>neg/2)){
     int pen=w.distance(v,k);
     if(pen<=8){
      double x=merge(F[j-1].l+link(u,v),F[j-1].h+link(b.x[j-1],v),trace[i][j].prev[1]);
      y.h=x-(toks-O[v])*PIN[v]*lambda-fee*w.multiplier[v]*pen;
     }
    }
    F[j]=y;
   }
  }
  if(F[b.n].l<neg/2&&F[b.n].h<neg/2)return false;
  unsigned q;
  merge(F[b.n].l+link(a.x[a.n],end),F[b.n].h+link(b.x[b.n],end),q);
  auto toss=[&](unsigned x){return x==~0u||((unsigned)r.next()<x);};
  int d=toss(q),i=a.n,j=b.n;
  auto p=s.p;
  int diff=0;
  for(int k=h-1;k>=l;k--){
   if((d&&!j)||(!d&&!i))abort();
   int last=toss(trace[i][j].prev[d]);
   int u=d?b.x[j--]:a.x[i--];
   diff+=p[k]!=u;p[k]=u;d=last;
  }
  if(!diff)return false;
  int bad=0;
  for(int k=0;k<N;k++)bad+=w.multiplier[p[k]]*w.distance(p[k],k);
  if(fullCost(p)>B)return false;
  total+=diff;changed++;
  if(!bad&&mode&65536&&!validOrder(p))abort();
  s.init(p);w.init(s);w.total=bad;
  if(bad)for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  if(!bad){double old=BEST_F;offerBest(s);wins+=BEST_F>old;}
  return true;
 }
 bool dive(State&s,RNG&r,double temp,double price,double fee,WindowPenalty&w){
  int span=mode&32?N:mode&64?min(N,35+r.range(60)):min(N,85+r.range(175));
  int l=r.range(N+1-span);
  if((mode&128)&&BADN){
   int i=s.pos[BADA[r.range(BADN)]];
   l=clamp(i-r.range(span),0,N-span);
  }
  return sample(s,r,l,l+span,temp,price,fee,w);
 }
 void run(State&s,RNG&r,double end,int opt){
  start(opt);WindowPenalty w;
  fill_n(w.multiplier,N,1);w.init(s);
  double unit=.001+38*min(.01,s.invQG);
  double begin=elapsed(),restart=.25;
  net.n=0;net.next=0;net.start=0;net.size=1200;
  refreshValues(s);
  for(;;){
   double t=(elapsed()-begin)/(end-begin);if(t>1)break;
   if(t>=restart){
    s=BEST;w.total=0;w.init(s);restart+=.25;
    if(mode&4096&&net.n)net.solve(s,min(end,elapsed()+.008));
   }
   double f=fmod(t,.25)*4.;
   double temp=(mode&256?.028:mode&512?.095:.058)*unit*pow(.36,f);
   if(mode&1024)temp=0;
   if(!(turns&127)){refreshBad(s);updateCoalitions(s,r);}
   if(mode&4096)net.save(s,t);
   dive(s,r,temp,1.,(mode&2048?.07+.24*f:2.)*unit,w);
  }
  fprintf(stderr,"trials %d changed %d moved %d improved %d\n",turns,changed,total,wins);
 }
} weave;

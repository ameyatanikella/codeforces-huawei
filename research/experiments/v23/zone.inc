static int lowZ,highZ;static bool zone;
static int targetRank[505][24],targN[505];
static inline bool zmove(const State&s,RNG&r,Move&m){
 uint64_t a=r.next();
 int i=lowZ+int(((a>>32)*(highZ-lowZ))>>32),x=s.p[i],n=targN[x];
 if(!n)return false;
 int k=(a&3)?r.range(1+r.range(n)):0;
 int v=targetRank[x][k];
 int j=s.pos[v];
 if(i==j||i+1==j)return false;
 int d=1+int(((a>>10&65535)*6)>>16);
 bool dir=(a&4);
 if((a&24)==0)d=dir?coalFwd[v]:coalBwd[x];
 if(i<j){
  m.a=dir?i+1:max(lowZ,i+1-d);
  m.b=dir?j:i+1;
  m.c=dir?min(j+d,highZ)-1:j-1;
 }else{
  m.a=j;m.b=dir?min(i,j+d):max(j+1,i+1-d);m.c=i;
 }
 deltaBlock(s,m);return true;
}
static void regional(State&s,RNG&r,double stop){
 int width=atoi(envs("WIDTH","105")),length=atoi(envs("LEN","30000")),radius=atoi(envs("RAD","0"));
 double rate=atof(envs("RATE",".006")),temp=atof(envs("TEMP",".18")),soft=atof(envs("SOFT",".055"));
 double base=BEST_F;
 WindowPenalty w;fill_n(w.multiplier,N,4);
 int tries=0,good=0,steps=0;
 for(;elapsed()<stop;tries++){
  int width0=min(N,width/2+r.range(width));
  int x=r.range(N);
  if((tries&3)&&BADN)x=s.pos[BADA[r.range(BADN)]];
  lowZ=max(0,min(N-width0,x-width0/4-r.range(width0/2)));
  highZ=lowZ+width0;
  if((tries&15)==0){
   for(int i=0;i<N;i++)BESTV[i]=.001;
   refreshBad(s);
  }
  updateCoalitions(s,r);
  double start=BEST_F;
  for(int i=lowZ;i<highZ;i++){
   int u=s.p[i],*row=targetRank[u],n=0;
   rerank(s,u);
   for(int j=0;j<PREFN[u];j++){
    int v=PREF[24*u+j]&65535;
    if(s.pos[v]>=lowZ&&s.pos[v]<highZ)row[n++]=v;
   }
   if(n<8){
    for(int j=0;j<10;j++)row[n++]=s.p[lowZ+r.range(width0)];
   }
   targN[u]=n;
  }
  w.init(s);w.total=0;
  double scale=.001+38*s.invQG,t=temp*scale,price=soft*scale*.25;
  int accepted=0;
  for(int a=0;a<length;a++){
   if(!(a&1023)){
    if(elapsed()>=stop)break;
    double q=double(a)/length;
    if(a){
     double target=1024*rate*pow(.02,q);
     t*=clamp(pow(target/(accepted+.5),.10),.80,1.11);accepted=0;
    }
    price=soft*scale*.25*(1+10*q*q*q);
   }
   Move m;
   if((r.next()&7)<6){if(!zmove(s,r,m))continue;}
   else{
    int a=lowZ+r.range(width0-1),b=a+1+r.range(min(highZ-a-1,radius?radius:width0));
    m.a=a;m.c=b;
    if(r.next()&1){m.b=a+1+r.range(b-a);deltaBlock(s,m);}
    else {m.type=1;m.b=-1;deltaSwap(s,m);}
   }
   double v=deltaF(s,m,1);int old=w.before(m);
   double coin=r.uni();
   auto reject=[&](int k){return coin>=fastAccept((v-price*k)/t);};
   if(reject(-old))continue;
   int diff=w.delta(s,m,old,reject);
   if(diff==WindowPenalty::forbidden||reject(diff))continue;
   if(!(m.type?precedenceSwap(s,m):precedenceBlock(s,m)))continue;
   applyMove(s,m);w.update(s,m,diff);
   if(!w.total)offerBest(s);
   steps++;accepted++;
  }
  s=BEST;good+=BEST_F>start+1e-10;
 }
 BADN=0;
 if(getenv("LOG"))fprintf(stderr,"%d %d %d %.7f",tries,good,steps,BEST_F-base);
}

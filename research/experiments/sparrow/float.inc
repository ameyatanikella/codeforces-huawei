// Exact reinsertion of up to seven disjoint fragments. The remaining
// agents have a fixed order but none has a fixed position. The bitmask
// and fixed prefix determine all input-price increments.
struct Floats {
 static constexpr int K=7,L=1<<K;
 struct Part{int i,n,x,y,lo,hi,from,to,parents;ll sumO,sumP;};
 Part a[K];
 int k,mode,limit,n,anchor[505],part[505],position[505],len[L];
 ll pre[505],pr[505],oo[L];
 double dp[L],end[L][K],delta[L][K],direct[K][K],bridge[K][K],opp[505][505];
 unsigned code[L][K],path[505][L];
 int attempts=0,changes=0,wins=0;
 double unit;
 double e(int u,int v)const{
  return opp[u][v];
 }
 void prepare(const State&s){
  unit=.001+38*s.invQG;
  for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
   unsigned z=junction[i][j];
   opp[i][j]=((z&524287)*.001*s.invQG-(z>>19)*.000002)/unit;
  }
 }
 int peer(const State&s,RNG&r,int u){
  if((r.next()&1)&&nr[u])return invQ[u][r.range(1+r.range(nr[u]))];
  if(PREFN[u])return PREF[u*24+r.range(1+r.range(min(12,PREFN[u])))]&65535;
  return r.range(N);
 }
 bool choose(const State&s,RNG&r){
  k=0;
  fill_n(part,N,-1);
  for(int z=0;z<limit*5&&k<limit;z++){
   int i=r.range(N);
   if(k&&(mode&8)&&r.range(4)){
    auto &o=a[r.range(k)];
    int x;
    switch(r.range(4)){
    case 0:x=s.p[max(o.i-1,0)];break;
    case 1:x=s.p[min(o.i+o.n,N-1)];break;
    default:x=s.p[o.i+r.range(o.n)];
    }
    int v=peer(s,r,x);i=s.pos[v];
    if((mode&16)&&r.range(3)==0)i=max(0,min(N-1,i+2*r.range(2)-1));
   }else if((mode&32)&&r.range(2)){
    double val=-1e10;
    for(int t=0;t<5;t++){
     int j=1+r.range(N-1),x=s.p[j-1],y=s.p[j];
     double gap=(res[x]+bid[y])/unit-e(x,y);
     if(gap>val)val=gap,i=j-r.range(2);
    }
   }
   if(part[s.p[i]]>=0||lo[s.p[i]]==hi[s.p[i]])continue;
   int h=1;
   if(!(mode&64)&&r.range(4)){
    int mx=mode&128?7:4;
    if(r.range(2))h=1+r.range(mx);
    else{
     double best=-1e9;
     for(int j=1;j<=mx&&i+j<N;j++){
      int x=s.p[i+j-1],y=s.p[i+j];
      double q=(res[x]+bid[y])/unit-e(x,y)+.1*shock[r.next()&65535];
      if(q>best)best=q,h=j;
     }
    }
    if(r.range(3)==0)i=max(0,i-h+1);
   }
   h=min(N-i,h);
   for(int j=0;j<h;j++)if(part[s.p[i+j]]>=0)h=j;
   if(!h)continue;
   a[k]={i,h,s.p[i],s.p[i+h-1],0,N-h,0,N,0,s.PO[i+h]-s.PO[i],s.PP[i+h]-s.PP[i]};
   for(int j=0;j<h;j++)part[s.p[i+j]]=k;
   k++;
  }
  if(k<2)return false;
  n=0;pre[0]=pr[0]=0;
  for(int u:s.p)if(part[u]<0){
   position[u]=n;anchor[n]=u;pre[n+1]=pre[n]+O[u];pr[n+1]=pr[n]+PIN[u];n++;
  }
  anchor[n]=N;
  for(int t=0;t<k;t++){
   auto &p=a[t];
   for(int j=0;j<p.n;j++){
    int u=s.p[p.i+j];p.lo=max(p.lo,lo[u]-j);p.hi=min(p.hi,hi[u]-j);
    for(int w:pred[u])if(part[w]<0)p.from=max(p.from,position[w]+1);else if(part[w]!=t)p.parents|=1<<part[w];
    for(int w:succ[u])if(part[w]<0)p.to=min(p.to,position[w]);
   }
   p.from=max(p.from,p.lo-(N-n-p.n));p.to=min(p.to,min(n,p.hi));
  }
  return true;
 }
 bool solve(State&s,RNG&r,double temp){
  if(!choose(s,r))return false;
  int all=(1<<k)-1;
  double scale=INV_B/unit;
  oo[0]=len[0]=0;
  for(int m=1;m<=all;m++){
   int t=__builtin_ctz(m),p=m&(m-1);len[m]=len[p]+a[t].n;oo[m]=oo[p]+a[t].sumO;
  }
  for(int t=0;t<k;t++){
   for(int l=0;l<k;l++)direct[t][l]=e(a[t].y,a[l].x);
   for(int m=0;m<=all;m++)delta[m][t]=-scale*(oo[m]*a[t].sumP);
  }
  const double bad=-1e80;
  fill_n(dp,all+1,bad);dp[0]=0;
  int start=n,stop=0;
  for(int t=0;t<k;t++)start=min(start,a[t].from),stop=max(stop,a[t].to);
  for(int j=start;j<=stop;j++){
   int left=j?anchor[j-1]:N,right=anchor[j];
   int must=0,can=0,required=0;
   double seat[K],single[K],next[K];
   for(int t=0;t<k;t++){
    const auto&p=a[t];
    must|=(p.to<j)<<t;required|=(p.to<=j)<<t;can|=(p.from<=j)<<t;
    next[t]=e(p.y,right);
    seat[t]=((pr[j]*p.sumO-pre[j]*p.sumP)*scale)+next[t]+(temp?temp*clamp(shock[r.next()&65535],-1.,3.):0.);
    single[t]=e(left,p.x)-e(left,right);
   }
   for(int t=0;t<k;t++)for(int l=0;l<k;l++)bridge[t][l]=direct[l][t]-next[l];
   int opt=can^must,sub=0;
   do{
    int m=must|sub;double best=dp[m];unsigned q=0;
    int choices=m^must;
    for(int mask=choices;mask;mask&=mask-1){
     int t=__builtin_ctz(mask),p=m^(1<<t);
     auto &b=a[t];int pos=j+len[p];
     if(pos<b.lo||pos>b.hi||(b.parents&~p)){
      end[m][t]=bad;code[m][t]=0;continue;
     }
     double value=dp[p]+single[t];unsigned last=0;
     for(int u=p^must;u;u&=u-1){
      int l=__builtin_ctz(u);
      double z=end[p][l]+bridge[t][l];
      if(z>value)value=z,last=code[p][l];
     }
     double z=end[m][t]=value+seat[t]+delta[p][t];
     unsigned route=code[m][t]=(last<<3)|(t+1);
     if(z>best)best=z,q=route;
    }
    int at=j+len[m];
    path[j][m]=q;
    if((m&required)!=required||(j<n&&(at<lo[right]||at>hi[right])))best=bad;
    scratch[m]=best;
    sub=(sub-opt)&opt;
   }while(sub);
   // A bit can become available for the first time in a later gap.
   for(int m=0;m<=all;m++)dp[m]=(m&~can||((m&required)!=required))?bad:scratch[m];
  }
  if(dp[all]<bad/2)abort();
  int order[505];int p=N,m=all;
  for(int j=n;j>=0;j--){
   if(j<n)order[--p]=anchor[j];
   if(j>=start&&j<=stop){
    unsigned code=path[j][m];
    for(;code;code>>=3){
     int t=int(code&7)-1;
     p-=a[t].n;copy_n(s.p.data()+a[t].i,a[t].n,order+p);
     m^=1<<t;
    }
   }
  }
  if(p||m)abort();
  if(equal(order,order+N,s.p.data()))return false;
  changes++;
  vector<int> v(order,order+N);
  if(!validOrder(v))abort();
  State test;test.init(v);
  if(test.cost>B)return false;
  double df=(test.F()-s.F())/unit;
  if(df<=1e-10&&(!temp||df+temp*coins[r.next()&4095]<0))return false;
  if(test.F()>BEST_F+1e-10)wins++;
  s=move(test);offerBest(s);
  return true;
 }
 double scratch[L];
 void run(State&s,RNG&r,double due){
  mode=atoi(envs("MODE","4"));limit=mode&7;
  if(!limit)limit=4;
  double start=elapsed(),next=.25;
  prepare(s);
  int ok=0;
  while(elapsed()<due){
   double t=(elapsed()-start)/(due-start);
   if(t>=next)next+=.25,s=BEST,prepare(s);
   double temp=(mode&256?.07:mode&512?.035:0.)*(next-t)*4;
   attempts++;ok+=solve(s,r,temp);
  }
  fprintf(stderr,"%d %d %d %d",attempts,changes,ok,wins);
  s=BEST;
 }
};

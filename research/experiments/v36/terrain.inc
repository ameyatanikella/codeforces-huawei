 // A second beam topology. Every node is a complete permutation of the
 // pieces. Its children are all exchanges of two consecutive ranges
 // incident to a selected join. Neither a prefix nor an inherited arc is
 // fixed. The beam can remove a decision made in an earlier layer.
 static constexpr int waveMax=56;
 int lanes=atoi(envs("LANES","13")),horizon=atoi(envs("HOPS","14"));
 int radius=atoi(envs("THIN","6")),slack=atoi(envs("SOFT","4"));
 int roots=atoi(envs("ROOT","1")),shuffle0=atoi(envs("RANDOM","5"));
 double optimism=atof(envs("OPT",".76")),second=atof(envs("SECOND",".11"));
 double charge=atof(envs("CHARGE",".154")),deviate=atof(envs("NOISE2",".074"));
 double rust=atof(envs("FATIGUE",".12")),bond=atof(envs("BOND",".035"));
 struct Path{
  int p[M];unsigned code;double value,cash;
 };
 struct Option{
  int parent,a,b,c;unsigned code;double value,cash,rank;
  bool operator<(const Option&o)const{return rank>o.rank;}
 };
 Path river[2][waveMax];
 unsigned cache[1<<17]={},hash0[M][M];
 double weak[M][M],constant[M][M];
 long long histories=0,tryCount=0,feasible=0,depthscore=0;
 void terrain(State&s,RNG&rng,int l,int r,bool rev,double stop){
  prepare(s,rng,l,r,rev);
  const int m=units;
  double inv=INV_B/unit;
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
   auto&d=job[i];auto&e=job[j];
   int a=d.last,b=e.from;
   int o=i==m?0:i+1;
   weak[i][j]=max(-1.,min(2.,-value[i][j]));
   if(a<N&&b<N){
    double rent=((rev?bid[a]+res[b]:res[a]+bid[b])-(rev?w(b,a):w(a,b)))/unit;
    weak[i][j]=clamp(.35*weak[i][j]+.65*rent,-.64,1.58);
   }
   constant[i][j]=i==j?-1.e9:value[i][j];
   if(j==o)constant[i][j]=0;
   hash0[i][j]=unsigned(rng.next()>>9);
  }
  Path*x=river[0],*y=river[1];int n=1;
  iota(x[0].p,x[0].p+m,0);x[0].p[m]=m;x[0].code=0;x[0].value=x[0].cash=0;
  Path champ=x[0];int bestlen=0;
  auto remember=[&](unsigned sig)->unsigned&{return cache[(sig*2654435761U)>>(32-17)];};
  auto change=[&](Path&q,const Option&z){
   auto &u=x[z.parent];
   int a=z.a,b=z.b,c=z.c;
   copy_n(u.p,a,q.p);copy(u.p+b,u.p+c,q.p+a);copy(u.p+a,u.p+b,q.p+a+c-b);
   copy(u.p+c,u.p+m+1,q.p+c);
   q.value=z.value;q.cash=z.cash;q.code=z.code;
  };
  const double weight=charge*(.43+1.2*rng.uni()),t0=deviate*(.28+1.14*rng.uni());
  for(int depth=0;depth<horizon&&n;depth++){
   if(elapsed()>stop)break;
   Option keep[waveMax*10];int filled=0;double low=-1.e15;
   for(int parent=0;parent<n;parent++){
    auto&u=x[parent];int*q=u.p;
    ll O[M],P[M];int t[M],fee[M]={};
    int by[M];Mask mask[M];O[0]=P[0]=t[0]=0;mask[0]={};
    int failure=0;
    for(int k=0;k<m;k++){
     int i=q[k];auto&z=job[i];by[i]=k;
     O[k+1]=O[k]+z.o;P[k+1]=P[k]+z.p;t[k+1]=t[k]+z.len;
     fee[k+1]=fee[k]+max(0,max(t[k]-z.late,z.early-t[k]));
     failure+=fee[k+1]!=fee[k];
     mask[k+1]=mask[k];mask[k+1].mark(i);
    }
    int lead=-1,lead2=-1;
    double top=-1.e9,alt=-1.e9;
    for(int k=0;k<=m;k++){
     int i=k?q[k-1]:m,j=q[k];bool old=i==m?j==0:i+1==j;
     bool blame=(k&&fee[k]!=fee[k-1])||(k<m&&fee[k]!=fee[k+1]);
     if(depth&&old&&!blame)continue;
     double v=weak[i][j]+(blame?.42:0.)+(depth?.084:.43)*shock[rng.next()&65535];
     if(!depth&&k&&k<m)v-=.81*memory0.strength(rev?job[j].from:job[i].last,rev?job[i].last:job[j].from);
     if(v>top)alt=top,lead2=lead,top=v,lead=k;
     else if(v>alt)alt=v,lead2=k;
    }
    if(!depth&&roots==0)lead=rng.range(m+1);
    if(lead<0)lead=rng.range(m+1);
    if(depth&&rng.range(32)<shuffle0&&lead2>=0)swap(lead,lead2);
    auto test=[&](int a,int b,int c){
     ++tryCount;
     const int A=a?q[a-1]:m,B=q[a],C=q[b-1],D=q[b],E=q[c-1],F=q[c];
     double links=u.value+constant[A][D]+constant[E][B]+constant[C][F]-constant[A][B]-constant[C][D]-constant[E][F];
     ll diff=(O[c]-O[b])*(P[b]-P[a])-(O[b]-O[a])*(P[c]-P[b]);
     double v=links-double(diff)*inv;
     double g=weak[A][D],h=weak[E][B],i=weak[C][F];
     double z=max(g,max(h,i)),z2=max(min(g,h),min(max(g,h),i));
     double bias=v+optimism*z+second*z2;
     if(v<=champ.value&&bias+2.45*t0<=low)return;
     ++checked;
     unsigned sig=u.code^hash0[A][D]^hash0[E][B]^hash0[C][F]^hash0[A][B]^hash0[C][D]^hash0[E][F];
     if(!sig||remember(sig)==sig)return;
     int left=t[c]-t[b],right=t[b]-t[a],pen=fee[m]-fee[c]+fee[a];
     Mask earlier={mask[b].a^mask[a].a,mask[b].b^mask[a].b};
     for(int k=b;k<c;k++){
      auto&d=job[q[k]];int tm=t[k]-right;
      int loss=max(0,max(tm-d.late,d.early-tm));if(loss>slack||(d.pred&earlier))return;
      pen+=loss;
     }
     for(int k=a;k<b;k++){
      auto&d=job[q[k]];int tm=t[k]+left;
      int loss=max(0,max(tm-d.late,d.early-tm));if(loss>slack)return;
      pen+=loss;
     }
     feasible++;double cash=u.cash-double(diff)*inv;
     double rank=bias-weight*pen+t0*min(2.45,shock[rng.next()&65535]);
     rank+=rust*clamp(cash,-1.,1.)-bond*(abs(c-a)*1./m);
     Option item={parent,a,b,c,sig,v,cash,rank};
     if(!pen&&v>champ.value+1.e-11){
      change(champ,item);bestlen=depth+1;
     }
     if(rank<=low)return;
     keep[filled++]=item;
     if(filled>=8*lanes){
      nth_element(keep,keep+2*lanes,keep+filled);
      low=keep[2*lanes].rank;filled=2*lanes;
     }
    };
    int width=radius?radius:m;
    for(int b=1;b<m;b++){
     if(b==lead){
      for(int a=0;a<b;a++)for(int c=b+1;c<=(b-a<=width?m:min(m,b+width));c++)test(a,b,c);
     }else if(b<lead){
      for(int a=lead-b<=width?0:max(0,b-width);a<b;a++)test(a,b,lead);
     }else{
      for(int c=b+1;c<=(b-lead<=width?m:min(m,b+width));c++)test(lead,b,c);
     }
    }
    ++histories;
   }
   if(!filled)break;
   int limit=min(filled,lanes*3);
   partial_sort(keep,keep+limit,keep+filled);
   n=0;
   for(int j=0;j<limit&&n<lanes;j++){
    auto&v=keep[j];if(remember(v.code)==v.code)continue;
    remember(v.code)=v.code;change(y[n++],v);
   }
   swap(x,y);
  }
  visits+=bestlen;calls++;if(!bestlen)return;
  auto p=s.p;int cursor=l;
  for(int j=0;j<m;j++){
   auto &u=job[champ.p[rev?m-1-j:j]];
   for(int k=u.at;k<u.to;k++)p[cursor++]=s.p[k];
  }
  double g0,e0;fullGE(p,g0,e0);
  double f=((g0-s.G)*s.invQG-.002*(e0-s.E)-double(fullCost(p)-s.cost)*INV_B)/unit;
  if(abs(f-champ.value)>1.e-7||!validOrder(p))abort();
  if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){
   s.init(p);offerBest(s);won++;depthscore+=bestlen;
  }
 }

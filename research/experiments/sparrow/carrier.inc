// An ejection chain on partial orders. The detached group has no
// external arcs or external token bill until it returns to the path.
struct Carrier{
 int n,h,p[506],pos[506],hand[32],covered[506],stamp=0;
 ll po[506],pp[506];
 int early[506],late[506],debt,mode,mx,depth;
 double unit,rate,charge,noise,price;
 float adj[505][505];
 int takes=0,wins=0,feasible=0,trials=0,levels=0;
 int dist(int v,int k)const{return max({0,lo[v]-k,k-hi[v]});}
 void prepare(State&s){
  unit=.001+min(.01,s.invQG)*38;rate=INV_B/unit;
  price=mode&1?.33:1.;
  for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
   unsigned g=junction[i][j];
   adj[i][j]=((g&524287)*.001*s.invQG-(g>>19)*.000002-price*((i<N?res[i]:0)+(j<N?bid[j]:0)))/unit;
  }
 }
 int at(int k){return k<0||k>=n?N:p[k];}
 bool attempt(State&s,RNG&r,double coin){
  ++trials;
  int a=0;double slot=-1e30;
  int cnt=mode&2?40:13;
  auto get=[&](int i){return unsigned(i)<unsigned(N)?s.p[i]:N;};
  for(int q=0;q<cnt;q++){
   int i=r.range(N);
   int L=min(N-i,(r.next()&1)?1+r.range(mx):1+r.range(3));
   if(q<cnt/3){
    int x=get(i-1);
    if(x!=N&&PREFN[x]){
     int k=s.pos[PREF[x*24+r.range(PREFN[x])]&65535];
     if(k>i&&k-i<=mx)L=k-i;
    }
   }
   if(L>=N)continue;
   int x=get(i-1),y=get(i+L),u=get(i),v=get(i+L-1);
   double z=adj[x][y]-adj[x][u]-adj[v][y]+.055*shock[r.next()&65535];
   if(debt)z+=charge*(dist(u,i)+dist(v,i+L-1));
   if(z>slot)slot=z,a=i,h=L;
  }
  if(slot<-1e20)return false;
  n=N-h;
  copy_n(s.p.data(),a,p);copy_n(s.p.data()+a,h,hand);
  copy_n(s.p.data()+a+h,n-a,p+a);
  int x=a?p[a-1]:N,y=at(a);
  double delta=adj[x][y]-adj[x][hand[0]]-adj[hand[h-1]][y];
  ll oh=s.PO[a+h]-s.PO[a],ph=s.PP[a+h]-s.PP[a];
  ll cash=-s.PO[a]*ph-(s.PP[N]-s.PP[a+h])*oh;
  double cut=mode&4?.5:.25;
  ++stamp;
  for(int d=0;d<depth;d++){
   levels++;
   po[0]=pp[0]=0;early[0]=late[n]=0;
   for(int j=0;j<n;j++){
    int v=p[j];pos[v]=j;
    po[j+1]=po[j]+O[v];pp[j+1]=pp[j]+PIN[v];
    early[j+1]=early[j]+dist(v,j);
   }
   for(int j=n-1;j>=0;--j)late[j]=late[j+1]+dist(p[j],j+h);
   int l=0,f=n,low=0,high=n;
   for(int z=0;z<h;z++)pos[hand[z]]=-1;
   for(int z=0;z<h;z++){
    int u=hand[z];
    for(int v:succ[u])if(pos[v]>=0)f=min(f,pos[v]);
    for(int v:pred[u])l=max(l,pos[v]+1);
    low=max(low,lo[u]-z-5);high=min(high,hi[u]-z+5);
   }
   int u=hand[0],v=hand[h-1];
   double score=-cut,close=0,more=0;
   ll nextCash=0;
   int pick=-1,sz=0,finish=-1;
   int first=max({0,low-mx,l-mx}),last=min(high,f);
   auto pay=[&](int k){return po[k]*ph+(pp[n]-pp[k])*oh;};
   auto row=[&](int i,int q0,int q1){
    int left=i?p[i-1]:N;
    double put=adj[left][u];
    ll add=pay(i);
    if(i>=l&&i>=low&&(!d?i!=a:true)&&q0==0){
     int right=at(i);
     ll cost=cash+add;
     double val=delta+put+adj[v][right]-adj[left][right]-cost*rate+coin+(debt-early[i]-late[i])*charge;
     if(val>close&&s.cost+cost<=B){
      for(int z=0;z<h;z++)val-=charge*dist(hand[z],i+z);
      if(val>close)close=val,finish=i;
     }
    }
    if(d+1==depth)return;
    int len=min(n-i,q1);
    for(int q=max({q0,1,l-i,low-i});q<=len;q++){
     int j=i+q;
     if(covered[p[j-1]]==stamp)break;
     int right=at(j);
     double diff=put+adj[v][right]-adj[left][p[i]]-adj[p[j-1]][right];
     // Reinsert the new block on its cheaper side as a provisional bill.
     ll cost=cash+min(add,pay(j));
     double val=delta+diff-cost*rate;
     if(val<score-.55)continue;
     int gaps=0;
     for(int z=0;z<h;z++)gaps+=max({0,lo[hand[z]]-i-z-q,i+z-hi[hand[z]]});
     val-=charge*gaps;
     val+=noise*clamp(shock[r.next()&65535],-2.,3.);
     if(val<=score)continue;
     bool ok=true;
     for(int z=i;z<j-1;z++)if(covered[p[z]]==stamp)ok=false;
     if(!ok)continue;
     score=val;pick=i;sz=q;more=diff;
     nextCash=cash+po[i]*ph+(pp[n]-pp[j])*oh-po[i]*(pp[j]-pp[i])-(pp[n]-pp[j])*(po[j]-po[i]);
    }
   };
   if(mode&8){
    for(int i=first;i<=last;i++)row(i,0,mx);
   }else{
    int lim=min(nr[u],12);
    for(int k=0;k<lim;k++){
     int i=pos[invQ[u][k]]+1;
     if(i>=first&&i<=last)row(i,0,mx);
    }
    for(int k=0;k<min(PREFN[v],18);k++){
     int j=pos[PREF[v*24+k]&65535];
     if(j<l)continue;
     for(int i=max(first,j-mx);i<=min(last,j);i++)row(i,j-i,j-i);
    }
    for(int i=first;i<=last;i++)row(i,0,0);
   }
   if(finish>=0){
    vector<int>route;route.reserve(N);route.insert(route.end(),p,p+finish);
    route.insert(route.end(),hand,hand+h);route.insert(route.end(),p+finish,p+n);
    if(route==s.p||fullCost(route)>B)return false;
    int z=0;for(int k=0;k<N;k++)z+=dist(route[k],k);
    double exact=(scoreF(route)-s.F())/unit+(debt-z)*charge+coin;
    if(exact<=1e-10)return false;
    if(mode&256){
     for(int k=0;k<N;k++)pos[route[k]]=k;
     for(int u=0;u<N;u++)for(int v:succ[u])if(pos[u]>=pos[v])abort();
     if(llabs(fullCost(route)-s.cost-cash-pay(finish))>0)abort();
    }
    s.init(route);debt=z;takes++;
    if(!debt){feasible++;wins+=s.F()>BEST_F;offerBest(s);}
    return true;
   }
   if(pick<0)break;
   int i=pick,j=i+sz,buf[32];copy_n(p+i,sz,buf);
   oh=po[j]-po[i];ph=pp[j]-pp[i];
   memmove(p+i+h,p+j,(n-j)*sizeof(int));
   copy_n(hand,h,p+i);
   for(int v=0;v<h;v++)covered[hand[v]]=stamp;
   copy_n(buf,sz,hand);
   h=sz;n=N-h;delta+=more;cash=nextCash;
  }
  return false;
 }
 void run(State&s,RNG&r,double finish){
  mode=atoi(envs("MODE","0"));
  mx=mode&16?12:6;depth=mode&32?20:8;
  double start=elapsed(),temp=.03,scale=1,reset=.34;
  prepare(s);
  debt=0;charge=.14;
  int moved=0;
  while(elapsed()<finish){
   double t=(elapsed()-start)/(finish-start);
   if(t>=reset){s=BEST;debt=0;reset+=.34;scale=1.;charge=.16;}
   double z=fmod(t,.34)/.34;
   temp=(mode&64?0.:.04)*scale*pow(.3,z);
   noise=(mode&128?.03:.1)+temp*.55;
   charge=clamp(charge*exp(.06*(debt?.20:-.8)),.055,.75);
   for(int j=0;j<12;j++){
    moved+=attempt(s,r,coins[r.next()&4095]*temp);
    if(!(trials&255)){scale=clamp(scale*exp(clamp(.25-.015*moved,-.22,.22)),.23,3.);moved=0;}
   }
  }
  s=BEST;
  fprintf(stderr,"total %d levels %d moved %d legal %d improved %d\n",trials,levels,takes,feasible,wins);
 }
};

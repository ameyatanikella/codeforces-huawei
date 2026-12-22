 double kick=.21,prob=.05,credit=.78;
 int mode=0;
 // Prices of a temporary closing link can be recovered if it is
 // displaced again. No price enters the test of a finished order.
 double deficit(int u,int v)const{
  return min(1.35,double(q.gap[u][v]));
 }
 bool chain(int root,bool rev){
  int point[L],undo[L];int n=1;point[0]=root;used[root]=1;
  int hole=root,partCount=label();
  double heat=kick*(.3+gen->uni()*1.5),cut=margin*(.45+gen->uni());
  int flips=0;double bestSeen=-1e10;
  ++stats.starts;
  while(n<min(N+1,depth)){
   int u=c.out[hole],v=c.in[c.to[hole]];
   int pick=-1;double key=-1e35,quality=0;
   ++ticks;
   bool must=partCount==2;
   auto offer=[&](int y,bool last){
    if(used[y]||marks[y]==ticks)return;
    marks[y]=ticks;
    bool merge=partCount>1&&group(y)!=part[hole];
    if(partCount>2&&!merge)return;
    if(must&&!merge&&(!(mode&8)||gen->range(5)))return;
    int a=c.out[y],b=c.in[y];
    if(q.cost[u][b]>1e6&&q.cost[a][v]>1e6)return;
    double forward=q.price(u,b),backward=q.price(a,v);
    double z=rev?backward:forward;
    double g=q.price(a,b)-z;
    double base=g-fee*(rev?q.gap[a][v]:q.gap[u][b]);
    if(merge&&must){
     c.toggle(hole,y);
     ++stats.closed;++stats.checks;
     int ok=c.evaluate();
     if(!ok){
      ++stats.legal;
      double gain=raw()-c.change*INV_B/q.unit;
      if(gain*q.unit>expected){
       double d=c.improvement();
       if(d>expected){
        expected=d;proposed=c.path();kind=0;
        order=c.edges-(c.to[0]==0)-(c.to[N]==N);
       }
      }
      double l=deficit(u,b),r=deficit(a,v);
      double refund=(mode&2)?max(l,r):(rev?l:r);
      base=gain+credit*refund;
      if(mode&4)base+=.18*max(l,r)-.11*min(l,r);
     }else{
      if(!(mode&16)||ok==1){c.toggle(hole,y);return;}
      base=-.25+(mode&4?.85:.32)*clamp(base,-1.,0.);
     }
     c.toggle(hole,y);
    }else{
     if(last)return;
     if(!merge&&partCount>1)base-=.35;
    }
    double score=base+heat*gen->uni();
    if(score>key)key=score,pick=y,quality=base;
   };
   auto&row=rev?q.prev[v]:q.next[u];
   for(int j=0;j<min(row.m,degree);j++)
    offer(rev?c.tail(row.at[j]):c.head(row.at[j]),false);
   int other=c.to[hole];
   if(must){
    int dmax=(mode&32)?6:2;
    for(int k=1;k<=dmax;k++)for(int w:{hole,other}){
     if(w>=k)offer(w-k,false);
     if(w+k<=N)offer(w+k,false);
    }
    if(mode&4)for(int k=max(0,n-5);k<n;k++){
     int w=point[k];
     if(w)offer(w-1,false);if(w<N)offer(w+1,false);
    }
   }
   if(must||mode&2){
    auto&opposite=rev?q.next[u]:q.prev[v];
    for(int j=0;j<min(opposite.m,degree);j++)
     offer(rev?c.head(opposite.at[j]):c.tail(opposite.at[j]),must);
   }
   if(!proposed.empty()||pick<0||(must&&quality< -cut))break;
   if(must&&!(mode&128)){
    if(quality<bestSeen-.04&&++flips>=4)break;
    bestSeen=max(bestSeen,quality);
   }
   used[pick]=1;undo[n]=hole;point[n++]=pick;
   c.toggle(hole,pick);++stats.steps;
   partCount=label();
   int open=rev?hole:pick;
   if(partCount>1){
    ++stats.multi;
    if(partCount<=repair&&gen->uni()<prob){
     patch(partCount,3,2);
     if(!proposed.empty())break;
     label();
    }
   }
   if(must&&partCount==1&&(mode&2)){
    double high=-1.e18;
    int start=(mode&1)?0:n-1;
    for(int j=start;j<=n;j++){
     int u0=j<n?point[j]:hole,t0=c.out[u0],h0=c.in[c.to[u0]];
     double f=deficit(t0,h0)+heat*gen->uni();
     if(f>high)open=u0,high=f;
    }
   }
   hole=open;
   if(mode&64)rev=gen->range(2);
  }
  for(int k=n-1;k>=1;k--){
   c.toggle(undo[k],point[k]);used[point[k]]=0;
  }
  used[root]=0;
  return !proposed.empty();
 }

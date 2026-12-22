 // An ordered list of the cuts in the path is maintained as each directed
 // assignment is changed. There is no requirement on the number of cycles.
 uint64_t mask[8];
 int prior[L],lastCut,firstCut,remaining,minimum,walk[103],maxWalk;
 long long pruned=0,levels[7]={},shut[7]={};
 double allowance,opportunity;
 int upper(int y)const{
  int w=y>>6;uint64_t v=mask[w]&(~0ULL<<(y&63));
  if(!v){do v=mask[++w];while(!v);}
  return 64*w+__builtin_ctzll(v);
 }
 void enter(int y){
  int b=upper(y),a=prior[b];
  node[a]=y;node[y]=b;prior[b]=y;prior[y]=a;
  mask[y>>6]|=1ULL<<(y&63);
 }
 void leave(int y){
  node[prior[y]]=node[y];prior[node[y]]=prior[y];
  mask[y>>6]^=1ULL<<(y&63);
 }
 // Evaluate just the sequence of heads in matching order. Only a potential
 // closing link is charged to the exact path. Endpoint prices telescope.
 bool search(double raised){
  --remaining;++attempts;
  int x=hole(),y=target(),u=tail(x),v=head(y);
  int bin=min(6,count/2);
  maxWalk=max(maxWalk,count);++levels[bin];
  if((count&1)&&count>=minimum){
   // Do the logarithm and feasibility scan only for plausible closures.
   double value=raised-q.price(u,v);
   if(value>-(plan&128?2.:.45)+best/unit){
    next[x]=y;
    firstCut=node[N+1];lastCut=prior[N+1];
    int t=firstCut,h=1;
    while(next[t]!=lastCut&&h<=count){t=node[next[t]];++h;}
    if(h==count){
     ++shut[bin];
     if(verify())return true;
    }
   }else ++pruned;
  }
  if(remaining<=0||count>=depth)return false;
  struct Option{int y;double key,money;};
  Option opt[8];int m=0;
  int keep=count==1?4:count==2?3:count<6?2:1;
  if(plan&2048)keep=count<=4?6:count<=8?3:2;
  if(plan&4096)keep=1;
  auto addCandidate=[&](int k,bool local){
   if(k<0||k>N||used[k]==epoch)return;
   int a=tail(k),b=head(k),l=reverse?a:u,z=reverse?v:b;
   if(q.cost[l][z]>1e6)return;
   double price=q.price(l,z);
   // The unassigned tail and head have been paid for. They may be linked
   // later directly, or by an arbitrarily long alternating path.
   double money=raised+q.price(a,b)-price;
   if(money< -allowance||raised-price< -allowance-.45){++pruned;return;}
   double key=money-.23*q.gap[l][z]+heat*rng->uni();
   if(local)key+=(plan&32?.31:.04);
   if(m>=keep&&key<=opt[m-1].key)return;
   for(int j=0;j<m;j++)if(opt[j].y==k)return;
   int j=min(m,keep-1);
   while(j&&opt[j-1].key<key)opt[j]=opt[j-1],--j;
   opt[j]={k,key,money};m=min(m+1,keep);
  };
  auto&r=reverse?q.prev[v]:q.next[u];
  for(int j=0;j<min(r.m,width);j++){
   int w=r.at[j];addCandidate(reverse?(w==N?0:s->pos[w]+1):(w==N?N:s->pos[w]),false);
  }
  if(count>1){
   int d=plan&16?4:2;
   for(int j=1;j<=d;j++){
    addCandidate(x-j,true);addCandidate(x+j,true);
    addCandidate(y-j,true);addCandidate(y+j,true);
   }
   if(!(count&1)){
    auto&o=reverse?q.next[u]:q.prev[v];
    for(int j=0;j<min(o.m,5);j++){
     int t=o.at[j];addCandidate(reverse?(t==N?N:s->pos[t]):(t==N?0:s->pos[t]+1),false);
    }
   }
  }
  for(int h=0;h<m&&remaining>0;h++){
   auto a=opt[h];int k=a.y;
   enter(k);push(k);
   bool result=search(a.money);
   pop();leave(k);
   if(result)return true;
  }
  return false;
 }
 int active(State&state,WindowPenalty&w,RNG&r,double frac,double temp,double cost,double penalty,double end){
  if(!plan||state.cost>B||frac<(plan&1024?.49:.17)||frac>.94)return 0;
  s=&state;win=&w;rng=&r;invTemp=temp;price=cost;pressure=penalty;
  if(!initDone||direction!=mirrored){
   q.build(state,10,.55,.17);initDone=true;direction=mirrored;
  }
  unit=q.unit;int wins=0;
  depth=(plan&256)?101:25;width=plan&8?18:8;
  int loops=plan&1?18:plan&2?48:7;
  minimum=(plan&4)?3:(plan&64)?9:5;
  node[N+1]=prior[N+1]=N+1;mask[(N+1)>>6]=1ULL<<((N+1)&63);
  for(int j=0;j<loops;j++){
   if(!(j&7)&&elapsed()>end)break;
   ++starts;++epoch;root=r.range(N+1);
   for(int a=0;a<3;a++){
    int h=r.range(N+1);
    if(q.gap[tail(h)][head(h)]>q.gap[tail(root)][head(root)])root=h;
   }
   count=1;gain=risk=0;rebate=0;
   last=path[0]=root;used[root]=epoch;
   reverse=r.range(2);heat=.04+.27*r.uni();
   best=-coins[r.next()&4095]/invTemp;
   allowance= -best/unit + ((plan&512)?.53:(plan&8192)?.04:.21);
   remaining=plan&2048?120:plan&256?110:29;
   proposal.clear();enter(root);
   bool result=search(q.price(tail(root),head(root)));
   leave(root);
   if(result){
    state.init(proposal);tide.record(state);
    if(!w.freeAll){w.init(state);for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];w.total=w.prefix[N];}
    if(!w.total)offerBest(state);
    ++wins;
   }
   if((plan&65536)&&(gain||risk||count!=1||abs(rebate)>1e-9||node[N+1]!=N+1))abort();
  }
  return wins;
 }
};
static Orbit orbit;

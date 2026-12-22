// Contract all but a few promising cuts. Optimize the entire order of
// the resulting strings, keeping an exact mask of completed predecessors,
// their total token count and their combined length. The transition
// reward is linearized at the live quality. On return, recheck the
// concave score, budget, route history and window payments.
struct Shards{
 static constexpr int R=12,Z=1<<R;
 int plan=0,cut[R+1],need[R],len[R],id[505],pay[R][505];
 double spent=0;
 long long calls=0,allowed=0,visits=0,offered=0,changed=0,accepted=0,kept=0,checked=0;
 int deepest=0;
 int size[Z];
 ll load[Z],out[R],rate[R];
 unsigned active[Z];
 double d[Z][R],link[R+1][R+1];
 unsigned char prev[Z][R];
 bool optimize(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double fraction){
  if(!plan||fraction<(plan&512?.47:.078)||fraction>(plan&256?.63:.948))return false;
  ++calls;
  int n=plan&1?8:plan&2?11:plan&4?12:9;
  int span=min(N,n*(plan&8?2:plan&16?8:4));
  int l=r.range(N-span+1),h=l+span;
  if(BADN&&!(plan&1024)&&r.range(4)){
   int x=s.pos[BADA[r.range(BADN)]];
   l=clamp(x-r.range(span-1),0,N-span);h=l+span;
  }
  auto&p=s.p;
  pair<double,int>rank[505];
  auto value=[&](int x,int y){
   unsigned e=junction[x][y];
   return (e&524287)*.001*s.invQG-(e>>19)*.000002;
  };
  for(int k=l+1;k<h;k++){
   int x=p[k-1],y=p[k];
   double loss=res[x]+bid[y]-value(x,y);
   rank[k-l-1]={-loss/scal-(plan&2048?.019:plan&4096?.29:.089)*shock[r.next()&65535],k};
  }
  nth_element(rank,rank+n-1,rank+span-1);
  for(int k=1;k<n;k++)cut[k]=rank[k-1].second;
  sort(cut+1,cut+n);cut[0]=l;cut[n]=h;
  for(int t=0;t<n;t++){
   int a=cut[t],b=cut[t+1];len[t]=b-a;
   out[t]=s.PO[b]-s.PO[a];rate[t]=s.PP[b]-s.PP[a];
   fill(id+a,id+b,t);need[t]=0;
   for(int k=a;k<b;k++)for(int v:pred[p[k]]){
    int j=s.pos[v];if(l<=j&&j<a)need[t]|=1<<id[j];
   }
   if(!w.freeAll){
    auto test=[](int){return false;};
    for(int k=0;k<=span-len[t];k++){
     int delta=0;
     if(!w.run(a,b-1,l+k-a,delta,test))delta=w.forbidden;
     pay[t][k]=delta;
    }
   }
  }
  double shake=(plan&32?.32:plan&64?1.2:plan&128?0.:.74)/invT;
  auto tail=[&](int i){return i==n?(l?p[l-1]:N):p[cut[i+1]-1];};
  auto head=[&](int i){return i==n?(h<N?p[h]:N):p[cut[i]];};
  for(int i=0;i<=n;i++)for(int t=0;t<=n;t++){
   int x=tail(i),y=head(t);
   link[i][t]=value(x,y)+(relief.strength?relief.rebate[x][y]:0.);
   if(shake)link[i][t]+=shake*shock[r.next()&65535];
  }
  int all=(1<<n)-1;
  fill_n(active,all+1,0u);
  active[0]=1u<<n;size[0]=0;load[0]=0;
  for(int mask=0;mask<all;mask++){
   if(!active[mask])continue;
   ++visits;
   int k=size[mask];
   for(int fresh=all^mask;fresh;fresh&=fresh-1){
    int v=__builtin_ctz(fresh);
    if(need[v]&~mask)continue;
    int pay0=w.freeAll?0:pay[v][k];
    if(pay0==w.forbidden)continue;
    ++allowed;
    int to=mask|(1<<v);
    double high=-1.e60;int who=-1;
    for(unsigned m=active[mask];m;m&=m-1){
     int u=__builtin_ctz(m);
     double b=(mask?d[mask][u]:0.)+link[u][v];
     if(b>high)high=b,who=u;
    }
    size[to]=k+len[v];load[to]=load[mask]+out[v];
    active[to]|=1u<<v;prev[to][v]=who;
    d[to][v]=high-(load[mask]+s.PO[l]-s.PO[cut[v]])*rate[v]*price*INV_B-pressure*pay0;
   }
  }
  int last=-1;double best=-1.e60;
  for(unsigned a=active[all];a;a&=a-1){
   int v=__builtin_ctz(a);double x=d[all][v]+link[v][n];
   if(x>best)best=x,last=v;
  }
  if(last<0)return false;
  int order[R],mask=all;
  int diff=0;
  for(int i=n-1;i>=0;i--){
   order[i]=last;diff+=(last!=i);
   int u=prev[mask][last];mask^=1<<last;last=u;
  }
  if(!diff)return false;
  ++offered;
  int temp[505],k=l,debt=0,t=n;
  double bonus=0.;
  for(int i=0;i<n;i++){
   int u=order[i];
   copy(p.begin()+cut[u],p.begin()+cut[u+1],temp+k);
   if(!w.freeAll)debt+=pay[u][k-l];
   if(relief.strength)bonus+=relief.rebate[tail(t)][head(u)]-relief.rebate[tail(i?i-1:n)][head(i)];
   k+=len[u];t=u;
  }
  if(relief.strength)bonus+=relief.rebate[tail(t)][head(n)]-relief.rebate[tail(n-1)][head(n)];
  Move m;m.a=l;m.c=h-1;m.b=cut[1];
  if(!w.freeAll)debt-=w.before(m);
  ll delta=0,context=s.PO[l];
  for(int i=l;i<h;i++){
   delta+=(context-s.PO[s.pos[temp[i]]])*PIN[temp[i]];
   context+=O[temp[i]];
  }
  auto toll=[&](int x,int y,int sg){
   unsigned v=junction[x][y];m.dGi+=sg*int(v&524287);m.dEi+=sg*int(v>>19);
  };
  for(int i=0;i<=n;i++){
   toll(tail(i?order[i-1]:n),head(i<n?order[i]:n),1);
   toll(tail(i?i-1:n),head(i<n?i:n),-1);
  }
  m.dC=delta;
  if(plan&65536){
   ++checked;
   vector<int>q=p;
   copy(temp+l,temp+h,q.begin()+l);
   State t;t.init(q);int charge=0;
   double test=0.;
   for(int i=0;i<N;i++){
    int u=q[i];if(t.pos[u]!=i||w.distance(u,i)>8)abort();
    for(int v:pred[u])if(t.pos[v]>=i)abort();
    charge+=w.multiplier[u]*w.distance(u,i);
    if(i&&relief.strength)test+=relief.rebate[q[i-1]][u]-relief.rebate[p[i-1]][p[i]];
   }
   if(abs(bonus-test)>2.e-7||s.cost+delta!=t.cost||s.Gi+m.dGi!=t.Gi||s.Ei+m.dEi!=t.Ei||w.total+debt!=charge)abort();
  }
  double gain=deltaF(s,m,1,price)+bonus-pressure*debt;
  if(gain+((plan&8192)?0.:coins[r.next()&4095]/invT)<=0||tide.avoid(s,m,gain))return false;
  ++accepted;changed+=diff;deepest=max(deepest,diff);
  copy(temp+l,temp+h,p.begin()+l);
  s.rebuild(l,h-1);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,debt);
  double old=BEST_F;
  tide.record(s);if(!w.total)offerBest(s);
  if(BEST_F>old+1.e-12)++kept;
  return true;
 }
} shards;

// For each interval of the live schedule, project its jobs into the order
// of an archived schedule. Each resulting list is topological even when
// the two surrounding prefixes have nothing in common. Concatenating these
// replacements preserves all cross-interval precedences. Optimize all
// boundaries and donor choices together, keeping the last agent as a label.
struct Mosaic{
 static constexpr int W=64,T=40;
 int plan=0;int pos[T][505],used[505][W];double unit;
 struct Cell{double v;int l,prev,t;};
 Cell dp[505][W];int last[505][W],count[505];
 long calls=0,pieces=0,made=0,kept=0,wins=0,records=0,checked=0,changed=0;
 double spent=0;
 double edge(int a,int b){
  auto e=junction[a][b];
  double p=(e&524287)*unit-(e>>19)*.000002;
  if((plan&32)&&relief.strength)p+=relief.rebate[a][b];
  return p;
 }
 int penalty(const WindowPenalty&w,int u,int slot){
  if(w.freeAll)return 0;
  int z=WindowPenalty::distance(u,slot);
  return z>8?1000000:z*w.multiplier[u];
 }
 bool solve(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double deadline){
  if(net.n<3)return false;
  ++calls;unit=.001*s.invQG;
  int width=min(N,plan&1?12:plan&2?W:30);
  int donors=min(net.n,plan&4?3:plan&8?24:9);
  int span=min(net.n,plan&16?net.n:plan&64?84:720);
  for(int d=0;d<donors;d++){
   int a=(d*span+r.range(span))/donors;
   auto p=net.p[net.n-1-a];
   for(int i=0;i<N;i++)pos[d][p[i]]=i;
  }
  for(int i=1;i<=N;i++){fill_n(used[i],width,0);count[i]=0;}
  dp[0][0]={0,0,0,0};last[0][0]=N;count[0]=1;
  double base=0;
  for(int l=0;l<N;l++){
   if(!(l&15)&&elapsed()>deadline)return false;
   int v=s.p[l],z[W],h=min(N,l+width);
   int done[W]={},prev[W];
   double rent[W];
   auto send=[&](int t,int end,int x,int y,double body,int penaltySum){
    if(penaltySum>=1000000)return;
    int k=s.pos[x]-l;
    if(!done[k]){
     done[k]=1;rent[k]=-1.e100;
     for(int i=0;i<count[l];i++){
      double val=dp[l][i].v+edge(last[l][i],x);
      if(val>rent[k])rent[k]=val,prev[k]=i;
     }
    }
    double val=rent[k]+body-pressure*penaltySum;
    int &slot=used[end][end-1-s.pos[y]];
    if(!slot){
     slot=++count[end];last[end][slot-1]=y;
    }else if(dp[end][slot-1].v>=val)return;
    dp[end][slot-1]={val,l,prev[k],t};
   };
   send(-1,l+1,v,v,0,penalty(w,v,l));
   base+=edge(l?s.p[l-1]:N,v)-pressure*penalty(w,v,l);
   for(int d=0;d<donors;d++){
    z[0]=v;double reward=0;ll cost=0;
    int bill=penalty(w,v,l);
    for(int j=l+1;j<h;j++){
     int u=s.p[j],m=j-l,i=m;
     while(i&&pos[d][z[i-1]]>pos[d][u]){
      int x=z[i]=z[i-1];
      cost+=O[u]*PIN[x]-O[x]*PIN[u];
      bill+=penalty(w,x,l+i)-penalty(w,x,l+i-1);--i;
     }
     int x=i?z[i-1]:N,y=i<m?z[i+1]:N;
     z[i]=u;bill+=penalty(w,u,l+i);
     reward+=edge(x,u)+edge(u,y)-edge(x,y);
     // If either end coincides with the host, that singleton and the
     // shorter interval reach the same label for the same cost.
     if(z[0]==v||i==m)continue;
     ++pieces;
     send(d,j+1,z[0],z[m],reward-cost*INV_B*price,bill);
    }
   }
  }
  int top=0;
  for(int i=1;i<count[N];i++)if(dp[N][i].v>dp[N][top].v)top=i;
  if(dp[N][top].v<base+1.e-12)return false;
  ++made;vector<int> order=s.p;
  int parts=0;
  for(int i=N,slot=top;i;){
   Cell h=dp[i][slot];
   if(h.t>=0){
    ++parts;
    sort(order.begin()+h.l,order.begin()+i,[&](int u,int v){return pos[h.t][u]<pos[h.t][v];});
   }
   slot=h.prev;i=h.l;
  }
  State q;q.init(order);
  int post=0;
  for(int i=0;i<N;i++)post+=penalty(w,order[i],i);
  double gain=q.F()-s.F()-(price-1.)*(q.cost-s.cost)*INV_B-pressure*(post-w.total);
  double delta=0;
  if(plan&32)for(int i=1;i<N;i++)
   delta+=edge(order[i-1],order[i])-edge(s.p[i-1],s.p[i]);
  if(plan&32)gain=delta-(q.cost-s.cost)*INV_B*price-pressure*(post-w.total);
  if(plan&65536){
   ++checked;
   double expected=0;
   for(int i=1;i<N;i++)expected+=edge(order[i-1],order[i])-edge(s.p[i-1],s.p[i]);
   expected-=(q.cost-s.cost)*INV_B*price+pressure*(post-w.total);
   if(abs(expected-(dp[N][top].v-base))>1.e-8||post>=1000000)abort();
   for(int i=0;i<N;i++)for(int a:pred[order[i]])if(q.pos[a]>=i)abort();
  }
  if(q.cost>B||post>=1000000)return false;
  double old=BEST_F;
  if(!post)offerBest(q);
  records+=BEST_F>old+1.e-12;
  if(gain<=1.e-12)return false;
  ++kept;changed+=parts;
  s=std::move(q);w.init(s);w.total=post;
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  tide.record(s);return true;
 }
} mosaic;

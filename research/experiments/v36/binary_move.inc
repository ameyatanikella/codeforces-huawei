// A stable split around a proposed backward link. Try every pair of run
// lengths for one left cardinality H. B1 A1 B2 A2 becomes A1 A2 B1 B2.
// Variations interleave the two groups at different places in the old
// order. The cuts span [a,e), with b,c,d as internal boundaries.
struct Divide{
 int policy=atoi(envs("FIT","1")),step=atoi(envs("EVERY","512"));
 int attempts=atoi(envs("RETRY","3")),range=atoi(envs("RANGE","48"));
 double heat=atof(envs("WARM",".6")),start=atof(envs("BEGIN",".29"));
 long long runs=0,anchors=0,trials=0,pay=0,accepted=0,first=0,legal=0,benefit=0;
 struct Plan{
  int b=0,c=0,d=0,w=0;double weight=0,actual=0;
  Move m;
 };
 static bool ordered(const State&s,int a,int b,int c,int d,int e){
  for(int k=a;k<b;k++)for(int v:succ[s.p[k]]){
   int j=s.pos[v];if((j>=b&&j<c)||(j>=d&&j<e))return false;
  }
  for(int k=c;k<d;k++)for(int v:succ[s.p[k]]){
   int j=s.pos[v];if(j>=d&&j<e)return false;
  }
  return true;
 }
 static void change(State&s,WindowPenalty&w,const Plan&p){
  auto&m=p.m;
  int a=m.a,b=p.b,c=p.c,d=p.d,e=m.c+1,moved[505];
  auto z=s.p.data(),t=moved;
  t=copy(z+b,z+c,t);t=copy(z+d,z+e,t);t=copy(z+a,z+b,t);t=copy(z+c,z+d,t);
  copy(moved,t,z+a);s.rebuild(a,e-1);
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,p.w);
 }
 void best(const State&s,const WindowPenalty&w,Plan&chosen,int a,int e,int H,double coin,
           double price,double pressure,double jitter,unsigned index){
  int R=e-a-H;if(R<2||H<2)return;
  int u=s.p[e-1],v=s.p[a],l=a?s.p[a-1]:N,r=e<N?s.p[e]:N;
  if(WindowPenalty::distance(u,a+H-1)>8||WindowPenalty::distance(v,a+H)>8)return;
  ++anchors;
  int before=w.total?w.prefix[e]-w.prefix[a]:0;
  int endB=a+R;
  Move m;m.a=a;m.c=e-1;
  auto arc=[&](int x,int y){return junction[s.p[x-1]][s.p[y]];};
  uint32_t removed=junction[l][v]+junction[u][r],insert=junction[u][v];
  // Precedences crossed by the split are exactly B1 -> A1 or A2,
  // and B2 -> A2. Three inversions of blocks contribute to the bill.
  for(int p=1;p<R;p++){
   int b=a+p;
   uint32_t loss=removed+arc(b,b),gain=insert+junction[l][s.p[b]];
   ll Bo=s.PO[b]-s.PO[a],Bp=s.PP[b]-s.PP[a];
   for(int q=1;q<H;q++){
    ++trials;
    int c=b+q,d=endB+q;
    uint32_t A=gain+arc(c,d)+arc(b,c)+junction[s.p[d-1]][r],Z=loss+arc(c,c)+arc(d,d);
    m.dGi=int(A&524287)-int(Z&524287);m.dEi=int(A>>19)-int(Z>>19);
    ll Ao=s.PO[e]-s.PO[d],Ap=s.PP[e]-s.PP[d];
    m.dC=(s.PO[c]-s.PO[b])*Bp-(s.PP[c]-s.PP[b])*Bo+
           Ao*(Bp+s.PP[d]-s.PP[c])-Ap*(Bo+s.PO[d]-s.PO[c]);
    double z=coin+deltaF(s,m,1,price);
    if(z+pressure*before<=0)continue;
    double noise=jitter*shock[(index+31*b+127*c+317*d)&65535];
    double need=max(0.,chosen.weight-noise);
    if(z+pressure*before<=need)continue;
    ++pay;
    int diff=-before;
    auto reject=[&](int g){return z-pressure*g<=need;};
    if(!w.freeAll&&(!w.run(a,b-1,H,diff,reject)||!w.run(d,e-1,-R,diff,reject)
        ||!w.run(b,c-1,-p,diff,reject)||!w.run(c,d-1,H-q,diff,reject)))continue;
    if(!ordered(s,a,b,c,d,e))continue;
    z-=pressure*diff;
    if(z>0&&z+noise>chosen.weight)chosen={b,c,d,diff,z+noise,z-coin,m};
   }
  }
 }
 bool run(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  ++runs;
  for(int z=0;z<attempts;++z){
   int u=(BADN&&r.range(4)==0)?BADA[r.range(BADN)]:r.range(N);
   int j=recent.count?r.range(recent.count):-1;
   int v=(j<0||policy==4)?(tableQ[u][r.range(32)]&65535):recent.next[u][j];
   if(v<0)continue;
   int e=s.pos[u]+1,a=s.pos[v],m=e-a;
   if(m<4||m>range||!canBeAdj(u,v))continue;
   int h=2+r.range(m-3);
   if(j>=0&&policy!=3){
    int at=recent.rank[u][j];
    if(policy==2)h=at+1-a;
    else{
     h=0;
     for(int k=a;k<e;++k)h+=recent.rank[s.p[k]][j]<=at;
     if(policy==5)h+=r.range(5)-2;
    }
    h=clamp(h,2,m-2);
   }
   auto mark=r.next();Plan p;
   int low=policy==6?2:h,high=policy==6?m-2:h;
   for(int i=low;i<=high;++i)best(s,w,p,a,e,i,coins[mark&4095]/invT,price,pressure,heat/invT,unsigned(mark>>22));
   if(!p.b)return false;
   ++accepted;first+=p.actual>0;benefit+=p.w<0;
   change(s,w,p);
   if(!w.total){legal++;offerBest(s);}
   return true;
  }
  return false;
 }
};

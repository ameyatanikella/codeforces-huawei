from pathlib import Path
s=Path("candidate.cpp").read_text()
s=s.replace("static inline bool quick(const State&s,RNG&rng,Move&m){","""static int hole=-1,nextHole,opening,fanout;
static double credit,trace,moveTrace;
static int follow[505][12],numFollow[505];
static inline bool quick(const State&s,RNG&rng,Move&m){""")
s=s.replace(" int x=s.pos[u],e=tableQ[u][(r>>35)&31];", """ bool opened=hole>=0&&int(r>>60)<opening;
 if(opened)u=hole;
 int x=s.pos[u],e=tableQ[u][(r>>35)&31];""")
s=s.replace(" int y=s.pos[v];\n if(y==x||y==x+1)return false;\n bool left=x<y;", """ if(opened&&fanout&&(r&8)&&x+1<N){
  v=s.p[x+1];
  if(!numFollow[v])return false;
  u=follow[v][((r>>5&1023)*numFollow[v])>>10];
  x=s.pos[u];e=v;
 }
 int y=s.pos[v];
 if(y==x||y==x+1)return false;
 bool left=x<y;""")
s=s.replace(' m.dC=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);',''' m.dC=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
 if(opened){
   auto loss=[&](int t,int w,unsigned z){
    return t==N||w==N?-1e5:res[t]+bid[w]-(z&131071)*.001*s.invQG+(z>>17)*.000002;
   };
   double l=loss(i,D,w1);nextHole=i;
   double q=loss(j,C,w2);if(q>l)l=q,nextHole=j;
   q=loss(k,A,w3);if(q>l)l=q,nextHole=k;
   moveTrace=credit*(max(0.,l)-max(0.,u==i?loss(i,A,r1):u==j?loss(j,D,r2):loss(k,C,r3)));
   if(u!=hole)moveTrace=credit*(max(0.,l)-max(0.,hole==i?loss(i,A,r1):hole==j?loss(j,D,r2):loss(k,C,r3)));
 }''')
s=s.replace(' const int local=1;', ''' const int local=1;
 opening=atoi(envs("OPEN","4"));fanout=atoi(envs("FAN","1"));credit=trace=atof(envs("PRICE",".77"));
 int life=atoi(envs("LIFE","128")),expiry=0;
 hole=-1;
 for(int v=0;v<N;v++){
  pair<double,int> t[505];int n=0;
  for(int u=0;u<N;u++)if(weight[u][v]>-10)t[n++]={res[u]-weight[u][v],u};
  int e=numFollow[v]=min(n,12);partial_sort(t,t+e,t+n);
  for(int i=0;i<e;i++)follow[v][i]=t[i].second;
 }''')
s=s.replace('  Move m;\n  if(local && shortlist', '''  Move m;
  if(shortlist&&iters>=expiry){hole=BADN?BADA[rng.range(BADN)]:rng.range(N);expiry=iters+life;}
  moveTrace=0;nextHole=-1;
  if(local && shortlist''')
s=s.replace('  double d=deltaF(s,m,1,price);','  double d=deltaF(s,m,1,price)+moveTrace;')
s=s.replace('  accepted++;','''  if(nextHole>=0&&nextHole<N){hole=nextHole;expiry=iters+life;}
  accepted++;''')
Path('lab.cpp').write_text(s)

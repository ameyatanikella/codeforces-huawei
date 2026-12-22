// Exchange two disjoint directed intervals. The resulting four boundaries
// can be reopened exactly as the three boundaries of an ordinary rotation.
struct DoubleBridge{
 int plan=0;
 long offered=0,won=0,inner=0,used=0,passed=0,check=0,opened=0;
 double credit(const State&s,const Move&m,double*worst=nullptr){
  if(m.type!=2)return 0;
  double high=0;
  auto pair=[&](int a,int b){
   int x=a?s.p[a-1]:N,y=b?s.p[b-1]:N,u=a==N?N:s.p[a],v=b==N?N:s.p[b];
   auto gap=[&](int i,int j){
    if(i==N||j==N)return 0.;
    auto q=junction[i][j];
    return res[i]+bid[j]-(q&524287)*.001*s.invQG+(q>>19)*.000002;
   };
   if(worst)high=max({high,gap(x,v),gap(y,u)});
   auto &w=relief.rebate;
   return w[x][v]+w[y][u]-w[x][u]-w[y][v];
  };
  double z=pair(m.a,m.j)+pair(m.b,m.c+1);
  if(worst)*worst=high;
  return relief.strength?z:0.;
 }
 int partner(const State&s,int g){
  int u=s.p[g-1],v=s.p[g];
  int k=-1,score=-1000000000;
  auto visit=[&](int h){
   if(!h||h>=N||abs(g-h)<2)return;
   int q=crossVal(s,g,h)-int(.33*28000*abs(g-h)/N);
   if(q>score)score=q,k=h;
  };
  if(plan&1024)for(int i=0;i<min(xc[u],3);i++)visit(s.pos[crossed[u][i]]);
  if(!(plan&1024)||k<0){
   for(int i=0;i<min(PREFN[u],4);i++)visit(s.pos[PREF[u*24+i]&65535]);
   for(int i=0;i<min(nr[v],4);i++)visit(s.pos[invQ[v][i]]+1);
  }
  return k;
 }
 bool pairUp(const State&s,int g,int k,int step,Move&m){
  int x=min(g,k),y=max(g,k);
  int l=1+(step>>1),r=l;
  if((plan&512)&&step>=2){
   l=step&1?coalBwd[s.p[x-1]]:coalFwd[s.p[x]];
   r=step&1?coalBwd[s.p[y-1]]:coalFwd[s.p[y]];
  }
  int a=x-(step&1?l:0),b=a+l,c=y-(step&1?r:0),d=c+r;
  if(a<0||b>=c||d>N)return false;
  if(!step&&x+1>=y)return false;
  m.type=2;m.a=a;m.b=b;m.j=c;m.c=d-1;
  int f=a?s.p[a-1]:N,h=d==N?N:s.p[d];
  int i=s.p[a],j=s.p[b-1],u=s.p[b],v=s.p[c-1],p=s.p[c],q=s.p[d-1];
  unsigned A=junction[f][p]+junction[q][u]+junction[v][i]+junction[j][h];
  unsigned Z=junction[f][i]+junction[j][u]+junction[v][p]+junction[q][h];
  m.dGi=int(A&524287)-int(Z&524287);m.dEi=int(A>>19)-int(Z>>19);
  m.dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
  return true;
 }
 void test(const State&s,const WindowPenalty&w){
  ++check;
  ll g,e;fullGEi(s.p,g,e);
  if(s.Gi!=g||s.Ei!=e||fullCost(s.p)!=s.cost)abort();
  int sum=0;
  for(int k=0;k<N;k++){
   int u=s.p[k];if(s.pos[u]!=k)abort();
   if(s.PP[k]+PIN[u]!=s.PP[k+1]||s.PO[k]+O[u]!=s.PO[k+1])abort();
   if(!w.freeAll){
    int d=w.distance(u,k);
    if(d>8||d*w.multiplier[u]!=w.D[k])abort();
    sum+=w.D[k];
    if(w.total&&w.prefix[k+1]!=sum)abort();
   }
   for(int v:succ[u])if(s.pos[v]<=k)abort();
  }
  if(sum!=w.total)abort();
 }
} bridge;

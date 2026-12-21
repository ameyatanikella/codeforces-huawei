inject('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',r'''
// Take a candidate arc and carry both supporting blocks towards an
// interior meeting point. Moving the meeting point changes a prefix
// bill and two exposed endpoints, making a full gap scan inexpensive.
static int archEvery=atoi(envs("EVERY","128")),archLen=atoi(envs("SIZE","5"));
static double archStart=atof(envs("START",".29")),archHeat=atof(envs("HEAT","1."));
static bool arch(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int u=r.range(N);
 if(BADN&&r.range(3)==0)u=BADA[r.range(BADN)];
 int v=tableQ[u][r.range(32)]&65535;
 if(r.range(3)==0&&nr[u]){v=u;u=invQ[v][r.range(min(nr[v],5))];}
 int b=s.pos[u]+1,c=s.pos[v];
 if(b+2>c)return false;
 int l=min(b,1+r.range(archLen)),q=min(N-c,1+r.range(archLen));
 if(r.range(2))l=coalBwd[u];
 if(r.range(2))q=coalFwd[v];
 int a=b-l,d=c+q;
 if(a<0||d>N)return false;
 int lo0=max({b+1,lo[u]-4,lo[v]-5}),hi0=min({c-1,hi[u]+6,hi[v]+5});
 if(hi0<lo0)return false;
 ll L=s.PO[b]-s.PO[a],R=s.PO[d]-s.PO[c],P=s.PP[b]-s.PP[a],Q=s.PP[d]-s.PP[c];
 int x=s.p[a],y=s.p[d-1],i=a?s.p[a-1]:N,j=d==N?N:s.p[d],f=s.p[b],t=s.p[c-1];
 unsigned add=junction[i][f]+junction[t][j]+junction[u][v];
 unsigned sub=junction[i][x]+junction[u][f]+junction[t][v]+junction[y][j];
 double temp=archHeat/invT;
 double best=0;
 Pivot::Pick ans;
 for(int h=lo0;h<=hi0;h++){
  int k=s.p[h-1],z=s.p[h];
  unsigned A=add+junction[k][x]+junction[y][z],B0=sub+junction[k][z];
  Move m;m.a=a;m.b=b;m.j=c;m.c=d-1;
  m.dGi=int(A&524287)-int(B0&524287);m.dEi=int(A>>19)-int(B0>>19);
  m.dC=(s.PO[h]-s.PO[b])*P-(s.PP[h]-s.PP[b])*L+(s.PP[c]-s.PP[h])*R-(s.PO[c]-s.PO[h])*Q;
  double credit=coins[r.next()&4095]*temp;
  double raw=m.dGi*s.invQG*.001-m.dEi*2.e-6-m.dC*price*INV_B+credit;
  if(raw+pressure*w.before(m)<=best)continue;
  Move p=m,p2=m;p.c=h-1;p2.a=h;p2.b=c;
  auto no=[](int){return false;};
  int left=w.delta(s,p,w.before(p),no);if(left==w.forbidden)continue;
  int right=w.delta(s,p2,w.before(p2),no);if(right==w.forbidden)continue;
  double diff=deltaF(s,m,1,price)+credit-pressure*(left+right);
  if(diff<=best||!precedenceBlock(s,p)||!precedenceBlock(s,p2))continue;
  best=diff;ans={m,h,left+right,diff,diff};
 }
 if(!ans.mid)return false;
 Pivot::apply(s,w,ans);
 if(!w.total)offerBest(s);
 return true;
}
''')
inject('   if(soft&&dual.mode','''   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))
    for(int j=0;j<max(1,256/archEvery);j++)accepted+=arch(s,win,rng,invT,price,pressure);''')

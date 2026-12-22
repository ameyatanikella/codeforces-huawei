with open('research/sources/former_names/solver_v27.cpp') as f:
    base = f.read()

# --- S2: twoLink (2-link-guided 3-cut proposal) ---
s2 = base
twolink_fn = '''
static inline bool twoLink(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){
 uint64_t a=r.next(),b=r.next();
 int u=int((uint64_t(uint32_t(a))*N)>>32);
 if(int(a>>56&15)<activeP&&na)u=active[((a>>16&65535)*na)>>16];
 else if(!(a&3)&&BADN)u=BADA[((a>>16&65535)*BADN)>>16];
 int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 int j=s.pos[v];
 if(i==j||i-1==j)return false;
 int x=i==N?N:s.p[i],y=!j?N:s.p[j-1];
 ll q=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
 double P=INV_B*price*p,Q=INV_B*price*q;
 uint32_t l=junction[u][v],h=junction[u][x]+junction[y][v];
 const double scale=s.invQG*.001;
 double th=1.0/invT,best=0.0;
 int kept=-1;
 int cands[12],nc=0;
 if(y<N){
  int lim=min(PREFN[y],6);
  for(int t=0;t<lim;t++){
   int w=PREF[y*24+t]&65535;
   int k=s.pos[w];
   if((i<j)?(k<i||k>j):(k>j&&k<i))cands[nc++]=k;
  }
 }
 if(x<N){
  int lim=min(nr[x],6);
  for(int t=0;t<lim;t++){
   int w=invQ[x][t];
   int k=s.pos[w]+1;
   if((i<j)?(k<i||k>j):(k>j&&k<i))cands[nc++]=k;
  }
 }
 if(!nc)return false;
 for(int t=0;t<nc;t++){
  int w=cands[t];
  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;
  uint32_t ge=l+junction[y][d]+junction[o][x],old=h+junction[o][d];
  int dg=int(ge&524287)-int(old&524287),dr=int(ge>>19)-int(old>>19);
  double coin=coins[(b+t*997)&4095]*th;
  double z=slack+dg*scale-dr*2e-6-(s.PO[w]-s.PO[i])*P+(s.PP[w]-s.PP[i])*Q+coin;
  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
  }
 }
 if(kept<0)return false;
 int k=kept;
 m.type=0;
 m.a=min({i,j,k});m.c=max({i,j,k})-1;m.b=i+j+k-m.a-m.c-1;
 m.dC=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;
 return true;
}
'''
anchor = 'static int layers;'
assert anchor in s2
s2 = s2.replace(anchor, twolink_fn + anchor, 1)

# Call twoLink on 1/8 of the quick/fan branch (chance=4 -> fan, chance=4..5 -> twoLink, else quick)
old_branch = '''   if((int)(rng.s>>48&15)<chance){
    if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;
   }else if(!quick(s,rng,m))continue;'''
new_branch = '''   int sel=(int)(rng.s>>48&15);
   if(sel<chance){
    if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;
   }else if(sel<chance+2){
    if(!twoLink(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;
   }else if(!quick(s,rng,m))continue;'''
assert old_branch in s2
s2 = s2.replace(old_branch, new_branch, 1)

with open('research/experiments/v29/v29_s2.cpp', 'w') as f:
    f.write(s2)

# --- S3: Post-SA restructured (give diagram W=128 & reinsertK & full 2-pass splice real budget) ---
s3 = base
old_post = '''   double cutoff=.925,until=.974;
   int len=24,cap=2,skip=1;
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;
   int loops=0;

   if(N>=50&&!BEST.p.empty()){
    const double f=.949;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }

   while(!BEST.p.empty()&&elapsed()<TL*until){
    int x=chart(cur,rng,len,cap,loops?2+rng.range(3):skip,TL*until,1.);
    if(x<0)break;
    loops++;
   }

   cur=BEST.p.empty()?cur:BEST;

   const double maomStop=TL*0.985;'''
new_post = '''   double cutoff=.875,until=.925;
   int len=24,cap=2,skip=1;
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;
   int loops=0;

   if(N>=50&&!BEST.p.empty()){
    const double f=.908;
    for(int pass=0;pass<2&&elapsed()<TL*f;pass++){
     double before=BEST_F;
     for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j++)
      splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
     if(BEST_F<=before+1e-12)break;
    }
   }

   while(!BEST.p.empty()&&elapsed()<TL*until){
    int x=chart(cur,rng,len,cap,loops?2+rng.range(3):skip,TL*until,1.);
    if(x<0)break;
    loops++;
   }

   cur=BEST.p.empty()?cur:BEST;

   const double maomStop=TL*0.986;'''
assert old_post in s3
s3 = s3.replace(old_post, new_post, 1)

# Upgrade diagram beam width from 64 to 128 in MAOM
old_diag_call = '''     diagram(cur,rng,l,l+n,m,64,maomStop,cw);'''
new_diag_call = '''     diagram(cur,rng,l,l+n,m,128,maomStop,cw);'''
assert old_diag_call in s3
s3 = s3.replace(old_diag_call, new_diag_call, 1)

with open('research/experiments/v29/v29_s3.cpp', 'w') as f:
    f.write(s3)

# --- S4: swapBath (O(N) Gibbs-sampled equal-length 4-cut separated block exchange) ---
s4 = base
swapbath_fn = '''
static bool swapBath(const State&s,RNG&r,Move&m,double invT,double price,double pressure,double&carry){
 int len=(r.next()&3)?1:2;
 int a=(BADN&&r.range(4)==0)?(s.pos[BADA[r.range(BADN)]]):r.range(N-len+1);
 if(a+len>N)a=N-len;
 int b=a+len;
 int loX=0,hiX=N-len;
 for(int i=a;i<b;i++){
  int u=s.p[i];
  loX=max(loX,lo[u]-i+a);hiX=min(hiX,hi[u]-i+a);
  for(int v:pred[u])if(s.pos[v]<a)loX=max(loX,s.pos[v]+1);
  for(int v:succ[u])if(s.pos[v]>=b)hiX=min(hiX,s.pos[v]-len);
 }
 if(loX>hiX)return false;
 int x0=s.p[a],x1=s.p[b-1],xl=s.at(a-1),xr=s.at(b);
 auto val=[&](int u,int v){
  if(u<0||v<0||u>=N||v>=N)return 0.0;
  uint32_t z=junction[u][v];
  return int(z&524287)*s.invQG*.001-int(z>>19)*2.e-6;
 };
 double baseX=val(xl,x0)+val(x1,xr);
 unsigned mask=r.next()&65535;
 double T=therm/invT,ss=0;
 int bestC=-1;
 double best=T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8);
 double pB=price*INV_B;
 for(int c=loX;c<=hiX;c++){
  if(c>=a-len&&c<=b)continue; // skip overlapping or adjacent (adjacent is rotation)
  int d=c+len;
  // Check Y=[c,d) fits in [a,b) windows
  bool ok=true;
  for(int t=0;t<len;t++){
   int u=s.p[c+t];
   if(a+t<lo[u]||a+t>hi[u]){ok=false;break;}
  }
  if(!ok)continue;
  int y0=s.p[c],y1=s.p[d-1],yl=s.at(c-1),yr=s.at(d);
  double dGR=(val(xl,y0)+val(y1,xr)+val(yl,x0)+val(x1,yr))-(baseX+val(yl,y0)+val(y1,yr));
  int A=a<c?a:c, B2=A+len, C=a<c?c:a, D=C+len;
  ll dC=(s.PO[D]-s.PO[B2])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B2])*(s.PO[C]-s.PO[A]);
  double z=dGR-pB*double(dC);
  double nx=shock[(mask+c)&65535]*T;
  if(z+nx>best)best=z+nx,bestC=c,ss=nx;
 }
 if(bestC<0)return false;
 int A=a<bestC?a:bestC, B2=A+len, C=a<bestC?bestC:a, D=C+len;
 m.type=2;m.a=A;m.b=B2;m.j=C;m.c=D-1;
 m.dC=(s.PO[D]-s.PO[B2])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B2])*(s.PO[C]-s.PO[A]);
 m.dGi=0;m.dEi=0;
 auto addEdge=[&](int u,int v,int sgn){
  if(u<0||v<0||u>=N||v>=N)return;
  uint32_t z=junction[u][v];
  m.dGi+=sgn*int(z&524287);
  m.dEi+=sgn*int(z>>19);
 };
 int xl2=s.at(A-1),xr2=s.at(B2),yl2=s.at(C-1),yr2=s.at(D);
 int u0=s.p[A],u1=s.p[B2-1],v0=s.p[C],v1=s.p[D-1];
 addEdge(xl2,v0,1); addEdge(v1,xr2,1); addEdge(yl2,u0,1); addEdge(u1,yr2,1);
 addEdge(xl2,u0,-1); addEdge(u1,xr2,-1); addEdge(yl2,v0,-1); addEdge(v1,yr2,-1);
 carry=max(0.,ss);
 return true;
}
'''
anchor4 = 'static int invK,invQ[505][12],nr[505];'
assert anchor4 in s4
s4 = s4.replace(anchor4, swapbath_fn + anchor4, 1)

# Call swapBath every 256 iters (offset by 128 from heatBath)
old_hb = '''  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }'''
new_hb = '''  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }else if(shortlist&&(iters%GRate==128)){
   if(!swapBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }'''
assert old_hb in s4
s4 = s4.replace(old_hb, new_hb, 1)

with open('research/experiments/v29/v29_s4.cpp', 'w') as f:
    f.write(s4)

print("Built v29_s2.cpp, v29_s3.cpp, v29_s4.cpp")

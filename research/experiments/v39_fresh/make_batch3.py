src = open('research/sources/former_names/solver_v38_original.cpp').read()

# --- c1_dual_cut: Fix chainStep cut selection (line 1594) to use dual regret res[x]+bid[y]-ev(x,y) ---
c1 = src
old_cut = ''' int g=-1;double low=1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  uint32_t e=junction[x][y];
  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);
  if(z<low)g=k,low=z;
 }'''
new_cut = ''' int g=-1;double high=-1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  uint32_t e=junction[x][y];
  double z=res[x]+bid[y]-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);
  if(z>high)g=k,high=z;
 }'''
assert old_cut in c1
c1 = c1.replace(old_cut, new_cut, 1)
open('research/experiments/v39_fresh/c1_dual_cut.cpp', 'w').write(c1)

# --- c2_deep_chain: layers = 11 (up to 13-step chains) ---
c2 = src.replace('layers=7;recovery=2.18;', 'layers=11;recovery=2.18;', 1)
assert c2 != src
open('research/experiments/v39_fresh/c2_deep_chain.cpp', 'w').write(c2)

# --- c3_speed_pure: 100% behavior-preserving hot-loop speedup ---
c3 = src
# 1. Fast s.rebuild using packed data0 + register accumulators
old_reb = ''' void rebuild(int a,int c){
  for(int k=a;k<=c;k++){
   pos[p[k]]=k;
   PO[k+1]=PO[k]+O[p[k]];
   PP[k+1]=PP[k]+PIN[p[k]];
  }
 }'''
new_reb = ''' void rebuild(int a,int c){
  ll o=PO[a],r=PP[a];
  for(int k=a;k<=c;k++){
   int v=p[k];auto&z=data0[v];pos[v]=k;
   PO[k+1]=o+=z.o;
   PP[k+1]=r+=z.p;
  }
 }'''
assert old_reb in c3
c3 = c3.replace(old_reb, new_reb, 1)
# Note: rebuild is called before data0 is filled? Check! data0 is filled at line 2871 BEFORE any State::init!
# Wait: check if rebuild is ever called before line 2871!
# Line 2870: propagateWindows(); Line 2871: for(int i=0;i<N;i++)data0[i]=...; State cur is line 2912! SAFE!

# 2. Eliminate FP divisions by passing curT to fan, heatBath, Pivot, and using curT in anneal
c3 = c3.replace('static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){',
                'static inline bool fan(const State&s,RNG&r,Move&m,double th,double price,double slack,double&carry){', 1)
c3 = c3.replace('double th=1/invT,best=0;', 'double best=0;', 1)
c3 = c3.replace('double invT=1.0/T0,adj=0.0;', 'double curT=T0,invT=1.0/T0,adj=0.0;\n extension=recovery*curT;', 1)
c3 = c3.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n  }\n  extension=recovery/invT;',
                '   curT=T0*pow(Tend/T0,frac)*exp(adj);invT=1.0/curT;\n   extension=recovery*curT;\n  }', 1)
c3 = c3.replace('if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;',
                'if(!fan(s,rng,m,curT,price,pressure*min(10,win.total),carry))continue;', 1)
c3 = c3.replace('double coin=carry>=0?carry:coins[rng.next()&4095]/invT;',
                'double coin=carry>=0?carry:coins[rng.next()&4095]*curT;', 1)
c3 = c3.replace('if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]/invT)<=0)continue;',
                'if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]*curT)<=0)continue;', 1)

# 3. chainStep: hoist scale/cScale, early budget reject, early-exit w.delta (keeping oldKey after w.delta!), no div on undo
old_cs_head = '''static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
 int old=w.before(m);
 oldKey[depth]={s.cost,s.Gi,s.Ei};'''
new_cs_head = '''static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
 int old=w.before(m);
 oldKey[depth]={s.cost,s.Gi,s.Ei};
 double savedG=s.G,savedE=s.E,savedInvQG=s.invQG;'''
assert old_cs_head in c3
c3 = c3.replace(old_cs_head, new_cs_head, 1)

old_cs_mid = '''   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
new_cs_mid = '''   if(s.cost+h.dC>B&&h.dC>0)continue;
   double rem=room+h.dGi*(.001*s.invQG)-.000002*h.dEi-h.dC*(price*INV_B);
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   auto rej=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rej);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
assert old_cs_mid in c3
c3 = c3.replace(old_cs_mid, new_cs_mid, 1)

# Avoid FP div on undo via turnUndo (same as turn without syncGE div)
old_turn_end = ' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();\n}'
new_turn_end = ''' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
}
static inline void turnRestore(State&s,WindowPenalty&w,const Move&m,int diff,double g0,double e0,double iq0){
 if(w.freeAll){
  applyBlock(s,m);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.G=g0;s.E=e0;s.invQG=iq0;return;
 }
 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];
 if(x<y){
  memcpy(t,p,sizeof(int)*x);memmove(p,p+x,sizeof(int)*y);memcpy(p+y,t,sizeof(int)*x);
 }else{
  memcpy(t,p+x,sizeof(int)*y);memmove(p+y,p,sizeof(int)*x);memcpy(p,t,sizeof(int)*y);
 }
 int was=w.total;w.total+=diff;
 ll o=s.PO[m.a],r=s.PP[m.a];
 for(int k=m.a;k<=m.c;k++){
  int v=s.p[k];auto&z=data0[v];s.pos[v]=k;
  s.PO[k+1]=o+=z.o;s.PP[k+1]=r+=z.p;
  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
  w.D[k]=b*max(0,max(l,h));
 }
 if(w.total){
  if(!was)fill(w.prefix+1,w.prefix+m.a+1,0);
  int start=w.prefix[m.a];
  for(int k=m.a;k<=m.c;k++)w.prefix[k+1]=start+=w.D[k];
  if(!was)fill(w.prefix+m.c+2,w.prefix+N+1,start);
  else if(diff)for(int k=m.c+2;k<=N;k++)w.prefix[k]+=diff;
 }
 s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.G=g0;s.E=e0;s.invQG=iq0;
}'''
assert old_turn_end in c3
c3 = c3.replace(old_turn_end, new_turn_end, 1)
c3 = c3.replace('turn(s,w,inv,-v);return false;', 'turnRestore(s,w,inv,-v,savedG,savedE,savedInvQG);return false;', 1)
open('research/experiments/v39_fresh/c3_speed_pure.cpp', 'w').write(c3)

# --- c4_cutoff90: Reclaim Band's idle tail -> cutoff = 0.90 ---
c4 = src.replace('double cutoff=.82;', 'double cutoff=.90;', 1)
assert c4 != src
open('research/experiments/v39_fresh/c4_cutoff90.cpp', 'w').write(c4)

# --- c5_braid_coal: Upgraded braid 4-opt with coalitions, BADA/active, scan=4, price ---
c5 = src
old_braid = '''static inline bool braid(const State&s,RNG&r,Move&m,int width,int bias){
 int u=r.range(N),x=s.pos[u]+1;
 if(!xc[u]||x>=N)return false;
 int y=s.pos[crossed[u][r.range(1+r.range(xc[u]))]];
 if(x>y)swap(x,y);
 if(!x||x+1>=y)return false;
 int a=0,b=0,c=0,d=0;
 double best=-1e99;
 for(int j=0;j<scan;j++){
  uint64_t w=r.next();int i=1+int(((w>>32)*width)>>32);
  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  int A=x-(w&16?i:0),C=y-(w&16?k:0),B=A+i,D=C+k;
  if(!A||A<0||B>=C||D>=N)continue;
  int f=w&16?crossVal(s,A,C):crossVal(s,B,D);
  ll cost=(s.PO[D]-s.PO[B])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B])*(s.PO[C]-s.PO[A]);
  double q=f-cost*edgeScale;
  if(q>best)best=q,a=A,b=B,c=C,d=D,m.dC=cost;
 }
 if(!a)return false;
 m.type=2;m.a=a;m.b=b;m.c=d-1;m.j=c;
 auto add=[&](int i,int j){
  int x=s.p[i-1],y=s.p[j-1],v=s.p[i],w=s.p[j];
  uint32_t l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);
  m.dGi+=int((t&131071)+(z&131071))-int((l&131071)+(h&131071));
  m.dEi+=int((t>>17)+(z>>17))-int((l>>17)+(h>>17));
 };
 add(a,c);add(b,d);return true;
}'''
new_braid = '''static inline bool braid(const State&s,RNG&r,Move&m,int width,int bias,double price){
 uint64_t rr=r.next();
 int u=r.range(N);
 if(int((rr>>56)&15)<activeP&&na)u=active[((rr>>16&65535)*na)>>16];
 else if(!(rr&3)&&BADN)u=BADA[((rr>>16&65535)*BADN)>>16];
 int x=s.pos[u]+1;
 if(!xc[u]||x>=N)return false;
 int y=s.pos[crossed[u][r.range(1+r.range(xc[u]))]];
 if(x>y)swap(x,y);
 if(!x||x+1>=y)return false;
 int a=-1,b=0,c=0,d=0;
 double best=-1e99,cScale=edgeScale*price;
 int cfX=coalFwd[s.p[x]],cbX=coalBwd[s.p[x-1]];
 int cfY=coalFwd[s.p[y]],cbY=coalBwd[s.p[y-1]];
 for(int j=0;j<4;j++){
  uint64_t w=r.next();
  bool back=(w&16)!=0;
  int i,k;
  if(j==0){i=back?cbX:cfX;k=back?cbY:cfY;}
  else{
   i=1+int(((w>>32)*width)>>32);
   k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  }
  int A=x-(back?i:0),C=y-(back?k:0),B=A+i,D=C+k;
  if(A<0||B>=C||D>N)continue;
  int f=back?(A?crossVal(s,A,C):merit[s.p[C-1]][s.p[0]]-merit[s.p[C-1]][s.p[C]]):
             (D<N?crossVal(s,B,D):merit[s.p[B-1]][s.p[N-1]]-merit[s.p[B-1]][s.p[B]]);
  ll cost=(s.PO[D]-s.PO[B])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B])*(s.PO[C]-s.PO[A]);
  double q=f-cost*cScale;
  if(q>best)best=q,a=A,b=B,c=C,d=D,m.dC=cost;
 }
 if(a<0)return false;
 m.type=2;m.a=a;m.b=b;m.c=d-1;m.j=c;
 auto add=[&](int i,int j){
  int px=s.at(i-1),py=s.at(j-1),v=s.at(i),w=s.at(j);
  uint32_t l=sr(px,v),h=sr(py,w),t=sr(px,w),z=sr(py,v);
  m.dGi+=int((t&131071)+(z&131071))-int((l&131071)+(h&131071));
  m.dEi+=int((t>>17)+(z>>17))-int((l>>17)+(h>>17));
 };
 add(a,c);add(b,d);return true;
}'''
assert old_braid in c5
c5 = c5.replace(old_braid, new_braid, 1)
c5 = c5.replace('braid(s,rng,m,width,bias)', 'braid(s,rng,m,width,bias,price)', 1)
open('research/experiments/v39_fresh/c5_braid_coal.cpp', 'w').write(c5)

# --- c6_stagnate_pulse: Single-trajectory adaptive reheat pulse when BEST stagnates ---
c6 = src
c6 = c6.replace('double nextMerge=.625;', 'double nextMerge=.625,lastBestF=-1e100,lastBestFrac=0.0;\n int pulses=0;', 1)
old_tick = '   double frac=(t-start)*invDur;fraction=frac;'
new_tick = '''   double frac=(t-start)*invDur;fraction=frac;
   if(mainPass&&shortlist){
    if(BEST_F>lastBestF+1e-7){lastBestF=BEST_F;lastBestFrac=frac;}
    else if(pulses<2&&frac>=0.58&&frac<=0.85&&frac-lastBestFrac>=0.095){
     adj=min(1.0,adj+0.55);ema=-1;lastBestFrac=frac;pulses++;
    }
   }'''
assert old_tick in c6
c6 = c6.replace(old_tick, new_tick, 1)
open('research/experiments/v39_fresh/c6_stagnate_pulse.cpp', 'w').write(c6)

print("Generated all 6 Batch 3 arms successfully.")

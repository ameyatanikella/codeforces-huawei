src = open('research/sources/former_names/solver_v38_original.cpp').read()

# Reusable MeetPivot struct (soft-window aware, decoupled O(L+R) left/right rotations meeting at cut h)
meet_pivot_struct = '''
// Long-range Meet-in-the-Middle Double-Rotation:
// Picks a candidate edge u -> v with pos[u] + 2 < pos[v], selects a meeting slot h
// between them (prioritizing weak junctions and low slot-cost prof[u][h-1]+prof[v][h]),
// and jointly optimizes left rotation [a, pos[u]+1, h) and right rotation [h, pos[v], c).
struct MeetPivot{
 int every=1024;
 double start=0.14;
 struct Opt{ll cost;double key;int cut,gain,risk,diff;};
 bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  int u=(BADN&&r.range(4)<3)?BADA[r.range(BADN)]:r.range(N);
  int cs=min(12,PREFN[u]);
  if(!cs)return false;
  int pu=s.pos[u];
  int v=-1,pv=-1;
  for(int tries=0;tries<4;++tries){
   int cand=PREF[24*u+r.range(1+r.range(cs))]&65535;
   int p=s.pos[cand];
   if(p>pu+2){v=cand;pv=p;break;}
  }
  if(v<0)return false;
  int hLo=max(pu+2,w.freeAll?pu+2:lo[v]-8);
  int hHi=min(pv-1,w.freeAll?pv-1:hi[u]+9);
  if(hLo>hHi)return false;
  double slope=s.invQG*.001;
  int h;
  if(hHi-hLo<=6){
   h=hLo+r.range(hHi-hLo+1);
  }else{
   // Sample 5 candidate meeting cuts and pick the best (weakest existing junction - cost profile)
   int bestH=hLo;double bestSc=1e99;
   for(int s0=0;s0<5;++s0){
    int ch=s0==0?(hLo+hHi)/2:(hLo+r.range(hHi-hLo+1));
    uint32_t e=junction[s.p[ch-1]][s.p[ch]];
    double sc=(e&524287)*slope-(e>>19)*2e-6;
    if(ch-1>=lowP[u]&&ch-1<=highP[u]&&ch>=lowP[v]&&ch<=highP[v])
     sc+=0.25*INV_B*(prof[u][ch-1]+prof[v][ch]);
    if(sc<bestSc){bestSc=sc;bestH=ch;}
   }
   h=bestH;
  }
  if(!w.freeAll&&(WindowPenalty::distance(u,h-1)>8||WindowPenalty::distance(v,h)>8))return false;
  int f=s.p[h-1],t=s.p[h];
  uint32_t base=junction[f][t],newE=junction[u][v];
  int cg=int(newE&524287)-int(base&524287),cr=int(newE>>19)-int(base>>19);
  double coin=coins[r.next()&4095]/invT;
  auto no=[](int){return false;};
  Opt L[10],R[10];int nL=0,nR=0;
  int lMax=min(7,pu+1),rMax=min(7,N-pv);
  int cB=min(pu+1,coalBwd[u]),cF=min(N-pv,coalFwd[v]);
  auto evalL=[&](int len){
   int a=pu+1-len;
   Move m;m.type=0;m.a=a;m.b=pu+1;m.c=h-1;
   if(!precedenceBlock(s,m))return false;
   int diff=w.delta(s,m,w.before(m),no);
   if(diff==w.forbidden)return true;
   int p=a?s.p[a-1]:N;
   uint32_t oldJ=junction[p][s.p[a]]+junction[u][s.p[pu+1]];
   uint32_t newJ=junction[p][s.p[pu+1]]+junction[f][s.p[a]];
   int g=int(newJ&524287)-int(oldJ&524287),rk=int(newJ>>19)-int(oldJ>>19);
   ll dc=(s.PO[h]-s.PO[pu+1])*(s.PP[pu+1]-s.PP[a])-(s.PP[h]-s.PP[pu+1])*(s.PO[pu+1]-s.PO[a]);
   L[nL++]={dc,g*slope-rk*2e-6-double(dc)*price*INV_B-diff*pressure,a,g,rk,diff};
   return true;
  };
  for(int len=1;len<=lMax;++len)if(!evalL(len))break;
  if(cB>lMax&&nL<9)evalL(cB);
  if(!nL)return false;
  auto evalR=[&](int len){
   int c=pv+len;
   Move m;m.type=0;m.a=h;m.b=pv;m.c=c-1;
   if(!precedenceBlock(s,m))return false;
   int diff=w.delta(s,m,w.before(m),no);
   if(diff==w.forbidden)return true;
   int d=c<N?s.p[c]:N;
   uint32_t oldJ=junction[s.p[pv-1]][v]+junction[s.p[c-1]][d];
   uint32_t newJ=junction[s.p[c-1]][t]+junction[s.p[pv-1]][d];
   int g=int(newJ&524287)-int(oldJ&524287),rk=int(newJ>>19)-int(oldJ>>19);
   ll dc=(s.PO[c]-s.PO[pv])*(s.PP[pv]-s.PP[h])-(s.PP[c]-s.PP[pv])*(s.PO[pv]-s.PO[h]);
   R[nR++]={dc,g*slope-rk*2e-6-double(dc)*price*INV_B-diff*pressure,c,g,rk,diff};
   return true;
  };
  for(int len=1;len<=rMax;++len)if(!evalR(len))break;
  if(cF>rMax&&nR<9)evalR(cF);
  if(!nR)return false;
  double best=0.0;int bi=-1,bj=-1;
  for(int i=0;i<nL;++i)for(int j=0;j<nR;++j){
   Move m;m.dGi=cg+L[i].gain+R[j].gain;m.dEi=cr+L[i].risk+R[j].risk;m.dC=L[i].cost+R[j].cost;
   int diff=L[i].diff+R[j].diff;
   double val=deltaF(s,m,1,price)-pressure*diff+coin;
   if(val>best){best=val;bi=i;bj=j;}
  }
  if(bi<0)return false;
  Pivot::Pick pk;
  pk.m.a=L[bi].cut;pk.m.b=pu+1;pk.m.j=pv;pk.m.c=R[bj].cut-1;
  pk.m.dGi=cg+L[bi].gain+R[bj].gain;pk.m.dEi=cr+L[bi].risk+R[bj].risk;pk.m.dC=L[bi].cost+R[bj].cost;
  pk.mid=h;pk.diff=L[bi].diff+R[bj].diff;
  Pivot::apply(s,w,pk);
  if(!w.total)offerBest(s);
  return true;
 }
};
'''

def add_meet_pivot(code):
    res = code.replace('static void anneal(', meet_pivot_struct + '\nstatic void anneal(', 1)
    old = ' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);'
    new = ' static Pivot dual;static MeetPivot meetP;RNG pivotRng(rng.s^0xabb195c18ULL);'
    assert old in res
    res = res.replace(old, new, 1)
    old_call = '''   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))
       &&dual.drive(s,win,pivotRng,invT,price,pressure))++accepted;'''
    new_call = '''   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))
       &&dual.drive(s,win,pivotRng,invT,price,pressure))++accepted;
   if(soft&&frac>=meetP.start&&frac<.982&&(iters&(meetP.every-1))==(meetP.every>>1)
       &&meetP.drive(s,win,pivotRng,invT,price,pressure))++accepted;'''
    assert old_call in res
    return res.replace(old_call, new_call, 1)

# Load g1 and g3 from batch6
g1 = open('research/experiments/v39_fresh/g1_tre16k_fast.cpp').read()
g3 = open('research/experiments/v39_fresh/g3_tre24k_alt.cpp').read()

h1 = g1
h2 = add_meet_pivot(src)
h3 = add_meet_pivot(g1)
h4 = add_meet_pivot(g3)

# h5: h3 + thermal wave at 0.68 + curT FP-div elimination
h5 = h3
h5 = h5.replace('double nextMerge=.625;', 'double nextMerge=.625;\n bool didWave=false;', 1)
h5 = h5.replace('   double frac=(t-start)*invDur;fraction=frac;',
'''   double frac=(t-start)*invDur;fraction=frac;
   if(mainPass&&shortlist&&!didWave&&frac>=0.68){
    didWave=true;
    if(!BEST.p.empty())net.saveElite(BEST);
    adj=min(1.1,adj+0.55);ema=-1;
    recent.count=recent.slot=0;fill_n(coalFwd,N,1);fill_n(coalBwd,N,1);
   }''', 1)
h5 = h5.replace('static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){',
                'static inline bool fan(const State&s,RNG&r,Move&m,double th,double price,double slack,double&carry){', 1)
h5 = h5.replace('double th=1/invT,best=0;', 'double best=0;', 1)
h5 = h5.replace('double invT=1.0/T0,adj=0.0;', 'double curT=T0,invT=1.0/T0,adj=0.0;\n extension=recovery*curT;', 1)
h5 = h5.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n  }\n  extension=recovery/invT;',
                '   curT=T0*pow(Tend/T0,frac)*exp(adj);invT=1.0/curT;\n   extension=recovery*curT;\n  }', 1)
h5 = h5.replace('if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;',
                'if(!fan(s,rng,m,curT,price,pressure*min(10,win.total),carry))continue;', 1)
h5 = h5.replace('double coin=carry>=0?carry:coins[rng.next()&4095]/invT;',
                'double coin=carry>=0?carry:coins[rng.next()&4095]*curT;', 1)
h5 = h5.replace('if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]/invT)<=0)continue;',
                'if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]*curT)<=0)continue;', 1)

open('research/experiments/v39_fresh/h1_tre16k_fast.cpp', 'w').write(h1)
open('research/experiments/v39_fresh/h2_meet_pivot.cpp', 'w').write(h2)
open('research/experiments/v39_fresh/h3_tre16k_meet.cpp', 'w').write(h3)
open('research/experiments/v39_fresh/h4_tre24k_alt_meet.cpp', 'w').write(h4)
open('research/experiments/v39_fresh/h5_tre16k_meet_wave.cpp', 'w').write(h5)
print("Generated Batch 7 arms h1..h5.")

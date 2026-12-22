src = open('research/sources/former_names/solver_v38_original.cpp').read()

# Helper: clean edgePrices reset (res=0, bid=0, depth=8 equivalent to 2x4 passes)
def add_clean_ep(code):
    old = 'static void makeCandidates(){'
    new = '''static void edgePricesClean(double t){
 fill_n(res,N,0.0);fill_n(bid,N,0.0);
 edgePrices(t);edgePrices(t);
}
static void makeCandidates(){'''
    assert old in code
    return code.replace(old, new, 1)

# --- b1a_toll_only: ONLY toll = 0.48 ---
b1a = src.replace('toll=.15;slotPrices();edgePrices(1.0/QG_EST);', 'toll=.48;slotPrices();edgePrices(1.0/QG_EST);', 1)
assert b1a != src
open('research/experiments/v39_fresh/b1a_toll_only.cpp', 'w').write(b1a)

# --- b1b_refresh_clean: ONLY clean dual+cand refresh at frac>=0.15 (toll=0.15) ---
b1b = add_clean_ep(src)
old_ep = ' if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));'
new_ep = ''' double pricedQG=max(1.0,Qsum+s.G),nextRefFrac=0.15;
 int refCnt=0;
 if(heat>.5&&N>=50)edgePrices(1.0/pricedQG);'''
assert old_ep in b1b
b1b = b1b.replace(old_ep, new_ep, 1)

old_hook = '   if(mainPass&&shortlist)net.save(s,frac);'
new_hook = '''   if(mainPass&&shortlist)net.save(s,frac);
   if(mainPass&&shortlist&&refCnt<2&&frac>=nextRefFrac&&frac<.70){
    double curQG=max(1.0,Qsum+s.G);
    if(abs(curQG-pricedQG)>0.04*pricedQG){
     pricedQG=curQG;nextRefFrac=frac+0.25;refCnt++;
     edgePricesClean(1.0/curQG);
     makeCandidates();
     if(invK)prepareIncoming();
     double qq=1.0/curQG;edgeScale=29000/(qq*100+.002);
     for(int ii=0;ii<N;++ii)for(int jj=0;jj<N;++jj)merit[ii][jj]=int(edgeScale*(qq*sv(ii,jj)-.002*rv(ii,jj)));
     edgeScale*=INV_B;
     for(int ii=0;ii<N;++ii){rerank(s,ii);pairCuts(s,ii);fillQ(ii,shortlist);}
     for(int aa=0;aa<N;++aa){
      BESTV[aa]=-1e9;
      for(int cc:preferred[aa])BESTV[aa]=max(BESTV[aa],sv(aa,cc)*s.invQG-0.002*rv(aa,cc)-gammaX*bid[cc]);
     }
    }
   }'''
assert old_hook in b1b
b1b = b1b.replace(old_hook, new_hook, 1)
b1b = b1b.replace('    static Band w;\n    w.apply(cur,rng,TL*.98);',
                  '    edgePricesClean(cur.invQG);makeCandidates();\n    static Band w;\n    w.apply(cur,rng,TL*.98);', 1)
open('research/experiments/v39_fresh/b1b_refresh_clean.cpp', 'w').write(b1b)

# --- b1_toll_dual: toll = 0.48 + clean dual refresh ---
b1 = b1b.replace('toll=.15;slotPrices();edgePrices(1.0/QG_EST);', 'toll=.48;slotPrices();edgePrices(1.0/QG_EST);', 1)
open('research/experiments/v39_fresh/b1_toll_dual.cpp', 'w').write(b1)

# --- b2_mid_band: Interleaved Mid-Anneal Band + Trellis + cutoff 0.88 ---
# Need Band declared before anneal (or forward-declared / moved above anneal)
b2 = src
band_start = b2.index('// A beam over arbitrary ordered prefixes')
band_end = b2.index('static void polish(State&s,double deadline){')
band_code = b2[band_start:band_end]
b2_no_band = b2[:band_start] + b2[band_end:]
# Put Band right before static void anneal(
ann_idx = b2_no_band.index('static void anneal(')
b2 = b2_no_band[:ann_idx] + band_code + '\nstatic Band midBand;\n' + b2_no_band[ann_idx:]
# Expand Trellis M by 64 for elite saves
b2 = b2.replace('static constexpr int M=3841,H=8192,K=12288,J=4096;', 'static constexpr int M=3968,H=8192,K=12288,J=4096;', 1)
b2 = b2.replace('void save(const State&s,double frac){\n  if(frac<next||n>=size||n>=M-1)return;\n  copy_n(s.p.data(),N,p[n++]);\n  next+=(.985-start)/size;\n }',
'''void save(const State&s,double frac){
  if(frac<next||n>=size||n>=M-65)return;
  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;
 }
 void saveElite(const State&s){
  if(n<M-1)copy_n(s.p.data(),N,p[n++]);
 }''', 1)
old_mtre = '''    net.solve(b,deadline,max(0,net.n-960));
    // Keep any better legal answer. Only restart from it if it
    // also beats the current walk under the current search prices.'''
new_mtre = '''    net.solve(b,deadline,max(0,net.n-960));
    if(!BEST.p.empty()){
     State bb=BEST;
     double bf0=BEST_F;
     double bstop=min(deadline,elapsed()+0.025);
     for(int bs=0;bs<4&&elapsed()<bstop;++bs){
      auto [bl,br]=midBand.select(bb,rng);
      midBand.scan(bb,rng,bl,br,bs&1,bstop);
     }
     if(BEST_F>bf0+1e-12)net.saveElite(BEST);
    }
    // Keep any better legal answer. Only restart from it if it
    // also beats the current walk under the current search prices.'''
assert old_mtre in b2
b2 = b2.replace(old_mtre, new_mtre, 1)
b2 = b2.replace('double cutoff=.82;', 'double cutoff=.88;', 1)
open('research/experiments/v39_fresh/b2_mid_band.cpp', 'w').write(b2)

# --- b3_band_lns: Upgraded Band (exact budget dC + cost-aware select/prepare + LNS Basin Hopping + post-Band Trellis) ---
b3 = src
b3 = b3.replace('static constexpr int M=3841,H=8192,K=12288,J=4096;', 'static constexpr int M=4096,H=8192,K=12288,J=4096;', 1)
b3 = b3.replace('if(frac<next||n>=size||n>=M-1)return;', 'if(frac<next||n>=size||n>=M-256)return;', 1)
b3 = b3.replace('void save(const State&s,double frac){', 'void saveElite(const State&s){if(n<M-1)copy_n(s.p.data(),N,p[n++]);}\n void save(const State&s,double frac){', 1)

# Add dC to Band::Line and Ed
b3 = b3.replace('struct Line{\n  Mask rem,due;int tm,last;unsigned hash;double value;\n };',
                'struct Line{\n  Mask rem,due;int tm,last;unsigned hash;double value;ll dC;\n };', 1)
b3 = b3.replace('struct Ed{double raw,f;unsigned code;int src;short job;};',
                'struct Ed{double raw,f;unsigned code;int src;short job;ll dC;};', 1)
b3 = b3.replace('x[0]={prefix(m),prefix(m),0,m,0,0};', 'x[0]={prefix(m),prefix(m),0,m,0,0,0};', 1)

# Cost-aware cash[i] in Band::select (alternating cost weight)
old_cash = '   double ev=sv(a,b)*s.invQG-.002*rv(a,b);\n   cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);'
new_cash = '''   double ev=sv(a,b)*s.invQG-.002*rv(a,b);
   double invC=max(0.0,double(O[a]*PIN[b]-O[b]*PIN[a])*INV_B)/unit;
   cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b)-0.45*invC;'''
assert old_cash in b3
b3 = b3.replace(old_cash, new_cash, 1)

# Cost-aware d.pref in Band::prepare
old_z = '    double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));'
new_z = '''    double csave=0.0;
    if(j>k){ll dc=(pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p;csave=-0.35*double(dc)*INV_B;}
    double z=delta+csave-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));'''
assert old_z in b3
b3 = b3.replace(old_z, new_z, 1)

# Exact budget check & near-best tracking in Band::scan
old_scan_sig = ' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){'
new_scan_sig = ' bool scan(State&s,RNG&rng,int l,int r,bool rev,double stop,double acceptTol=0.0){'
assert old_scan_sig in b3
b3 = b3.replace(old_scan_sig, new_scan_sig, 1)

old_high = '  int n=1,best=-1,ix=0;double high=1.e-12,low=-1.;int owner=0,id0=-1;'
new_high = '  int n=1,best=-1,ix=0;double high=acceptTol>0?-acceptTol:1.e-12,low=-1.;int owner=0,id0=-1;'
assert old_high in b3
b3 = b3.replace(old_high, new_high, 1)

old_ret = '''     double d=t.value+value[v][i]-C*inv;
     Mask tail=a;tail.del(i);
     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }'''
new_ret = '''     ll ndC=t.dC+C;
     double d=t.value+value[v][i]-C*inv;
     Mask tail=a;tail.del(i);
     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      bool changed=(i!=k)||(t.hash!=0);
      if(s.cost+ndC<=B&&cost>high&&(acceptTol==0||changed))high=cost,best=k,owner=j,id0=i;
     }'''
assert old_ret in b3
b3 = b3.replace(old_ret, new_ret, 1)

b3 = b3.replace('pool[e]={d,fit,h,j,(short)i};', 'pool[e]={d,fit,h,j,(short)i,ndC};', 1)
b3 = b3.replace('t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;',
                't.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;t.dC=c.dC;', 1)

old_end = '''   if(!validOrder(p))return;
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);
  }
 }
 void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
  }
 }'''
new_end = '''   if(!validOrder(p))return false;
   if(fullCost(p)<=B){
    double nf=scoreF(p);
    if(nf>s.F()+1.e-12){s.init(p);offerBest(s);return true;}
    if(acceptTol>0&&p!=s.p&&nf>BEST_F-acceptTol*unit){
     s.init(p);offerBest(s);return true;
    }
   }
  }
  return false;
 }
 void apply(State&s,RNG&rng,double stop){
  int stall=0,hopStep=0,scans=0;
  int origW=width,origCap=cap,origDeg=degree;
  while(elapsed()<stop){
   ++scans;
   bool wideMode=(scans&3)==3;
   width=wideMode?440:origW;cap=wideMode?8:origCap;degree=wideMode?20:origDeg;
   auto [l,r]=select(s,rng);
   double f0=BEST_F;
   if(stall>=10&&hopStep==0){
    // Basin hop: accept a slight-loss non-trivial rearrangement to explore nearby basin
    if(scan(s,rng,l,r,rng.range(2),stop,1.8)){
     net.saveElite(s);
     hopStep=3;stall=0;
    }else stall++;
   }else{
    scan(s,rng,l,r,rng.range(2),stop,0.0);
    if(BEST_F>f0+1e-12){net.saveElite(BEST);stall=0;hopStep=0;}
    else{
     if(hopStep>0){
      --hopStep;
      if(hopStep==0){
       net.saveElite(s);
       s=BEST;
       if(elapsed()<stop-0.02)net.solve(s,min(stop,elapsed()+0.018),max(0,net.n-1200));
      }
     }else stall++;
    }
   }
  }
  width=origW;cap=origCap;degree=origDeg;
 }'''
assert old_end in b3
b3 = b3.replace(old_end, new_end, 1)
open('research/experiments/v39_fresh/b3_band_lns.cpp', 'w').write(b3)

# --- b4_cand32: Expanded candidate list 24 -> 32 + toll 0.48 ---
b4 = src
b4 = b4.replace('toll=.15;slotPrices();edgePrices(1.0/QG_EST);', 'toll=.48;slotPrices();edgePrices(1.0/QG_EST);', 1)
b4 = b4.replace('int count=min(24,int(row.size()));', 'int count=min(32,int(row.size()));', 1)
b4 = b4.replace('PREF.assign((size_t)N*24,0);', 'PREF.assign((size_t)N*32,0);', 1)
b4 = b4.replace('PREF.begin()+(size_t)a*24', 'PREF.begin()+(size_t)a*32', 1)
b4 = b4.replace('min(shortlist?shortlist:24u,(uint32_t)PREFN[px])', 'min(shortlist?shortlist:32u,(uint32_t)PREFN[px])', 1)
b4 = b4.replace('PREF[(size_t)px*24+', 'PREF[(size_t)px*32+', 1)
b4 = b4.replace('PREF[24*u+', 'PREF[32*u+')
b4 = b4.replace('PREF[u*24+', 'PREF[u*32+')
b4 = b4.replace('PREF.data()+24*u', 'PREF.data()+32*u', 1)
b4 = b4.replace('double key[24],scale=', 'double key[32],scale=', 1)
b4 = b4.replace('slotsQ[25][32]', 'slotsQ[33][32]', 1)
b4 = b4.replace('for(int k=1;k<=24;++k)', 'for(int k=1;k<=32;++k)', 1)
open('research/experiments/v39_fresh/b4_cand32.cpp', 'w').write(b4)

print("Generated all 6 Batch 2 arms successfully.")

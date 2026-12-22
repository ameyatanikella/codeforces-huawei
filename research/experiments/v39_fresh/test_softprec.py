import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Add Soft Precedence globals & helpers right after `static double INV_B=1.0;`
sp_globals = """static int SP_CAP = 6;        // max allowed violated prec arcs (0 = disabled)
static double SP_P0 = 0.25;   // initial prec pressure in units of scale
static double SP_P1 = 4.0;    // final prec pressure in units of scale
static double SP_STOP = 0.90; // frac at which SP_CAP ramps down to 0
static int SP_CHAIN = 0;      // allow soft prec in rescue/chainStep?

struct PrecPenalty {
 bool active = false;
 int total = 0;
 int countAll(const State& s) const {
  int c = 0;
  for (int u = 0; u < N; ++u) {
   int pu = s.pos[u];
   for (int v : succ[u]) if (pu > s.pos[v]) ++c;
  }
  return c;
 }
 inline int deltaBlock(const State& s, const Move& m, int maxAdd) const {
  int a = m.a, b = m.b, c = m.c;
  int d = 0;
  if (b - a <= c - b + 1) {
   for (int k = a; k < b; ++k) {
    int u = s.p[k];
    for (int v : succ[u]) { int pv = s.pos[v]; if (pv >= b && pv <= c) ++d; }
    if (total) for (int v : pred[u]) { int pv = s.pos[v]; if (pv >= b && pv <= c) --d; }
   }
  } else {
   for (int k = b; k <= c; ++k) {
    int u = s.p[k];
    for (int v : pred[u]) { int pv = s.pos[v]; if (pv >= a && pv < b) ++d; }
    if (total) for (int v : succ[u]) { int pv = s.pos[v]; if (pv >= a && pv < b) --d; }
   }
  }
  return d;
 }
 inline int deltaSwap(const State& s, const Move& m) const {
  int a = m.a, c = m.c, u = s.p[a], v = s.p[c], d = 0;
  for (int w : succ[u]) { int pw = s.pos[w]; if (pw > a && pw <= c) ++d; }
  if (total) for (int w : pred[u]) { int pw = s.pos[w]; if (pw > a && pw <= c) --d; }
  for (int w : pred[v]) { int pw = s.pos[w]; if (pw > a && pw < c) ++d; }
  if (total) for (int w : succ[v]) { int pw = s.pos[w]; if (pw > a && pw < c) --d; }
  return d;
 }
 inline int deltaFour(const State& s, const Move& m) const {
  int a = m.a, b = m.b, c = m.j, d_end = m.c + 1, d = 0;
  for (int k = a; k < b; ++k) {
   int u = s.p[k];
   for (int v : succ[u]) { int pv = s.pos[v]; if (pv >= b && pv < d_end) ++d; }
   if (total) for (int v : pred[u]) { int pv = s.pos[v]; if (pv >= b && pv < d_end) --d; }
  }
  for (int k = c; k < d_end; ++k) {
   int u = s.p[k];
   for (int v : pred[u]) { int pv = s.pos[v]; if (pv >= b && pv < c) ++d; }
   if (total) for (int v : succ[u]) { int pv = s.pos[v]; if (pv >= b && pv < c) --d; }
  }
  return d;
 }
 inline int delta(const State& s, const Move& m) const {
  if (m.type == 0) return deltaBlock(s, m, 999);
  if (m.type == 1) return deltaSwap(s, m);
  return deltaFour(s, m);
 }
};
"""
assert "static void offerBest(" in src
src = src.replace("static void offerBest(", sp_globals + "\nstatic void offerBest(", 1)

# Init env vars in main
init_sp = """const double TL=atof(envs("ROUTE_TL","4.75"));
 SP_CAP = atoi(envs("SP_CAP", "6"));
 SP_P0 = atof(envs("SP_P0", "0.25"));
 SP_P1 = atof(envs("SP_P1", "4.0"));
 SP_STOP = atof(envs("SP_STOP", "0.90"));
 SP_CHAIN = atoi(envs("SP_CHAIN", "0"));
"""
assert 'const double TL=atof(envs("ROUTE_TL","4.75"));' in src
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_sp, 1)

# Wire PrecPenalty into anneal!
# 1. Declare prec right after `WindowPenalty win;`
assert "WindowPenalty win;" in src
src = src.replace("WindowPenalty win;", "WindowPenalty win;\n PrecPenalty prec;\n double precPressure = 0.0;\n int precCap = 0;\n double precCtrl = 1.0;\n int precFeasSamples = 0;", 1)

# 2. Initialize prec.active right after `bool soft=mainPass&&shortlist&&s.cost<=B;`
old_soft_init = """ bool soft=mainPass&&shortlist&&s.cost<=B;
 if(soft){
  fill_n(win.multiplier,N,4);
  win.init(s);
  win.freeAll=true;
  for(int u=0;u<N;u++)if(lo[u]||hi[u]!=N-1)win.freeAll=false;
 }"""
new_soft_init = old_soft_init + """
 if(soft && arcs > 0 && SP_CAP > 0){
  prec.active = true;
  prec.total = 0;
  precCap = SP_CAP;
 }"""
assert old_soft_init in src
src = src.replace(old_soft_init, new_soft_init, 1)

# 3. Update closeWindows to also close prec!
old_cw = """ auto closeWindows=[&](){
  soft=false;
  if(!win.total)return;
  auto p=repairToward(s.p);
  if(validOrder(p)&&fullCost(p)<=B)s.init(p);
  else s=BEST;
  win.total=0;
  offerBest(s);
 }"""
new_cw = """ auto closeWindows=[&](){
  soft=false;
  prec.active=false;
  if(!win.total && !prec.total)return;
  auto p=repairToward(s.p);
  if(validOrder(p)&&fullCost(p)<=B)s.init(p);
  else s=BEST;
  win.total=0;
  prec.total=0;
  offerBest(s);
 }"""
assert old_cw in src
src = src.replace(old_cw, new_cw, 1)

# 4. Pivot: guard offerBest inside Pivot? Pivot calls offerBest(s) if !w.total! We must ONLY call Pivot when !prec.total!
old_piv = "if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))"
new_piv = "if(soft&&!prec.total&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))"
assert old_piv in src
src = src.replace(old_piv, new_piv, 1)

# 5. Trellis save: only save when !prec.total! And Trellis merge replacement: reset prec.total=0!
assert "if(mainPass&&shortlist)net.save(s,frac);" in src
src = src.replace("if(mainPass&&shortlist)net.save(s,frac);", "if(mainPass&&shortlist&&!prec.total)net.save(s,frac);", 1)
old_tm = """    if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B){
     s=BEST;
     if(soft){
      // The incumbent is legal. No prefix charge survives this replacement.
      win.total=0;
      win.init(s);
     }
    }"""
new_tm = """    if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total+precPressure*prec.total>(price-1)*(BEST.cost-s.cost)*INV_B){
     s=BEST;
     if(soft){
      win.total=0;
      win.init(s);
      prec.total=0;
     }
    }"""
assert old_tm in src
src = src.replace(old_tm, new_tm, 1)

# 6. Update precPressure & precCap inside soft update block
old_soft_upd = """     pressure=scale*.075*.25*control*pow(2.0/.075,u*u);
    }"""
new_soft_upd = """     pressure=scale*.075*.25*control*pow(2.0/.075,u*u);
     if(prec.active){
      if(iters && (iters&65535)==0) prec.total = prec.countAll(s);
      if(iters && !prec.total) ++precFeasSamples;
      if(iters && (iters&8191)==0){
       precCtrl = clamp(precCtrl * exp(.10 * (0.20 - precFeasSamples/32.0)), 0.1, 8.0);
       precFeasSamples = 0;
      }
      double up = min(1.0, frac / SP_STOP);
      precPressure = scale * SP_P0 * precCtrl * pow(SP_P1 / max(1e-6, SP_P0), up * up);
      if(frac >= SP_STOP){
       precCap = 0;
       if(prec.total > 0){
        auto p = repairToward(s.p);
        if(validOrder(p) && fullCost(p) <= B){ s.init(p); win.total = 0; win.init(s); prec.total = 0; offerBest(s); }
        else if(!BEST.p.empty()){ s = BEST; win.total = 0; win.init(s); prec.total = 0; }
       }
      } else {
       precCap = max(1, (int)ceil(SP_CAP * (1.0 - 0.8 * up)));
      }
     }
    }"""
assert old_soft_upd in src
src = src.replace(old_soft_upd, new_soft_upd, 1)

# 7. Soft precedence acceptance & rescue & offerBest!
old_acc_block = """    if(d+grant>bump&&precedenceBlock(s,m)){
     prevDepth=fraction>=origin?layers:0;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++accepted;if(!win.total)offerBest(s);
     }
    }
   };
   if(d+coin+pressure*old<=0){rescue(0);continue;}
   auto reject=[&](int x){
    return d+coin<=pressure*x;
   }
   ;
   int diff=win.delta(s,m,old,reject);
   if(diff==WindowPenalty::forbidden||reject(diff))continue;
   if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){
    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){
     accepted++;if(!win.total)offerBest(s);
    }
    continue;
   }
   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}
  }
  else{
   if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]/invT)<=0)continue;
   if(!feasibleMove(s,m))continue;
   applyMove(s,m);
  }

  accepted++;
  if(!win.total&&(d>0||soft||price!=1.0)&&s.cost<=B)offerBest(s);"""

new_acc_block = """    if(d+grant>bump&&!prec.total&&precedenceBlock(s,m)){
     prevDepth=fraction>=origin?layers:0;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++accepted;if(!win.total&&!prec.total)offerBest(s);
     }
    }
   };
   double precBonus = prec.active ? precPressure * prec.total : 0.0;
   if(d+coin+pressure*old+precBonus<=0){rescue(0);continue;}
   auto reject=[&](int x){
    return d+coin+precBonus<=pressure*x;
   }
   ;
   int diff=win.delta(s,m,old,reject);
   if(diff==WindowPenalty::forbidden||reject(diff))continue;
   int dp = 0;
   if(!prec.active){
    if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){
     if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){
      accepted++;if(!win.total)offerBest(s);
     }
     continue;
    }
   } else {
    dp = prec.delta(s, m);
    if(prec.total + dp > precCap || d + coin <= pressure * diff + precPressure * dp){
     if(!m.type && !prec.total && dp > 0 && int(rng.s>>50&15)<liftR && lift(s,m,win,coin,price,pressure,rng)){
      accepted++;if(!win.total)offerBest(s);
     }
     continue;
    }
   }
   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}
   if(prec.active) prec.total += dp;
  }
  else{
   if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]/invT)<=0)continue;
   if(!feasibleMove(s,m))continue;
   applyMove(s,m);
  }

  accepted++;
  if(!win.total&&!prec.total&&(d>0||soft||price!=1.0)&&s.cost<=B)offerBest(s);"""
assert old_acc_block in src
src = src.replace(old_acc_block, new_acc_block, 1)

open("research/experiments/v39_fresh/solver_softprec.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_softprec.cpp", "-o", "research/experiments/v39_fresh/solver_softprec"])
print("Compiled solver_softprec OK!")

import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

sp_code = """
static int SP_CAP = 3;        // max violated prec arcs (0 = disabled)
static double SP_P0 = 0.50;   // initial prec pressure in units of scale
static double SP_P1 = 8.0;    // final prec pressure in units of scale
static double SP_STOP = 0.78; // frac at which prec closes smoothly to 0
static double SP_FTARGET = 0.45; // target fraction of samples with prec.total == 0
static int SP_MINM = 0;       // min arcs to enable (e.g., 0 or N)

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
 inline int deltaBlock(const State& s, const Move& m) const {
  int a = m.a, b = m.b, c = m.c, d = 0;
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
  if (m.type == 0) return deltaBlock(s, m);
  if (m.type == 1) return deltaSwap(s, m);
  return deltaFour(s, m);
 }
};
"""
assert "static void offerBest(" in src
src = src.replace("static void offerBest(", sp_code + "\nstatic void offerBest(", 1)

# Init env vars in main
init_sp = """const double TL=atof(envs("ROUTE_TL","4.75"));
 SP_CAP = atoi(envs("SP_CAP", "3"));
 SP_P0 = atof(envs("SP_P0", "0.50"));
 SP_P1 = atof(envs("SP_P1", "8.0"));
 SP_STOP = atof(envs("SP_STOP", "0.78"));
 SP_FTARGET = atof(envs("SP_FTARGET", "0.45"));
 SP_MINM = atoi(envs("SP_MINM", "0"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_sp, 1)

# Guard offerBest inside Pivot::drive so Pivot can run even when prec.total > 0 without offering invalid state!
# We'll pass a bool allowOffer to Pivot::drive!
old_pdrive = """  apply(s,w,a);if(!w.total)offerBest(s);
  return true;"""
new_pdrive = """  apply(s,w,a);if(!w.total&&allowOffer)offerBest(s);
  return true;"""
assert old_pdrive in src
src = src.replace("bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){",
                  "bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,bool allowOffer=true){", 1)
src = src.replace(old_pdrive, new_pdrive, 1)

# Wire PrecPenalty into anneal
src = src.replace("WindowPenalty win;",
                  "WindowPenalty win;\n PrecPenalty prec;\n double precPressure = 0.0;\n int precCap = 0;\n double precCtrl = 1.0;\n int precFeasSamples = 0;", 1)

old_soft_init = """ bool soft=mainPass&&shortlist&&s.cost<=B;
 if(soft){
  fill_n(win.multiplier,N,4);
  win.init(s);
  win.freeAll=true;
  for(int u=0;u<N;u++)if(lo[u]||hi[u]!=N-1)win.freeAll=false;
 }"""
new_soft_init = old_soft_init + """
 if(soft && arcs > SP_MINM && SP_CAP > 0){
  prec.active = true;
  prec.total = 0;
  precCap = SP_CAP;
 }"""
assert old_soft_init in src
src = src.replace(old_soft_init, new_soft_init, 1)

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

# Pivot: allow even when prec.total > 0, and if it succeeds and prec.total > 0, recount prec.total (since Pivot preserves or fixes prec)!
old_piv_call = '   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))\n       &&dual.drive(s,win,pivotRng,invT,price,pressure))++accepted;'
new_piv_call = """    if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))
        &&dual.drive(s,win,pivotRng,invT,price,pressure,!prec.total)){
        ++accepted;
        if(prec.total){ prec.total = prec.countAll(s); if(!win.total&&!prec.total)offerBest(s); }
    }"""
assert old_piv_call in src
src = src.replace(old_piv_call, new_piv_call, 1)

# Trellis save only when !prec.total, and Trellis merge resets prec.total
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

# Adaptive precPressure & smooth closing before SP_STOP
old_soft_upd = """     pressure=scale*.075*.25*control*pow(2.0/.075,u*u);
    }"""
new_soft_upd = """     pressure=scale*.075*.25*control*pow(2.0/.075,u*u);
     if(prec.active){
      if(iters && !prec.total) ++precFeasSamples;
      if(iters && (iters&8191)==0){
       precCtrl = clamp(precCtrl * exp(.15 * (SP_FTARGET - precFeasSamples/32.0)), 0.15, 16.0);
       precFeasSamples = 0;
      }
      double up = min(1.0, frac / SP_STOP);
      precPressure = scale * SP_P0 * precCtrl * pow(SP_P1 / max(1e-6, SP_P0), up * up);
      if(frac >= SP_STOP){
       precCap = 0;
       if(prec.total == 0){
        prec.active = false;
       } else if(frac >= SP_STOP + 0.06){
        // Force clean close if still nonzero 6% after SP_STOP
        auto p = repairToward(s.p);
        if(validOrder(p) && fullCost(p) <= B){ s.init(p); win.total = 0; win.init(s); prec.total = 0; offerBest(s); }
        else if(!BEST.p.empty()){ s = BEST; win.total = 0; win.init(s); prec.total = 0; }
        prec.active = false;
       }
      } else {
       precCap = max(1, (int)ceil(SP_CAP * (1.0 - 0.7 * up)));
      }
     }
    }"""
assert old_soft_upd in src
src = src.replace(old_soft_upd, new_soft_upd, 1)

# Acceptance + rescue (FIXED: rescue & chainStep run EVEN when prec.total > 0!!)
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

new_acc_block = """    if(d+grant>bump&&precedenceBlock(s,m)){
     prevDepth=fraction>=origin?layers:0;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++accepted;
      if(prec.total) prec.total = prec.countAll(s);
      if(!win.total&&!prec.total)offerBest(s);
     }
    }
   };
   double precBonus = (prec.active && prec.total) ? precPressure * prec.total : 0.0;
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
    if((dp > 0 && prec.total + dp > precCap) || d + coin <= pressure * diff + precPressure * dp){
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

open("research/experiments/v39_fresh/solver_softprec2.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_softprec2.cpp", "-o", "research/experiments/v39_fresh/solver_softprec2"])
print("Compiled solver_softprec2 OK!")

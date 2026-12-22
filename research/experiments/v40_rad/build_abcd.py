src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Expose env flags:
# V_2OPT=1 : directed-link-guided 2-opt segment reversals inside anneal (replaces 50% of dead braid/four!)
# V_DWIN=1 : dynamic window horizon (maxD = 24 -> 16 -> 8) + late pressure floor
# V_MBAND=1: mid-anneal Band jumps (at frac = 0.40, 0.55, 0.70, 0.82)
# V_TEMP=1 : 2-cycle simulated tempering (anneal 0..0.52, strong kick on BEST, re-anneal 0.52..0.88)

# 1. Dynamic maxD global (default 8 -> 100% identical to v38 when V_DWIN=0!)
assert "struct WindowPenalty{" in src
src = src.replace("struct WindowPenalty{", "static int MAX_WD = 8;\nstruct WindowPenalty{", 1)
src = src.replace("if(mx>8)return false;", "if(mx>MAX_WD)return false;", 1)
src = src.replace("if(max(u,v)>8)return forbidden;", "if(max(u,v)>MAX_WD)return forbidden;", 1)
src = src.replace("if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;",
                  "if(side?(x+int(left)<lo[v]-MAX_WD||x+int(left)>hi[v]+MAX_WD):(y-int(left)<lo[u]-MAX_WD||y-int(left)>hi[u]+MAX_WD))return false;", 1)
src = src.replace("if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;",
                  "if(side?WindowPenalty::distance(v,i-(i>j))>MAX_WD:WindowPenalty::distance(u,j-(i<=j))>MAX_WD)return false;", 1)

# 2. Add directed-link-guided 2-opt reversal function (m.type == 3, reverses s.p[a..c] inclusive!)
rev_fn = r"""
// Directed-link-guided 2-opt reversal: reverses s.p[a..c] inclusive (length 2..36).
// Guided by preferred[s.p[a-1]] -> s.p[c] OR preferred[s.p[a]] -> s.p[c+1] so new boundary edge is strong!
static bool tryTwoOpt(State& s, WindowPenalty& win, RNG& rng, double invT, double price, double pressure, bool soft) {
 int u = (BADN && (rng.next() & 3) == 0) ? BADA[rng.range(BADN)] : rng.range(N);
 int pu = s.pos[u];
 int pn = PREFN[u];
 if(!pn) return false;
 int v = PREF[24 * u + rng.range(min(pn, 12))] & 65535;
 int pv = s.pos[v];
 int a, c;
 if(pu + 2 <= pv && pv - pu <= 36) {
  // Want u -> v: reverse [pu+1 .. pv] so u is followed by v!
  a = pu + 1; c = pv;
 } else if(pv + 2 <= pu && pu - pv <= 36) {
  // Want u -> v: reverse [pv .. pu-1]? Wait: reversing [pv .. pu] puts u at pv and v at pu;
  // reversing [pv .. pu-1] puts old s.p[pu-1] at pv and s.p[pv] at pu-1 (not u->v).
  // Reversing [pv+1 .. pu] puts s.p[pu] (=u) at pv+1 (v -> u). So try reversing [pv .. pu-1] only if symmetric,
  // or better: to get u -> v when pv < pu, we need u before v, which reversing [pv .. pu] does! Wait: [pv..pu] puts u at pv and v at pu (not adjacent).
  // To make u -> v adjacent via 2-opt: either u is left of segment [pu+1..pv] (gives u->v), OR v is right of segment [pu..pv-1] (gives u->v)!
  return false;
 } else return false;
 int len = c - a + 1;
 if(len < 2 || len > 36) return false;
 // Check precedence: no pair (x, y) inside [a..c] with x < y in tour can have y in desc[x]!
 if(hasPrec) {
  for(int i = a; i < c; i++) {
   int x = s.p[i];
   const uint64_t* dx = &DESC_BS[ANC_W * x];
   for(int j = i + 1; j <= c; j++) {
    int y = s.p[j];
    if((dx[y >> 6] >> (y & 63)) & 1) return false;
   }
  }
 }
 // Compute exact dGi, dEi, dC, and WindowPenalty delta in one O(len) pass!
 int leftN = a > 0 ? s.p[a - 1] : N;
 int rightN = c + 1 < N ? s.p[c + 1] : N;
 uint32_t oldB = junction[leftN][s.p[a]] + junction[s.p[c]][rightN];
 uint32_t newB = junction[leftN][s.p[c]] + junction[s.p[a]][rightN];
 int dGi = int(newB & 524287) - int(oldB & 524287);
 int dEi = int(newB >> 19) - int(oldB >> 19);
 // Internal edges reverse direction: s.p[k]->s.p[k+1] becomes s.p[k+1]->s.p[k]
 for(int k = a; k < c; k++) {
  uint32_t eOld = junction[s.p[k]][s.p[k+1]];
  uint32_t eNew = junction[s.p[k+1]][s.p[k]];
  dGi += int(eNew & 524287) - int(eOld & 524287);
  dEi += int(eNew >> 19) - int(eOld >> 19);
 }
 // Exact O(len) token cost delta of reversing [a..c]:
 // Old internal cost = sum_{k=a..c} (PO[k] - PO[a]) * PIN[p[k]]
 // New internal cost = sum_{t=0..len-1} (revPO[t]) * PIN[p[c-t]]
 ll dC = 0, runO = 0;
 for(int k = c; k >= a; k--) {
  int w = s.p[k];
  dC += (runO - (s.PO[k] - s.PO[a])) * PIN[w];
  runO += O[w];
 }
 if(s.cost + dC > B) return false;
 double ng = Qsum + s.G + dGi * 0.001;
 if(ng <= 0) return false;
 double d = log1p((dGi * 0.001) * s.invQG) - price * double(dC) * INV_B - 0.000002 * dEi;
 double coin = coins[rng.next() & 4095] / invT;
 int diff = 0;
 if(soft) {
  int oldW = win.total ? (win.prefix[c + 1] - win.prefix[a]) : 0;
  if(d + coin + pressure * oldW <= 0) return false;
  int newW = 0;
  for(int k = a; k <= c; k++) {
   int w = s.p[a + c - k];
   int dist = WindowPenalty::distance(w, k);
   if(dist > MAX_WD) return false;
   newW += dist * win.multiplier[w];
  }
  diff = newW - oldW;
  if(d + coin <= pressure * diff) return false;
 } else {
  if(d < 0 && d + coin <= 0) return false;
  for(int k = a; k <= c; k++) {
   int w = s.p[a + c - k];
   if(k < lo[w] || k > hi[w]) return false;
  }
 }
 // Apply reversal!
 reverse(s.p.begin() + a, s.p.begin() + c + 1);
 s.rebuild(a, c);
 s.cost += dC; s.Gi += dGi; s.Ei += dEi; s.syncGE();
 if(soft) {
  Move dm; dm.type = 0; dm.a = a; dm.c = c;
  win.update(s, dm, diff);
 }
 return true;
}
"""
# Check if hasPrec exists or define it
assert "static vector<vector<int>>preferred;" in src
src = src.replace("static vector<vector<int>>preferred;", "static bool hasPrec = false;\nstatic vector<vector<int>>preferred;", 1)
assert "int arcs=0;" in src
src = src.replace("int arcs=0;", "int arcs=0;\n for(const auto&row:succ)if(!row.empty())hasPrec=true;", 1)

# Insert tryTwoOpt right before anneal()
assert "static void anneal(" in src
src = src.replace("static void anneal(", rev_fn + "\nstatic void anneal(", 1)

# Forward declare Band before anneal so V_MBAND can call it!
band_idx = src.index("struct Band{")
polish_idx = src.index("static void polish(")
band_code = src[band_idx:polish_idx]
src = src[:band_idx] + src[polish_idx:]
src = src.replace("static void anneal(", band_code + "\nstatic void anneal(", 1)

# Hook V_DWIN, V_2OPT, V_MBAND inside anneal!
src = src.replace(
    "double nextMerge=.625;",
    "double nextMerge=.625, nextBand=.40;\n const int use2Opt=atoi(envs(\"V_2OPT\",\"0\")), useDWin=atoi(envs(\"V_DWIN\",\"0\")), useMBand=atoi(envs(\"V_MBAND\",\"0\"));\n MAX_WD = 8;",
    1
)

# Inside the 256-iter check block in anneal:
src = src.replace(
    "double frac=(t-start)*invDur;fraction=frac;",
    """double frac=(t-start)*invDur;fraction=frac;
   if(useDWin && mainPass) MAX_WD = (frac < 0.35 ? 24 : (frac < 0.60 ? 14 : 8));
   if(useMBand && mainPass && shortlist && frac >= nextBand && frac < 0.88 && !BEST.p.empty()) {
    nextBand += 0.14;
    static Band mb;
    State b = BEST; double bf0 = BEST_F;
    double bstop = min(deadline, elapsed() + 0.018);
    mb.apply(b, rng, bstop);
    if(BEST_F > bf0 + 1e-12 && BEST_F - s.F() + pressure*win.total > (price-1)*(BEST.cost-s.cost)*INV_B) {
     s = BEST;
     if(soft) { win.total = 0; win.init(s); }
    }
   }""",
    1
)

# Late pressure floor for V_DWIN:
src = src.replace(
    "pressure=scale*.075*.25*control*pow(2.0/.075,u*u);",
    "pressure=scale*.075*.25*(useDWin&&u>0.65?max(control,0.85):control)*pow(2.0/.075,u*u);",
    1
)

# Hook V_2OPT inside operator dispatch (takes 50% of braid/four slot, i.e., ~3% of proposals!)
old_disp = """  }else if(shortlist && (rng.s>>60)<(unsigned)mode){
   if(!((rng.s&7)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias)))continue;"""
assert old_disp in src
new_disp = """  }else if(shortlist && (rng.s>>60)<(unsigned)mode){
   if(use2Opt && (rng.s&1)) {
    if(tryTwoOpt(s, win, rng, invT, price, pressure, soft)) {
     accepted++;
     if(!win.total && s.cost<=B) offerBest(s);
    }
    continue;
   }
   if(!((rng.s&7)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias)))continue;"""
src = src.replace(old_disp, new_disp, 1)

# Hook V_TEMP (2-cycle simulated tempering with kick in main()):
old_main_ann = """   double cutoff=.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"""
assert old_main_ann in src
new_main_ann = """   double cutoff=.82;
   if(atoi(envs("V_TEMP","0")) && N>=50) {
    anneal(cur,rng,TL*0.52,.7);
    cur = BEST.p.empty() ? cur : BEST;
    // Strong double-bridge / multi-rotation structural kick on cur, then re-anneal!
    for(int kk=0; kk<12; kk++) {
     Move km;
     if(quick(cur, rng, km) && feasibleMove(cur, km)) applyMove(cur, km);
    }
    anneal(cur,rng,TL*0.86,.7);
   } else {
    anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   }"""
src = src.replace(old_main_ann, new_main_ann, 1)

open("research/experiments/v40_rad/test_abcd.cpp", "w").write(src)

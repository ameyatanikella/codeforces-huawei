import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

lahc_code = r'''
static int LAHC_MODE = 0;      // 0=off, 1=LAHC+StratOsc standalone, 2=HGS with LAHC fast educator!
static int LAHC_L = 1024;      // LAHC history length (power of 2)
static double LAHC_PLOW = 0.05;
static double LAHC_PHI  = 1.20;
static double LAHC_CYC  = 0.08; // oscillation period in seconds
static double LAHC_RRT  = 0.0;  // optional RRT slack in units of scale (0 = pure LAHC)
static double LAHC_JITTER = 0.12; // tiny thermal jitter in units of scale for fan/heatBath/Pivot

static void lahcSearch(State& s, RNG& rng, double deadline, bool saveTrellis = true) {
 if (s.cost > B) return;
 if (N >= 50) edgePrices(1.0 / max(1.0, Qsum + s.G));
 scan = 2; term = .6;
 double qq = 1. / QG_EST; edgeScale = 29000 / (qq * 100 + .002);
 for (int i = 0; i < N; ++i) {
  xc[i] = 0;
  for (int j = 0; j < N; ++j) merit[i][j] = int(edgeScale * (qq * sv(i, j) - .002 * rv(i, j)));
 }
 edgeScale *= INV_B;
 therm = 1.18; baseNoise = 1; lenG = 7; keepG = 5;
 if (N >= 50) for (double& d : shock) { double u = (rng.range(1048576) + .5) / 1048576.; d = -log(-log(u)); }
 weightR = .9; limitR = .5; pruneR = .7; scal = .001 + 38 * min(.01, s.invQG);
 layers = 7; recovery = 2.18; nextK = 30; stepK = 5; invK = 5;
 caution = .6; timeoutR = 17;
 if (invK && N >= 50) prepareIncoming();
 maxBlock = 4; extendC = 6; multiK = 4; nShift = 6; GAP = 6;
 for (int i = 0; i < 4096; ++i) coins[i] = -log((i + .5) / 4096.);
 rare = 13; activeP = 4; oldP = 4; coalP = 5; conf = 1.5; prior = .06; rent = .05;
 recent.count = recent.slot = 0;
 fill_n(coalFwd, N, 1); fill_n(coalBwd, N, 1);

 int arcs = 0; for (const auto& row : succ) arcs += int(row.size());
 const unsigned shortlist = N < 50 ? 0u : (4 * arcs < N ? 6 : 13);
 if (shortlist) initQ(shortlist);

 WindowPenalty win;
 fill_n(win.multiplier, N, 4);
 win.init(s);
 win.freeAll = true;
 for (int u = 0; u < N; ++u) if (lo[u] || hi[u] != N - 1) win.freeAll = false;

 double scale = 0.001 + 38.0 * min(0.01, s.invQG);
 double start = elapsed(), dur = max(1e-6, deadline - start), invDur = 1.0 / dur;
 offerBest(s);

 int L = 1; while (L < LAHC_L) L <<= 1;
 int maskL = L - 1;
 vector<double> histF(L, s.F());
 long histIdx = 0;
 double bestPenF = s.F();

 double pressure = scale * LAHC_PLOW;
 double price = 1.0;
 const double extra = shortlist ? initialExtraPrice(s) : 0.0;
 static Pivot dual; RNG pivotRng(rng.s ^ 0xabb195c18ULL);
 State peak; double high = -1e99;

 long iters = 0, accepted = 0; double fraction = 0;
 for (;; ++iters) {
  if ((iters & 255) == 0) {
   double t = elapsed();
   tick = 1 + timeoutR + int(iters >> 10);
   if (t > deadline) break;
   double frac = (t - start) * invDur;
   fraction = frac;

   // Strategic Oscillation on window pressure!
   // Oscillate smoothly between LAHC_PLOW and LAHC_PHI, then tighten strongly in last 15%!
   double osc = 0.5 - 0.5 * cos(2.0 * 3.141592653589793 * (t - start) / max(0.01, LAHC_CYC));
   double pMult = (frac > 0.85) ? (LAHC_PHI * (1.0 + 3.0 * (frac - 0.85) / 0.15))
                                : (LAHC_PLOW + (LAHC_PHI - LAHC_PLOW) * osc * osc);
   pressure = scale * 0.25 * pMult; // multiplier starts at 4, so 4 * 0.25 = 1.0 * pMult!

   // Brief early cost guidance (fades by frac = 0.30 so LAHC spends 70% at exact price=1.0!)
   price = (frac < 0.30) ? (1.0 + 0.45 * extra * (1.0 - frac / 0.30)) : 1.0;

   // Rescale LAHC history cleanly when pressure shifts so we compare true unpenalized + current-pressure F!
   double curObj = s.F() - pressure * win.total;
   if (curObj > bestPenF) bestPenF = curObj;
   // Pull stale history entries gently toward curObj when pressure changes strongly
   if ((iters & 4095) == 0) {
    double floorH = curObj - 3.5 * scale;
    for (int i = 0; i < L; ++i) if (histF[i] < floorH) histF[i] = floorH;
   }

   double effT = max(1e-7, scale * (LAHC_JITTER * (1.0 - 0.85 * frac) + 0.015));
   double invT = 1.0 / effT;
   extension = recovery * effT;

   if (frac < 0.96 && !(iters & (dual.every - 1)) && dual.drive(s, win, pivotRng, invT, price, pressure)) ++accepted;
   if (saveTrellis && shortlist) net.save(s, frac);
   if (shortlist && (iters & 8191) == 0) updateCoalitions(s, rng);
   if (shortlist && (iters & 4095) == 0) {
    double f = s.F();
    if (f > high) { peak = s; high = f; }
    if ((iters & 65535) == 0) { recent.save(peak); high = -1e99; }
   }
   if (N >= 20 && (iters & 16383) == 0) {
    if (!iters || (iters & 131071) == 0) for (int a = 0; a < N; ++a) {
     BESTV[a] = -1e9;
     for (int c : preferred[a]) BESTV[a] = max(BESTV[a], sv(a, c) * s.invQG - 0.002 * rv(a, c) - gammaX * bid[c]);
    }
    refreshBad(s);
   }
   if (shortlist && (iters & 511) == 0) {
    int u = int((iters >> 8) % N);
    rerank(s, u); rerank(s, (u + 1) % N);
    pairCuts(s, u); pairCuts(s, (u + 1) % N);
    fillQ(u, shortlist); fillQ((u + 1) % N, shortlist);
   }
   if (!win.freeAll && iters && (iters & 65535) == 0) win.adjust(s);
  }

  double effT = max(1e-7, scale * (LAHC_JITTER * (1.0 - 0.85 * fraction) + 0.015));
  double invT = 1.0 / effT;
  Move m; double carry = -1;
  if (shortlist && iters % 256 == 0) {
   if (!heatBath(s, rng, m, invT, price, pressure, carry)) continue;
  } else if (shortlist && (rng.s >> 60) < 1u) {
   if (!((rng.s & 7) ? braid(s, rng, m, 4, 6) : four(s, rng, m, 4, 6))) continue;
  } else if (shortlist && int(rng.s >> 60) < 15) {
   if ((int)(rng.s >> 48 & 15) < 8) {
    if (!fan(s, rng, m, invT, price, pressure * min(10, win.total), carry)) continue;
   } else if (!quick(s, rng, m)) continue;
  } else if (!propose(s, rng, m, shortlist)) continue;

  double d = deltaF(s, m, 1, price);
  if (!isfinite(d)) continue;
  int old = win.before(m);

  // LAHC + optional RRT acceptance headroom!
  double curObj = s.F() - pressure * win.total;
  double vHist = histF[histIdx & maskL];
  double room = max(0.0, curObj - vHist); // allowed drop relative to curObj so newObj >= vHist!
  if (LAHC_RRT > 0.0) {
   double rrtAllow = max(0.0, curObj - (bestPenF - LAHC_RRT * scale * (1.0 - 0.8 * fraction)));
   room = max(room, rrtAllow);
  }
  // Tiny thermal jitter to break exact ties
  double jitter = (carry >= 0 ? carry : coins[rng.next() & 4095] * effT * 0.25);
  double allow = max(room, jitter);

  if (d + allow + pressure * old <= 0) {
   // Try depth-7 ejection chain (chainStep) to close!
   if (!m.type && d + allow + 2.5 * scal > 0 && precedenceBlock(s, m)) {
    prevDepth = layers;
    if (chainStep(s, win, m, d + allow, price, pressure, prevDepth)) {
     ++accepted;
     if (!win.total && s.cost <= B) offerBest(s);
     double nObj = s.F() - pressure * win.total;
     if (nObj > bestPenF) bestPenF = nObj;
     if (nObj > histF[histIdx & maskL]) histF[histIdx & maskL] = nObj;
     histIdx++;
    }
   }
   continue;
  }
  auto reject = [&](int x) { return d + allow <= pressure * x; };
  int diff = win.delta(s, m, old, reject);
  if (diff == WindowPenalty::forbidden || reject(diff)) continue;
  if (!(m.type == 2 ? fourPrec(s, m) : m.type ? precedenceSwap(s, m) : precedenceBlock(s, m))) {
   if (!m.type && int(rng.s >> 50 & 15) < 7 && lift(s, m, win, allow, price, pressure, rng)) {
    ++accepted;
    if (!win.total && s.cost <= B) offerBest(s);
   }
   continue;
  }
  if (!m.type) turn(s, win, m, diff); else { applyMove(s, m); win.update(s, m, diff); }
  ++accepted;
  if (!win.total && s.cost <= B) offerBest(s);

  double nObj = s.F() - pressure * win.total;
  if (nObj > bestPenF) bestPenF = nObj;
  // Standard LAHC update: always advance circular buffer!
  if (nObj > histF[histIdx & maskL] || nObj >= curObj) histF[histIdx & maskL] = nObj;
  else histF[histIdx & maskL] = nObj;
  histIdx++;
 }
 if (win.total) {
  auto p = repairToward(s.p);
  if (validOrder(p) && fullCost(p) <= B) s.init(p);
  else if (!BEST.p.empty()) s = BEST;
  offerBest(s);
 }
 BADN = 0;
}
'''

assert "int main(){" in src
src = src.replace("int main(){", lahc_code + "\nint main(){", 1)

init_l = """const double TL=atof(envs("ROUTE_TL","4.75"));
 LAHC_MODE   = atoi(envs("LAHC_MODE", "0"));
 LAHC_L      = atoi(envs("LAHC_L", "1024"));
 LAHC_PLOW   = atof(envs("LAHC_PLOW", "0.05"));
 LAHC_PHI    = atof(envs("LAHC_PHI", "1.20"));
 LAHC_CYC    = atof(envs("LAHC_CYC", "0.08"));
 LAHC_RRT    = atof(envs("LAHC_RRT", "0.0"));
 LAHC_JITTER = atof(envs("LAHC_JITTER", "0.12"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_l, 1)

old_an = "   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"
new_an = """   if (LAHC_MODE == 1 && N >= 50) lahcSearch(cur, rng, TL * 0.88, true);
   else anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"""
assert old_an in src
src = src.replace(old_an, new_an, 1)

open("research/experiments/v39_fresh/solver_lahc.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_lahc.cpp", "-o", "research/experiments/v39_fresh/solver_lahc"])
print("Compiled solver_lahc OK!")

# Test at TL=0.25s, 0.50s, and 2.00s on p03_s00, p10_s00, p23_s00 vs v38_original!
configs = [
    ("v38_orig",  "bin/v38_original", {}),
    ("lahc_1k",   "research/experiments/v39_fresh/solver_lahc", {"LAHC_MODE":"1", "LAHC_L":"1024", "LAHC_PLOW":"0.06", "LAHC_PHI":"1.2", "LAHC_CYC":"0.08", "LAHC_JITTER":"0.12"}),
    ("lahc_4k",   "research/experiments/v39_fresh/solver_lahc", {"LAHC_MODE":"1", "LAHC_L":"4096", "LAHC_PLOW":"0.08", "LAHC_PHI":"1.5", "LAHC_CYC":"0.12", "LAHC_JITTER":"0.15"}),
    ("lahc_rrt",  "research/experiments/v39_fresh/solver_lahc", {"LAHC_MODE":"1", "LAHC_L":"512",  "LAHC_PLOW":"0.06", "LAHC_PHI":"1.4", "LAHC_CYC":"0.08", "LAHC_RRT":"1.5", "LAHC_JITTER":"0.10"}),
]
for tl in ["0.25", "2.00"]:
    print(f"\n=== LAHC + Strategic Oscillation at TL={tl}s ===")
    for name, binp, env_e in configs:
        row = f"  {name:10s}"
        tot = 0.0
        for f in ["p03_s00_N497", "p10_s00_N497", "p23_s00_N497"]:
            inp = f"bin/cf_local/cases/s1217a/{f}.in"
            env = os.environ.copy(); env["ROUTE_TL"] = tl; env["ROUTE_RNG"] = "12345"; env.update(env_e)
            out = subprocess.check_output([binp], stdin=open(inp), env=env, text=True)
            open("/tmp/lh.out", "w").write(out)
            sc = subprocess.check_output(["bin/scorer", inp, "/tmp/lh.out"], text=True)
            pts = float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])
            tot += pts
            row += f"  {f[:3]}={pts:7.4f}"
        print(f"{row}  | sum={tot:8.4f}")

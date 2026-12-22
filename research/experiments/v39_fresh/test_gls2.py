import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

gls_decls = """
static uint8_t glsPen[505][505];
static double glsW = 0.0;
"""
assert "static void refreshBad(" in src
src = src.replace("static void refreshBad(", gls_decls + "\nstatic void refreshBad(", 1)

gls_code = """
static double GLS_LAM = 0.0;
static int GLS_K = 32;
static double GLS_START = 0.14;
static double GLS_END = 0.62;
static double GLS_STEP = 0.06;
static int GLS_BACK = 1;
static int GLS_SAW = 0;     // 1 = sawtooth ON/OFF pulses!
static int GLS_RESET = 0;   // 1 = clear glsPen on each relax phase (escape current basin cleanly)

static inline int glsAt(const State& s, int a, int b) {
 if (a < 0 || b < 0 || a >= N || b >= N) return 0;
 return glsPen[a][b];
}
static inline int glsDelta(const State& s, const Move& m) {
 if (m.type == 0) {
  int a = m.a, b = m.b, c = m.c;
  int pA = s.at(a - 1), atA = s.p[a], preB = s.p[b - 1], atB = s.p[b], atC = s.p[c], nxtC = s.at(c + 1);
  return glsAt(s, pA, atB) + glsAt(s, atC, atA) + glsAt(s, preB, nxtC)
       - glsAt(s, pA, atA) - glsAt(s, preB, atB) - glsAt(s, atC, nxtC);
 } else if (m.type == 1) {
  int a = m.a, c = m.c, x = s.p[a], y = s.p[c];
  int pA = s.at(a - 1), nA = s.at(a + 1), pC = s.at(c - 1), nC = s.at(c + 1);
  if (c == a + 1) {
   return glsAt(s, pA, y) + glsAt(s, y, x) + glsAt(s, x, nC)
        - glsAt(s, pA, x) - glsAt(s, x, y) - glsAt(s, y, nC);
  }
  return glsAt(s, pA, y) + glsAt(s, y, nA) + glsAt(s, pC, x) + glsAt(s, x, nC)
       - glsAt(s, pA, x) - glsAt(s, x, nA) - glsAt(s, pC, y) - glsAt(s, y, nC);
 } else {
  int a = m.a, b = m.b, c = m.j, d = m.c + 1;
  auto crossP = [&](int i, int j) {
   int x = s.at(i - 1), y = s.at(j - 1), v = s.at(i), w = s.at(j);
   return glsAt(s, x, w) + glsAt(s, y, v) - glsAt(s, x, v) - glsAt(s, y, w);
  };
  return crossP(a, c) + crossP(b, d);
 }
}
static void glsPulse(const State& s, double scale) {
 pair<double, pair<int,int>> cand[505];
 int n = 0;
 for (int i = 0; i + 1 < N; ++i) {
  int u = s.p[i], v = s.p[i + 1];
  double ev = sv(u, v) * s.invQG - 0.002 * rv(u, v);
  double reg = max(0.0, res[u] + bid[v] - ev) + 0.5 * tax[u][v] + 0.25 * scale;
  double util = reg / (1.0 + glsPen[u][v]);
  cand[n++] = {util, {u, v}};
 }
 int k = min(n, GLS_K);
 nth_element(cand, cand + n - k, cand + n);
 for (int i = n - k; i < n; ++i) {
  int u = cand[i].second.first, v = cand[i].second.second;
  if (glsPen[u][v] < 200) glsPen[u][v]++;
 }
}
"""
assert "static void offerBest(" in src
src = src.replace("static void offerBest(", gls_code + "\nstatic void offerBest(", 1)

init_gls = """const double TL=atof(envs("ROUTE_TL","4.75"));
 GLS_LAM = atof(envs("GLS_LAM", "0.0"));
 GLS_K = atoi(envs("GLS_K", "32"));
 GLS_START = atof(envs("GLS_START", "0.14"));
 GLS_END = atof(envs("GLS_END", "0.62"));
 GLS_STEP = atof(envs("GLS_STEP", "0.06"));
 GLS_BACK = atoi(envs("GLS_BACK", "1"));
 GLS_SAW = atoi(envs("GLS_SAW", "0"));
 GLS_RESET = atoi(envs("GLS_RESET", "0"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_gls, 1)

old_an = " double nextMerge=.625;"
new_an = " double nextMerge=.625;\n double nextGls = GLS_START; bool glsDone = false; int glsPhase = 0;\n memset(glsPen, 0, sizeof(glsPen)); glsW = 0.0;"
src = src.replace(old_an, new_an, 1)

old_frac = "   double frac=(t-start)*invDur;fraction=frac;"
new_frac = """   double frac=(t-start)*invDur;fraction=frac;
   if(mainPass && shortlist && GLS_LAM > 0.0){
    if(frac >= GLS_START && frac < GLS_END){
     if(GLS_SAW){
      // Alternating ON (pulse) and OFF (relax into new basin) every GLS_STEP
      int ph = int((frac - GLS_START) / GLS_STEP);
      if(ph > glsPhase){
       glsPhase = ph;
       if(ph % 2 == 0){
        if(GLS_RESET) memset(glsPen, 0, sizeof(glsPen));
        glsPulse(s, scale);
        refreshBad(s);
       }
      } else if(glsPhase == 0 && frac >= nextGls){
       glsPulse(s, scale); refreshBad(s); nextGls = 2.0;
      }
      glsW = (ph % 2 == 0) ? (GLS_LAM * scale) : 0.0;
     } else {
      double fadeStart = GLS_START + 0.72 * (GLS_END - GLS_START);
      double fadeG = frac < fadeStart ? 1.0 : max(0.0, (GLS_END - frac) / max(1e-6, GLS_END - fadeStart));
      glsW = GLS_LAM * scale * fadeG;
      if(frac >= nextGls){
       glsPulse(s, scale);
       refreshBad(s);
       nextGls += GLS_STEP;
      }
     }
    } else {
     glsW = 0.0;
     if(!glsDone && frac >= GLS_END){
      glsDone = true;
      if(GLS_BACK && !BEST.p.empty() && BEST_F > s.F() + 1e-9){
       s = BEST;
       if(soft){ win.total = 0; win.init(s); }
      }
     }
    }
   }"""
assert old_frac in src
src = src.replace(old_frac, new_frac, 1)

old_rb = "  double v=sv(a,b)*s.invQG-0.002*rv(a,b);"
new_rb = "  double v=sv(a,b)*s.invQG-0.002*rv(a,b)-(glsW>0?glsW*glsPen[a][b]:0.0);"
assert old_rb in src
src = src.replace(old_rb, new_rb, 1)

# Also penalize inside rerank so PREF stops proposing penalized edges!
old_rr = "  double join=sv(u,v)*s.invQG-0.002*rv(u,v),lost=sv(p,v)*s.invQG-0.002*rv(p,v);"
new_rr = "  double join=sv(u,v)*s.invQG-0.002*rv(u,v)-(glsW>0?glsW*glsPen[u][v]:0.0),lost=sv(p,v)*s.invQG-0.002*rv(p,v)-(glsW>0&&p>=0?glsW*glsPen[p][v]:0.0);"
assert old_rr in src
src = src.replace(old_rr, new_rr, 1)

old_df = "  double d=deltaF(s,m,1,price);"
new_df = "  double d=deltaF(s,m,1,price);\n  if(glsW>0.0 && isfinite(d)) d -= glsW * glsDelta(s, m);"
assert old_df in src
src = src.replace(old_df, new_df, 1)

open("research/experiments/v39_fresh/solver_gls2.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_gls2.cpp", "-o", "research/experiments/v39_fresh/solver_gls2"])
print("Compiled solver_gls2 OK!")

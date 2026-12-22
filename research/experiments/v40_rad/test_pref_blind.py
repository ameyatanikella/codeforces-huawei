import subprocess, os
from concurrent.futures import ThreadPoolExecutor

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Parameterize PREF capacity from 24 to 64 cleanly!
# Wait: PREF is indexed as 24*u + z in several places; replace 24 with PREF_CAP!
assert "PREF.assign((size_t)N*24,0);" in src
src = src.replace("static vector<int>PREF,PREFN;", "static int PREF_CAP = 24;\nstatic vector<int>PREF,PREFN;", 1)
src = src.replace("int count=min(24,int(row.size()));", "int count=min(PREF_CAP,int(row.size()));", 1)
src = src.replace("PREF.assign((size_t)N*24,0);", "PREF.assign((size_t)N*PREF_CAP,0);", 1)
src = src.replace("PREF.begin()+(size_t)a*24", "PREF.begin()+(size_t)a*PREF_CAP", 1)
src = src.replace("int*row=PREF.data()+24*u;", "int*row=PREF.data()+PREF_CAP*u;", 1)
src = src.replace("double key[24],scale=", "double key[64],scale=", 1)
src = src.replace("int*row=PREF.data()+24*u;", "int*row=PREF.data()+PREF_CAP*u;", 1)
src = src.replace("PREF[24*u+z]", "PREF[PREF_CAP*u+z]")
src = src.replace("PREF[u*24+z]", "PREF[u*PREF_CAP+z]")
src = src.replace("PREF[a*24+", "PREF[a*PREF_CAP+")
src = src.replace("PREF[24*a+", "PREF[PREF_CAP*a+")
# Also check any remaining *24 or 24* in src!
for line in src.splitlines():
    if "24" in line and ("PREF" in line or "preferred" in line):
        print("CHECK LINE:", line)

# Also allow V_TOLL, V_PCAP, V_UNION, V_LIVE env knobs!
old_mc = """static void makeCandidates(){
 preferred.assign(N,{
 }
 );
 for(int a=0;a<N;++a){
  auto&row=preferred[a];
  for(int b=0;b<N;++b)if(canBeAdj(a,b))row.push_back(b);
  int count=min(PREF_CAP,int(row.size()));
  partial_sort(row.begin(),row.begin()+count,row.end(),[&](int x,int y){
   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];
  }
  );
  row.resize(count);
 }"""
assert old_mc in src

new_mc = """static void makeCandidates(){
 PREF_CAP = atoi(envs("V_PCAP", "24"));
 int uMode = atoi(envs("V_UNION", "0"));
 preferred.assign(N,{});
 for(int a=0;a<N;++a){
  auto&row=preferred[a];
  if(!uMode) {
   for(int b=0;b<N;++b)if(canBeAdj(a,b))row.push_back(b);
   int count=min(PREF_CAP,int(row.size()));
   partial_sort(row.begin(),row.begin()+count,row.end(),[&](int x,int y){
    return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];
   });
   row.resize(count);
  } else {
   // Union of top-K under toll=0 (pure adj), toll=0.15 (base), and toll=0.85 (cost-aware)!
   vector<int> all;
   for(int b=0;b<N;++b)if(canBeAdj(a,b))all.push_back(b);
   vector<char> seen(N, 0);
   double tBase = 1.0 / QG_EST;
   double tolls[] = {0.15, 0.85, 0.0};
   int ks[] = {PREF_CAP/2, PREF_CAP/3, PREF_CAP/3};
   for(int m = 0; m < 3; m++) {
    double tl = tolls[m];
    int kk = min((int)all.size(), ks[m] + 8);
    partial_sort(all.begin(), all.begin() + kk, all.end(), [&](int x, int y){
     double wx = sv(a,x)*tBase - 0.002*rv(a,x) - tl*tax[a][x] - alpha*bid[x];
     double wy = sv(a,y)*tBase - 0.002*rv(a,y) - tl*tax[a][y] - alpha*bid[y];
     return wx > wy;
    });
    for(int i = 0; i < kk && (int)row.size() < PREF_CAP; i++) {
     int b = all[i];
     if(!seen[b]) { seen[b] = 1; row.push_back(b); }
    }
   }
  }
 }"""
src = src.replace(old_mc, new_mc, 1)

# Allow V_TOLL override in main()
assert "toll=.15;slotPrices();edgePrices(1.0/QG_EST);" in src
src = src.replace("toll=.15;slotPrices();edgePrices(1.0/QG_EST);",
                  "toll=atof(envs(\"V_TOLL\",\"0.15\"));slotPrices();edgePrices(1.0/QG_EST);", 1)

# Allow V_LIVE mid-anneal rebuild of preferred + invQ using LIVE current-route positions!
live_hook = """   if(mainPass && shortlist && atoi(envs("V_LIVE","0")) && (iters == 1048576 || iters == 2621440)) {
    double tNow = s.invQG;
    // Rebuild weight using LIVE marginal token cost around current positions s.pos!
    for(int u = 0; u < N; u++) {
     int pu = s.pos[u];
     for(int v = 0; v < N; v++) {
      if(!canBeAdj(u, v)) { weight[u][v] = -1e9; continue; }
      int pv = s.pos[v];
      // Approximate exact cost of bringing v right after u OR u right before v:
      ll dCv = (pv > pu) ? ((s.PO[pv]-s.PO[pu+1])*PIN[v] - (s.PP[pv]-s.PP[pu+1])*O[v])
                         : ((s.PO[pu]-s.PO[pv+1])*O[v] - (s.PP[pu]-s.PP[pv+1])*PIN[v]); // wait: exact sign:
      // Moving v from pv to pu+1 (pv > pu): v jumps LEFT over [pu+1..pv-1], so dC = O[v]*P(mid) - P[v]*O(mid)
      // Moving v from pv to pu (pv < pu): v jumps RIGHT over [pv+1..pu], so dC = P[v]*O(mid) - O[v]*P(mid)
      ll cMoveV = (pv > pu) ? (O[v]*(s.PP[pv]-s.PP[pu+1]) - PIN[v]*(s.PO[pv]-s.PO[pu+1]))
                            : (PIN[v]*(s.PO[pu+1]-s.PO[pv+1]) - O[v]*(s.PP[pu+1]-s.PP[pv+1]));
      ll cMoveU = (pv > pu) ? (PIN[u]*(s.PO[pv]-s.PO[pu+1]) - O[u]*(s.PP[pv]-s.PP[pu+1]))
                            : (O[u]*(s.PP[pu]-s.PP[pv]) - PIN[u]*(s.PO[pu]-s.PO[pv]));
      double liveCost = double(min(cMoveV, cMoveU)) * INV_B;
      weight[u][v] = sv(u,v)*tNow - 0.002*rv(u,v) - 0.35*max(0.0, liveCost);
     }
    }
    makeCandidates();
    if(invK && N >= 50) prepareIncoming();
    for(int u = 0; u < N; u++) { rerank(s, u); pairCuts(s, u); fillQ(u, shortlist); }
   }"""
assert "if(N>=20&&(iters&16383)==0){" in src
src = src.replace("if(N>=20&&(iters&16383)==0){", live_hook + "\n   if(N>=20&&(iters&16383)==0){", 1)

open("research/experiments/v40_rad/test_pref_blind.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v40_rad/test_pref_blind.cpp", "-o", "/tmp/test_pref_blind"])

profs = ["p03", "p06", "p10", "p12", "p15", "p23", "p25"]
cases = [(p, sorted([os.path.join("bin/cf_local/cases/s1217a", x) for x in os.listdir("bin/cf_local/cases/s1217a") if x.startswith(p + "_s00_")])[0]) for p in profs]
arms = [
    ("base",   {}),
    ("PC48",   {"V_PCAP": "48"}),
    ("TOLL55", {"V_TOLL": "0.55"}),
    ("UNION",  {"V_PCAP": "48", "V_UNION": "1"}),
    ("LIVE",   {"V_LIVE": "1"}),
]
def run_one(p, f, an, ae, sd):
    env = {"ROUTE_TL": "2.0", "ROUTE_RNG": str(sd)}
    env.update(ae)
    out = subprocess.check_output(["/tmp/test_pref_blind"], stdin=open(f), env=env, text=True)
    tf = f"/tmp/pb_{p}_{an}_{sd}.out"
    open(tf, "w").write(out)
    sc = subprocess.check_output(["bin/scorer", f, tf], text=True)
    assert "valid: yes" in sc
    return float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])

jobs = [(p, f, an, ae, sd) for p, f in cases for sd in [12345, 2] for an, ae in arms]
with ThreadPoolExecutor(max_workers=6) as ex:
    futs = [((p, an, sd), ex.submit(run_one, p, f, an, ae, sd)) for p, f, an, ae, sd in jobs]
    res = {k: fut.result() for k, fut in futs}

print(f"{'prof':4s} | {'base':>8s} | {'PC48':>8s} | {'TOLL55':>8s} | {'UNION':>8s} | {'LIVE':>8s}")
print("-" * 58)
tot = {an: 0.0 for an, _ in arms}
for p, f in cases:
    m = {an: sum(res[(p, an, sd)] for sd in [12345, 2]) / 2.0 for an, _ in arms}
    for an in tot: tot[an] += m[an]
    print(f"{p:4s} | {m['base']:8.4f} | {m['PC48']-m['base']:+8.4f} | {m['TOLL55']-m['base']:+8.4f} | {m['UNION']-m['base']:+8.4f} | {m['LIVE']-m['base']:+8.4f}")
print("-" * 58)
print(f"{'SUM':4s} | {tot['base']:8.4f} | {tot['PC48']-tot['base']:+8.4f} | {tot['TOLL55']-tot['base']:+8.4f} | {tot['UNION']-tot['base']:+8.4f} | {tot['LIVE']-tot['base']:+8.4f}")

import subprocess, glob, os, re, concurrent.futures

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

# Patch Band::select to support global weak-cut mode (modeFlag == 1: near = 0, breaks globally weakest edges!)
old_near = '   double z=(d*count-.42*n)/w;\n   double near=z;\n   val[i]=near+breadth*cash[i]-fuzz*shock[rng.next()&65535];'
new_near = '   double z=(d*count-.42*n)/w;\n   double near=globalMode?0.0:z;\n   val[i]=near+breadth*cash[i]-fuzz*shock[rng.next()&65535];'
assert old_near in base
base = base.replace('int tries=5,land=2;', 'int tries=5,land=2; bool globalMode=false;', 1)
base = base.replace(old_near, new_near, 1)

test_main = r'''
int main(int argc, char** argv) {
 FILE* f = fopen(argv[1], "rb");
 fseek(f, 0, SEEK_END); size_t sz = ftell(f); fseek(f, 0, SEEK_SET);
 IN.resize(sz + 1); fread(IN.data(), 1, sz, f); IN[sz] = 0; fclose(f);
 IP = 0; T_START = chrono::steady_clock::now(); CPU_START = clock();
 N = (int)readInt(); L0 = readInt(); B = readInt();
 Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N); Qsum = 0;
 for (int i = 0; i < N; i++) { Qv[i] = readReal(); O[i] = readInt(); PIN[i] = readInt(); POUT[i] = readInt(); Qsum += Qv[i]; }
 SR.assign((size_t)N * N, 0);
 for (size_t i = 0; i < (size_t)N * N; i++) SR[i] = min(readMilli(), 100000u);
 for (size_t i = 0; i < (size_t)N * N; i++) SR[i] |= min(readMilli(), 1000u) << 17;
 int M = (int)readInt();
 succ.assign(N, {}); pred.assign(N, {});
 for (int e = 0; e < M; e++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; succ[u].push_back(v); pred[v].push_back(u); }
 lo.resize(N); hi.resize(N);
 for (int i = 0; i < N; i++) { lo[i] = (int)readInt() - 1; hi[i] = (int)readInt() - 1; }
 U = Qsum + 100.0 * (N - 1); INV_B = 1.0 / (double)B;
 propagateWindows();
 for (int i = 0; i < N; i++) data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};
 double maxRowS = 0;
 for (int a = 0; a < N; a++) { double m = 0; for (int b = 0; b < N; b++) m = max(m, sv(a, b)); maxRowS += m; }
 QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
 toll = 0.15; slotPrices();

 vector<int> ord(N);
 FILE* fo = fopen(argv[2], "r");
 for (int i = 0; i < N; i++) { int x; fscanf(fo, "%d", &x); ord[i] = x - 1; }
 fclose(fo);

 State s0; s0.init(ord);
 initQ(13);
 edgePrices(s0.invQG); edgePrices(s0.invQG);
 makeCandidates();
 RNG rng(314159);
 for (double &d : shock) { double u = (rng.range(1048576) + .5) / 1048576.; d = -log(-log(u)); }
 auto pts = [&](const State& st) {
  double qual = U == 0 ? 1.0 : (Qsum + st.G) / U;
  return 100.0 * qual * exp(-double(st.cost) * INV_B) * exp(-0.002 * st.E);
 };
 double p0 = pts(s0);

 // Test 1: default Band (0.3s)
 State s1 = s0;
 { static Band wb; double stop = elapsed() + 0.3; if (N >= 50) wb.apply(s1, rng, stop); }
 // Test 2: Deep Global Band (width=640, cap=10, degree=22, globalMode alternating, fee=0.10, 0.3s)
 State s2 = s0;
 {
  static Band wb;
  wb.width = 640; wb.cap = 10; wb.degree = 22; wb.fee = 0.10; wb.span = 124;
  double stop = elapsed() + 0.3;
  int sc = 0;
  if (N >= 50) while (elapsed() < stop) {
   wb.globalMode = (sc++ & 1);
   auto [l, r] = wb.select(s2, rng);
   wb.scan(s2, rng, l, r, rng.range(2), stop);
  }
 }
 printf("p0=%.5f | def=+%.5f | deepGlob=+%.5f\n", p0, pts(s1) - p0, pts(s2) - p0);
 return 0;
}
'''
open('research/experiments/v39_fresh/test_deep_band.cpp', 'w').write(base + test_main)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_deep_band.cpp', '-o', 'research/experiments/v39_fresh/test_deep_band'], check=True)

cases = sorted(glob.glob('bin/cf_local/cases/v39_dev1/*.in'))
def run_one(path):
    fn = os.path.basename(path)[:-3]
    outp = f'bin/cf_local/runs/v39_base_dev1/{fn}_v38_original.out'
    r = subprocess.run(['research/experiments/v39_fresh/test_deep_band', path, outp], capture_output=True, text=True)
    return fn, r.stdout.strip()

t0 = t1 = t2 = 0.0
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
    for fn, line in ex.map(run_one, cases):
        m = re.search(r'p0=([0-9.]+) \| def=\+([0-9.]+) \| deepGlob=\+([0-9.]+)', line)
        if m:
            p0, d1, d2 = float(m.group(1)), float(m.group(2)), float(m.group(3))
            t0 += p0; t1 += d1; t2 += d2
            if d1 > 0 or d2 > 0:
                print(f'{fn:15s} {line}')
print(f'TOTAL p0={t0:.5f} | def=+{t1:.5f} | deepGlob=+{t2:.5f}')

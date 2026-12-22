"""Produce a fixed-work, no-stdin timing probe from the readable v36b kernel."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import HERE, RESEARCH, sha

src = RESEARCH / "sources/former_names/solver_v36b.cpp"
assert sha(src) == "6ae20e5ecd71bf4605768b4bb8bb994c4347fa380ad88ba467f1902e7dec2ad8"
s = src.read_text()


def omit(a, b):
    global s
    i = s.index(a)
    j = s.index(b, i)
    s = s[:i] + s[j:]


def change(a, b):
    global s
    assert s.count(a) == 1, (a, s.count(a))
    s = s.replace(a, b)


omit("static vector<char>IN;", "static int N;")
omit("struct Dinic{", "struct State{")
init = s[s.index(" U=Qsum+100.0*(N-1);") : s.index(" vector<pair<string,vector<int>>>seeds;")]
s = s[: s.index("static void polish(")]
change(
    "static int N;",
    """static constexpr long probeWork=6291456;
static long done=0,passes=0;
static int scans=0;
static int N;""",
)
change(
    "   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;",
    """   if(t>deadline||iters>=probeWork)break;
   double frac=double(iters)/probeWork;fraction=frac;""",
)
change(
    " closeWindows();\n offerBest(s);", " done=iters;passes=accepted;\n closeWindows();\n offerBest(s);"
)
change("  while(elapsed()<stop){", "  while(scans<128&&elapsed()<stop){\n   ++scans;")
# The workload is deliberately independent of timing, except for a hard safety stop.
s += (
    r"""
static double sampleCPU(){
#if defined(_WIN32) || defined(MOCK_WIN)
 return processCPU();
#else
 return double(clock())/CLOCKS_PER_SEC;
#endif
}
int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=false;
 RNG gen(6182166171ULL),rng(393722975271ULL);
 N=497;L0=2000;
 succ.resize(N);pred.resize(N);lo.resize(N);hi.resize(N);
 O.resize(N);PIN.resize(N);POUT.resize(N);
 SR.resize(N*N);
 vector<int> route(N);iota(route.begin(),route.end(),0);
 unsigned fingerprint=1;
 for(int i=0;i<N;i++){
  Qsum+=.001*gen.range(100001);O[i]=5+gen.range(3100);
  PIN[i]=1+gen.range(200);POUT[i]=1+gen.range(200);
  int w=gen.range(337);
  lo[i]=max(0,i-gen.range(1+w));hi[i]=min(N-1,i+gen.range(1+w));
  if(i&&gen.range(5)){
   int x=gen.range(i);pred[i].push_back(x);succ[x].push_back(i);
  }
  for(int j=0;j<N;j++)if(j!=i){
   unsigned g=gen.range(100001),r=gen.range(1001);
   if(i+1==j&&gen.range(2))g=90000+gen.range(10001),r=gen.range(25);
   SR[i*N+j]=g|(r<<17);fingerprint=fingerprint*65599u+SR[i*N+j];
  }
 }
 B=fullCost(route)*116/100;
"""
    + init
    + r"""
 State cur;cur.init(route);offerBest(cur);
 double u=sampleCPU();
 anneal(cur,rng,3.62,.7);
 double a=sampleCPU();cur=BEST;
 if(net.n)net.solve(cur,3.97);
 double d=sampleCPU();
 static Band w;w.apply(cur,rng,4.48);
 double e=sampleCPU();
 if(!validOrder(BEST.p)||fullCost(BEST.p)>B)return 1;
 unsigned last=0;for(int x:BEST.p)last=last*65599u+x;
 printf("CF36timing build=1 hash=%08x work=%ld accepted=%ld walk=%.6f rows=%d dp=%.6f scans=%d beam=%.6f order=%08x wall=%.6f\n",
  fingerprint,done,passes,a-u,net.n,d-a,scans,e-d,last,elapsed());
}
"""
)
s = s.replace(" double start=elapsed(),invDur=1.0/max(1e-9,deadline-start);", "")
Path("workload_readable.cpp").write_text(s)
sys.path.insert(0, str(RESEARCH / "experiments/v27"))
from shrink import compact

s = "// Fixed-work speed check only. Custom Invocation with empty input.\n" + compact(s)
target = HERE / "cf36_timing.cpp"

target.write_text(s)
assert len(s.encode()) + s.count("\n") <= 65536
print(len(s.encode()), s.count("\n"), sha(target))

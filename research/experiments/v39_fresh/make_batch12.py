#!/usr/bin/env python3
"""Batch 12: Flipped-sign test of the Unified Basin-Explorer + Trellis Recombination theory."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()
OUT = "research/experiments/v39_fresh/batch12"
os.makedirs(OUT, exist_ok=True)

def write_and_check(name, code):
    p = os.path.join(OUT, f"{name}.cpp")
    b = os.path.join(OUT, name)
    open(p, "w").write(code)
    r = subprocess.run(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", p, "-o", b],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print(f"COMPILE FAILED {name}:\n{r.stderr}", file=sys.stderr)
        sys.exit(1)
    if r.stderr.strip():
        print(f"WARN {name}: {r.stderr.strip()[:300]}")
    outf = os.path.join(OUT, f"{name}_ex1.out")
    env = os.environ.copy(); env["ROUTE_TL"] = "0.5"
    subprocess.check_call([b], stdin=open("research/tests/ex/ex1.in"), stdout=open(outf, "w"), env=env)
    sc = subprocess.check_output(["bin/scorer", "research/tests/ex/ex1.in", outf], text=True)
    assert "valid: yes" in sc, f"ex1 invalid for {name}: {sc}"
    print(f"OK {name}")

# r1_fade10: Raise fade 0.05 -> 0.10 (warmer late exploration feeding Trellis)
r1 = BASE.replace("fade=0.05;", "fade=0.10;", 1)
assert r1 != BASE
write_and_check("r1_fade10", r1)

# r2_fade15: Raise fade 0.05 -> 0.15
r2 = BASE.replace("fade=0.05;", "fade=0.15;", 1)
assert r2 != BASE
write_and_check("r2_fade15", r2)

# r3_soft_press: Softer late window pressure (let s cross window barriers while Trellis enforces exact windows)
r3 = BASE.replace("CH=0.059", "CH=0.035", 1).replace("pow(2.0/.075,u*u)", "pow(1.0/.075,u*u)", 1)
assert r3 != BASE
write_and_check("r3_soft_press", r3)

# r4_tend085_fade10: Warmer floor Tend 0.055 -> 0.085 + fade=0.10
r4 = r1.replace("scale*0.055", "scale*0.085", 1)
assert r4 != r1
write_and_check("r4_tend085_fade10", r4)

# r5_warm_strided_cut92: fade=0.10 + strided full-span mid-anneal Trellis + cutoff=0.92 + post-Band Trellis
r5 = r1.replace("double cutoff=.82;", "double cutoff=.92;", 1)
old_sig = "void solve(State&s,double stop,int offset=0){"
new_sig = "void solve(State&s,double stop,int offset=0,int strideEarly=1,int denseTail=0){"
old_prep_r = """  copy_n(s.p.data(),N,p[n]);int r=n+1-offset;
  fill_n(bits,r,0);fill_n(trace,r,0);"""
new_prep_r = """  copy_n(s.p.data(),N,p[n]);
  static int sel[M];int r=0;
  int cut=denseTail>0?max(offset,n-denseTail):offset;
  for(int j=offset;j<cut;j+=strideEarly)sel[r++]=j;
  for(int j=cut;j<n;j++)sel[r++]=j;
  sel[r++]=n;
  fill_n(bits,r,0);fill_n(trace,r,0);"""
old_ba = """ void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
  }
 }"""
new_ba = """ int apply(State&s,RNG&rng,double stop){
  int imps=0;
  while(elapsed()<stop){
   double bf=s.F();
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
   if(s.F()>bf+1e-12){imps++;if(net.n<Trellis::M-1)copy_n(s.p.data(),N,net.p[net.n++]);}
  }
  return imps;
 }"""
old_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }"""
new_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.955,tm+TL*0.035));
    static Band w;
    int imps=w.apply(cur,rng,TL*.982);
    if(imps&&net.n&&elapsed()<TL*.986)net.solve(cur,TL*.99);
   }"""
r5 = (r5.replace(old_sig, new_sig, 1)
        .replace(old_prep_r, new_prep_r, 1)
        .replace("int v=p[j+offset][k];", "int v=p[sel[j]][k];", 1)
        .replace("net.solve(b,deadline,max(0,net.n-960));", "net.solve(b,deadline,0,3,640);", 1)
        .replace(old_ba, new_ba, 1)
        .replace(old_post, new_post, 1))
write_and_check("r5_warm_strided_cut92", r5)

# r6_pend55_warm_cut92: Spend 45% (instead of 25%) of anneal at true price=1.0 + fade=0.10 + cutoff=0.92
r6 = r1.replace("pEnd=0.747;", "pEnd=0.55;", 1).replace("double cutoff=.82;", "double cutoff=.92;", 1)
assert r6 != r1
write_and_check("r6_pend55_warm_cut92", r6)

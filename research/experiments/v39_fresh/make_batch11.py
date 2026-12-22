#!/usr/bin/env python3
"""Batch 11: Fix late-anneal thermal runaway (adj re-melting in DEC 8-9), pressure-guided win->0 quench, and chainStep len-2 balance."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()
OUT = "research/experiments/v39_fresh/batch11"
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

OLD_ADJ = """    double step=clamp(-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);
    adj=clamp(adj+step,-1.8,1.0);"""

# q1_no_reheat_80: Stop adj from increasing after frac>=0.80 or !soft
q1 = BASE.replace(
    OLD_ADJ,
    """    double step=clamp(-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);
    if((frac>=0.80||!soft)&&step>0)step=0;
    adj=clamp(adj+step,-1.8,1.0);""",
    1
)
assert q1 != BASE
write_and_check("q1_no_reheat_80", q1)

# q2_quench_82: q1 + smooth final cooling factor (1.0 -> 0.35 over frac=0.82..1.00)
q2 = q1.replace(
    "invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));",
    "double qf=frac>0.82?pow(0.35,(frac-0.82)/0.18):1.0;\n   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*qf);",
    1
)
assert q2 != q1
write_and_check("q2_quench_82", q2)

# q3_fade02: Lower fade 0.05 -> 0.02 + no reheat when !soft
q3 = BASE.replace("fade=0.05;", "fade=0.02;", 1).replace(
    OLD_ADJ,
    """    double step=clamp(-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);
    if(!soft&&step>0)step=0;
    adj=clamp(adj+step,-1.8,1.0);""",
    1
)
assert q3 != BASE
write_and_check("q3_fade02", q3)

# q4_steep_win_quench: q1 + steeper end window pressure (drives win->0 while chainStep is still active!)
q4 = q1.replace(
    "pressure=scale*.075*.25*control*pow(2.0/.075,u*u);",
    "pressure=scale*.075*.25*control*pow(2.0/.075,u*u)*(u>0.82?exp(9.0*(u-0.82)):1.0);",
    1
)
assert q4 != q1
write_and_check("q4_steep_win_quench", q4)

# q5_cs_step4: Same nextK=30 trials in chainStep, stepK=4, invK=4 (more len=2 coverage!)
q5 = BASE.replace("nextK=30;stepK=5;origin=.34;", "nextK=30;stepK=4;origin=.34;", 1)
assert q5 != BASE
write_and_check("q5_cs_step4", q5)

# q6_quench_steep_cut92: q2 + steep win quench + cutoff=0.92 + post-Band Trellis
q6 = q2.replace(
    "pressure=scale*.075*.25*control*pow(2.0/.075,u*u);",
    "pressure=scale*.075*.25*control*pow(2.0/.075,u*u)*(u>0.82?exp(9.0*(u-0.82)):1.0);",
    1
).replace("double cutoff=.82;", "double cutoff=.92;", 1)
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
q6 = q6.replace(old_ba, new_ba, 1).replace(old_post, new_post, 1)
write_and_check("q6_quench_steep_cut92", q6)

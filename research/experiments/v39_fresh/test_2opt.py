#!/usr/bin/env python3
"""Build and test Candidate-Guided 2-opt Segment Reversal inside v38_original's anneal."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()

# 1. Add rev helpers right after applySwap
rev_helpers = """
static inline bool precedenceRev(const State&s,const Move&m){
 for(int k=m.a;k<=m.c;k++)for(int v:succ[s.p[k]])if(s.pos[v]<=m.c)return false;
 return true;
}
static inline bool feasibleRev(const State&s,const Move&m){
 for(int k=m.a;k<=m.c;k++){int v=s.p[k],np=m.a+m.c-k;if(np<lo[v]||np>hi[v])return false;}
 return precedenceRev(s,m);
}
static inline void applyRev(State&s,const Move&m){
 reverse(s.p.begin()+m.a,s.p.begin()+m.c+1);
 s.rebuild(m.a,m.c);
}
"""
rev_prop = """
static inline bool proposeRev(const State&s,RNG&rng,Move&m,int maxLen){
 uint64_t r=rng.next();
 int u=int((uint64_t(uint32_t(r))*N)>>32);
 if((r&3)==0&&BADN)u=BADA[((r>>16&65535)*BADN)>>16];
 int x=s.pos[u], cs=min(12, PREFN[u]);
 if(!cs)return false;
 int v=PREF[(size_t)u*24 + rng.range(cs)]&65535;
 int y=s.pos[v];
 int a,c;
 if(x+1<y){a=x+1;c=y;}
 else if(y+1<x){a=y+1;c=x;}
 else return false;
 int len=c-a+1;
 if(len<2||len>maxLen)return false;
 m.type=3; m.a=a; m.b=-1; m.c=c;
 int pa=s.at(a-1), nc=s.at(c+1), xa=s.p[a], xc=s.p[c];
 const uint32_t M=0x1FFFFu;
 int dGi=int(sr(pa,xc)&M)+int(sr(xa,nc)&M)-int(sr(pa,xa)&M)-int(sr(xc,nc)&M);
 int dEi=int(sr(pa,xc)>>17)+int(sr(xa,nc)>>17)-int(sr(pa,xa)>>17)-int(sr(xc,nc)>>17);
 for(int k=a;k<c;k++){
  int p1=s.p[k],p2=s.p[k+1];
  uint32_t e1=sr(p1,p2), e2=sr(p2,p1);
  dGi+=int(e2&M)-int(e1&M);
  dEi+=int(e2>>17)-int(e1>>17);
 }
 ll dC=0, poA=s.PO[a], poC1=s.PO[c+1];
 for(int k=a;k<=c;k++){
  dC+=((poC1-s.PO[k+1])-(s.PO[k]-poA))*PIN[s.p[k]];
 }
 m.dGi=dGi; m.dEi=dEi; m.dC=dC;
 return true;
}
"""
code = BASE
assert "static inline void applySwap(State&s,const Move&m){" in code
code = code.replace(
    "static inline void applySwap(State&s,const Move&m){\n swap(s.p[m.a],s.p[m.c]);\n s.rebuild(m.a,m.c);\n}",
    "static inline void applySwap(State&s,const Move&m){\n swap(s.p[m.a],s.p[m.c]);\n s.rebuild(m.a,m.c);\n}" + rev_helpers,
    1
)
code = code.replace("static inline bool four(", rev_prop + "\nstatic inline bool four(", 1)

# 2. Update feasibleMove, applyMove, WindowPenalty::delta, and anneal precedence check for m.type==3
code = code.replace(
    "return m.type==2?fourFeas(s,m):m.type==0?feasibleBlock(s,m):feasibleSwap(s,m);",
    "return m.type==3?feasibleRev(s,m):m.type==2?fourFeas(s,m):m.type==0?feasibleBlock(s,m):feasibleSwap(s,m);",
    1
)
code = code.replace(
    "if(m.type==2)fourApply(s,m);else if(m.type==0)applyBlock(s,m);\n else applySwap(s,m);",
    "if(m.type==3)applyRev(s,m);else if(m.type==2)fourApply(s,m);else if(m.type==0)applyBlock(s,m);\n else applySwap(s,m);",
    1
)
old_wp_d = """  if(m.type==2){
   int j=m.j,d=c+1,z=-old;
   if(!run(a,b-1,d-b,z,reject)||!run(j,c,a-j,z,reject)||!run(b,j-1,d-j-b+a,z,reject))return forbidden;
   return z;
  }"""
new_wp_d = """  if(m.type==3){
   int z=-old;
   for(int k=a;k<=c;k++){
    int d=distance(s.p[k],a+c-k);
    if(d>8)return forbidden;
    z+=d*weight[k];
    if(reject(z))return forbidden;
   }
   return z;
  }
  if(m.type==2){
   int j=m.j,d=c+1,z=-old;
   if(!run(a,b-1,d-b,z,reject)||!run(j,c,a-j,z,reject)||!run(b,j-1,d-j-b+a,z,reject))return forbidden;
   return z;
  }"""
assert old_wp_d in code
code = code.replace(old_wp_d, new_wp_d, 1)

code = code.replace(
    "if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){",
    "if(!(m.type==3?precedenceRev(s,m):m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){",
    1
)

# 3. Call proposeRev in anneal when S has symmetry (or controlled by REV_PROB env var, default 1 = 1/32 of proposals)
old_hb_br = """  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){"""
new_hb_br = """  static int revRate=atoi(envs("REV_RATE","32"));
  static int revMaxL=atoi(envs("REV_MAXL","32"));
  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }else if(shortlist&&revRate>0&&(iters%revRate)==17){
   if(!proposeRev(s,rng,m,revMaxL))continue;
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){"""
assert old_hb_br in code
code = code.replace(old_hb_br, new_hb_br, 1)

# 4. Also add a sanity assert at end of anneal in debug mode? No, test via bin/scorer!
fn = "research/experiments/v39_fresh/solver_2opt.cpp"
bn = "research/experiments/v39_fresh/solver_2opt"
open(fn, "w").write(code)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", fn, "-o", bn])
print("Compiled solver_2opt OK!")

# Verify validity & exact state accounting on p03, p06, p10, p23
for tc in ["p03_s00_N497.in", "p06_s00_N497.in", "p10_s00_N497.in", "p23_s00_N497.in"]:
    p = "bin/cf_local/cases/s1217a/" + tc
    env = os.environ.copy(); env["ROUTE_TL"] = "2.0"; env["ROUTE_RNG"] = "1"
    out = subprocess.check_output([bn], stdin=open(p), env=env, text=True)
    open("/tmp/t2opt.out", "w").write(out)
    sc = subprocess.check_output(["bin/scorer", p, "/tmp/t2opt.out"], text=True)
    assert "valid: yes" in sc, sc
    pts = float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])
    print(f"  {tc:16s} valid=yes points={pts:.4f}")

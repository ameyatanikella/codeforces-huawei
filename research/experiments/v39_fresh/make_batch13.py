#!/usr/bin/env python3
"""Batch 13 (100-case dev screen): Isolate & stack pEnd/fade/cutoff=0.92 + new Equal-Length Gibbs SwapBath + mid-run edgePrices calibration."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()
OUT = "research/experiments/v39_fresh/batch13"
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
    for ex in ["research/tests/ex/ex1.in", "research/tests/ex/ex2.in"]:
        if os.path.exists(ex):
            outf = os.path.join(OUT, f"{name}_{os.path.basename(ex)}.out")
            env = os.environ.copy(); env["ROUTE_TL"] = "0.5"
            subprocess.check_call([b], stdin=open(ex), stdout=open(outf, "w"), env=env)
            sc = subprocess.check_output(["bin/scorer", ex, outf], text=True)
            assert "valid: yes" in sc, f"{ex} invalid for {name}: {sc}"
    print(f"OK {name}")

def add_swap_bath(code):
    swap_fn = """
// Global O(N) Gibbs equal-length block swap (L=1..4): shift(M)=0, so intervening
// tight-window elements never move or incur window penalties!
static bool swapBath(const State&s,bool soft,RNG&r,Move&m,double invT,double price,double&carry){
 int a=(BADN&&r.range(4)==0)?s.pos[BADA[r.range(BADN)]]:r.range(N);
 int L=1+int(r.range(4));
 if(a+L>N)L=N-a;
 if(L<=0||2*L+1>=N)return false;
 int b=a+L,pad=soft?8:0;
 int lo0=0,hi0=N-L,minSucc=N,maxPred=-1;
 for(int i=a;i<b;i++){
  int u=s.p[i];
  lo0=max(lo0,lo[u]-pad-(i-a));
  hi0=min(hi0,hi[u]+pad-(i-a));
  for(int v:pred[u])if(s.pos[v]<a)maxPred=max(maxPred,s.pos[v]);
  for(int v:succ[u])if(s.pos[v]>=b)minSucc=min(minSucc,s.pos[v]);
 }
 if(lo0>hi0)return false;
 const double qS=s.invQG*.001,cS=price*INV_B;
 auto cv=[&](int i,int j){
  int x=s.at(i-1),y=s.at(j-1),v=s.at(i),w=s.at(j);
  uint32_t l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);
  return (int((t&131071)+(z&131071))-int((l&131071)+(h&131071)))*qS
        -(int((t>>17)+(z>>17))-int((l>>17)+(h>>17)))*2e-6;
 };
 unsigned mask=r.next()&65535;
 double T=therm/invT,ss=0,best=T*baseNoise*shock[r.next()&65535];
 int bestC=-1;
 // Scan right partners C=[c, c+L) with c >= b+1 and c+L <= minSucc
 int rHi=min(hi0,minSucc-L);
 for(int c=b+1;c<=rHi;c++){
  int d=c+L;
  bool ok=true;
  for(int t=0;t<L;t++){
   int u=s.p[c+t];
   if(a+t<lo[u]-pad||a+t>hi[u]+pad){ok=false;break;}
  }
  if(!ok)continue;
  ll dc=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
  if(s.cost+dc>B)continue;
  double z=cv(a,c)+cv(b,d)-dc*cS;
  double nx=shock[(mask+c)&65535]*T;
  if(z+nx>best){
   for(int k=c;k<d;k++)for(int v:pred[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<c){ok=false;break;}
   if(ok)best=z+nx,bestC=c,ss=nx;
  }
 }
 // Scan left partners C=[c, c+L) with c >= max(lo0, maxPred+1) and c+L <= a-1
 int lLo=max(lo0,maxPred+1);
 for(int c=lLo;c<=a-L-1;c++){
  int d=c+L;
  bool ok=true;
  for(int t=0;t<L;t++){
   int u=s.p[c+t];
   if(a+t<lo[u]-pad||a+t>hi[u]+pad){ok=false;break;}
  }
  if(!ok)continue;
  ll dc=(s.PO[b]-s.PO[d])*(s.PP[a]-s.PP[c])-(s.PP[b]-s.PP[d])*(s.PO[a]-s.PO[c]);
  if(s.cost+dc>B)continue;
  double z=cv(c,a)+cv(d,b)-dc*cS;
  double nx=shock[(mask+c)&65535]*T;
  if(z+nx>best){
   for(int k=c;k<d;k++)for(int v:succ[s.p[k]])if(s.pos[v]>=d&&s.pos[v]<b){ok=false;break;}
   if(ok)best=z+nx,bestC=c,ss=nx;
  }
 }
 if(bestC<0)return false;
 int p1=min(a,bestC),p2=max(a,bestC);
 if(L==1){
  m.type=1;m.a=p1;m.c=p2;m.b=-1;deltaSwap(s,m);
 }else{
  m.type=2;m.a=p1;m.b=p1+L;m.j=p2;m.c=p2+L-1;
  m.dGi=0;m.dEi=0;
  auto cross=[&](int i,int j){
   int x=s.at(i-1),y=s.at(j-1),v=s.at(i),w=s.at(j);
   uint32_t l=sr(x,v),h=sr(y,w),t=sr(x,w),z=sr(y,v);
   m.dGi+=int((t&131071)+(z&131071))-int((l&131071)+(h&131071));
   m.dEi+=int((t>>17)+(z>>17))-int((l>>17)+(h>>17));
  };
  cross(m.a,m.j);cross(m.b,m.c+1);
  m.dC=(s.PO[m.c+1]-s.PO[m.b])*(s.PP[m.j]-s.PP[m.a])-(s.PP[m.c+1]-s.PP[m.b])*(s.PO[m.j]-s.PO[m.a]);
 }
 carry=max(0.,ss);
 return true;
}
"""
    anchor = "static int invK,invQ[505][12],nr[505];"
    assert anchor in code
    code = code.replace(anchor, swap_fn + "\n" + anchor, 1)
    old_call = """  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;"""
    new_call = """  if(shortlist&&iters%GRate==0){
   if(((iters/GRate)&1)?!swapBath(s,soft,rng,m,invT,price,carry):!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;"""
    assert old_call in code
    code = code.replace(old_call, new_call, 1)
    return code

def add_post_band_tre(code):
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
    assert old_ba in code and old_post in code
    return code.replace(old_ba, new_ba, 1).replace(old_post, new_post, 1)

# s1_pend55: Pure pEnd=0.55
s1 = BASE.replace("pEnd=0.747;", "pEnd=0.55;", 1)
write_and_check("s1_pend55", s1)

# s2_pend55_cut92: pEnd=0.55 + cutoff=0.92
s2 = s1.replace("double cutoff=.82;", "double cutoff=.92;", 1)
write_and_check("s2_pend55_cut92", s2)

# s3_r6_exact: pEnd=0.55 + fade=0.10 + cutoff=0.92 (re-test Batch 12's +0.395 winner on 100 cases!)
s3 = s2.replace("fade=0.05;", "fade=0.10;", 1)
write_and_check("s3_r6_exact", s3)

# s4_pend45_warm_soft_cut92: pEnd=0.45 + fade=0.08 + softer window pressure + cutoff=0.92
s4 = (BASE.replace("pEnd=0.747;", "pEnd=0.45;", 1)
          .replace("fade=0.05;", "fade=0.08;", 1)
          .replace("CH=0.059", "CH=0.040", 1)
          .replace("pow(2.0/.075,u*u)", "pow(1.2/.075,u*u)", 1)
          .replace("double cutoff=.82;", "double cutoff=.92;", 1))
write_and_check("s4_pend45_warm_soft_cut92", s4)

# s5_swapbath: Pure Equal-Length Gibbs SwapBath on top of v38_original
s5 = add_swap_bath(BASE)
write_and_check("s5_swapbath", s5)

# s6_r6_swapbath_reprice: s3 + SwapBath + one-time edgePrices(s.invQG) calibration at frac=0.12 + post-Band Trellis
s6 = add_post_band_tre(add_swap_bath(s3))
old_mem = "if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);"
new_mem = "static bool repriced=false; if(mainPass&&shortlist&&!repriced&&frac>=.12){repriced=true;edgePrices(s.invQG);scal=.001+38*min(.01,s.invQG);}\n   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);"
assert old_mem in s6
s6 = s6.replace(old_mem, new_mem, 1)
write_and_check("s6_r6_swapbath_reprice", s6)

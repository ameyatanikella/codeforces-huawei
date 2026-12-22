#!/usr/bin/env python3
"""Batch 15 (100-case dev screen): net.p-guided Band, 6K-ideal early-start Trellis, low-lock exploration, and balanced stacks."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()
OUT = "research/experiments/v39_fresh/batch15"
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

def add_band_net_edges(code):
    c = code
    # Add edgeFreq[505][505] populated from net.p once before Band::apply,
    # used in Band::select (accurate survival strength over all net.n snapshots!)
    # and Band::prepare (boost candidate transitions actually observed in net.p!).
    decl = """static uint16_t netEdgeFreq[505][505];
static int netEdgeDen=0;
static void buildNetEdges(){
 memset(netEdgeFreq,0,sizeof(netEdgeFreq));
 netEdgeDen=max(1,net.n);
 for(int j=0;j<net.n;j++){
  const int16_t* row=net.p[j];
  for(int k=0;k+1<N;k++)netEdgeFreq[row[k]][row[k+1]]++;
 }
}
"""
    assert "struct Band{" in c
    c = c.replace("struct Band{", decl + "\nstruct Band{", 1)
    old_sel = "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);"
    new_sel = "double surv=netEdgeDen>1?double(netEdgeFreq[a][b])/netEdgeDen:memory0.strength(a,b);\n   cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*surv;"
    assert old_sel in c
    c = c.replace(old_sel, new_sel, 1)
    old_prep = "double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));"
    new_prep = "int fr=rev?netEdgeFreq[job[j].from][d.last]:netEdgeFreq[d.last][job[j].from];\n    double z=delta+(fr?0.12*unit:0.0)-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));"
    assert old_prep in c
    c = c.replace(old_prep, new_prep, 1)
    old_ba = """ void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){"""
    new_ba = """ int apply(State&s,RNG&rng,double stop){
  if(net.n)buildNetEdges();
  int imps=0;
  while(elapsed()<stop){
   double bf=s.F();"""
    assert old_ba in c
    c = c.replace(old_ba, new_ba, 1)
    old_ba2 = """   scan(s,rng,l,l+a,rng.range(2),stop);
  }
 }"""
    new_ba2 = """   scan(s,rng,l,l+a,rng.range(2),stop);
   if(s.F()>bf+1e-12){imps++;if(net.n<Trellis::M-1)copy_n(s.p.data(),N,net.p[net.n++]);}
  }
  return imps;
 }"""
    assert old_ba2 in c
    c = c.replace(old_ba2, new_ba2, 1)
    return c

def upgrade_trellis_6k(code, start_val=0.20, mwin=1600):
    c = code
    old_cfg = """ static constexpr int M=3841,H=8192,K=12288,J=4096;
 struct Arc{short v,prev;};
 struct Front{int tail,next;double score;};
 struct Set{U64 key;int head;ll tokens;U64 sig;};
 struct Map{
  Set cells[M+1];int count=0;
  int row[H]={};
  int16_t first[4][J],next[4][M+1];
  void init(){count=0;memset(row,0,sizeof(row));memset(first,0,sizeof first);}
  int slot(U64 x){
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>(64-13);
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   return g;
  }
  int add(U64 x,U64 sig=0){
   int&i=row[slot(x)];
   if(!i){
    i=++count;cells[i]={x,-1,0,sig};
    for(int b=0;b<4;b++){
     auto &w=first[b][(sig>>(b*12))&(J-1)];
     next[b][i]=w;w=i;
    }
   }
   return i;
  }
 } tables[2];"""
    new_cfg = """ static constexpr int M=6145,H=16384,K=20480,J=8192;
 struct Arc{short v,prev;};
 struct Front{int tail,next;double score;};
 struct Set{U64 key;int head;ll tokens;U64 sig;};
 struct Map{
  Set cells[M+1];int count=0;
  int row[H]={};
  int16_t first[4][J],next[4][M+1];
  void init(){count=0;memset(row,0,sizeof(row));memset(first,0,sizeof first);}
  int slot(U64 x){
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>(64-14);
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   return g;
  }
  int add(U64 x,U64 sig=0){
   int&i=row[slot(x)];
   if(!i){
    i=++count;cells[i]={x,-1,0,sig};
    for(int b=0;b<4;b++){
     auto &w=first[b][(sig>>(b*13))&(J-1)];
     next[b][i]=w;w=i;
    }
   }
   return i;
  }
 } tables[2];"""
    assert old_cfg in c
    c = c.replace(old_cfg, new_cfg, 1)
    c = c.replace("int size=3840;\n double start=0.283,next=start;", f"int size=6000;\n double start={start_val},next=start;", 1)
    c = c.replace("if(z<505)tag[z]=r.next()&~(U64(J-1)<<((z&3)*12));", "if(z<505)tag[z]=r.next()&~(U64(J-1)<<((z&3)*13));", 1)
    c = c.replace("(from.sig>>(12*b))&(J-1)", "(from.sig>>(13*b))&(J-1)", 1)
    c = c.replace("net.solve(b,deadline,max(0,net.n-960));", f"net.solve(b,deadline,max(0,net.n-{mwin}));", 1)
    return c

def set_cut_post(code, cut_val=0.90):
    c = code.replace("double cutoff=.82;", f"double cutoff={cut_val};", 1)
    old_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }"""
    new_post = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.955,tm+TL*0.045));
    static Band w;
    int imps=w.apply(cur,rng,TL*.982);
    if(imps&&net.n&&elapsed()<TL*.986)net.solve(cur,TL*.992);
   }"""
    assert old_post in c
    return c.replace(old_post, new_post, 1)

# u1_low_lock: Reduce basin freezing (oldP 4->2, activeP 4->2, alive 1.29->0.65, prior .06->.03)
u1 = (BASE.replace("alive=1.29", "alive=0.65", 1)
          .replace("rare=13;activeP=4;oldP=4;GAP=6;coalP=5;", "rare=13;activeP=2;oldP=2;GAP=6;coalP=5;", 1)
          .replace("conf=1.5;prior=.06;", "conf=1.5;prior=.03;", 1))
assert u1 != BASE
write_and_check("u1_low_lock", u1)

# u2_band_net_edges: Pure net.p-guided Band (accurate survival + edgeFreq candidate boost + post-Band Trellis)
u2 = add_band_net_edges(BASE).replace(
    "w.apply(cur,rng,TL*.98);",
    "int imps=w.apply(cur,rng,TL*.98);if(imps&&net.n&&elapsed()<TL*.985)net.solve(cur,TL*.99);",
    1
)
write_and_check("u2_band_net_edges", u2)

# u3_tre6k_early20_cut88: 6K-ideal Trellis (start=0.20, mwin=1600) + cutoff=0.88
u3 = upgrade_trellis_6k(BASE, start_val=0.20, mwin=1600).replace("double cutoff=.82;", "double cutoff=.88;", 1)
write_and_check("u3_tre6k_early20_cut88", u3)

# u4_bandnet_pend60_cut90: net.p-guided Band + pEnd=0.60 + cutoff=0.90 + post-Band Trellis
u4 = set_cut_post(add_band_net_edges(BASE.replace("pEnd=0.747;", "pEnd=0.60;", 1)), 0.90)
write_and_check("u4_bandnet_pend60_cut90", u4)

# u5_tre6k_bandnet_cut90: 6K Trellis (start=0.20, mwin=1600) + net.p-guided Band + cutoff=0.90 + post-Band Trellis (0 pEnd change -> balanced!)
u5 = set_cut_post(add_band_net_edges(upgrade_trellis_6k(BASE, start_val=0.20, mwin=1600)), 0.90)
write_and_check("u5_tre6k_bandnet_cut90", u5)

# u6_tre6k_moremtre_bandnet_cut90: u5 + more frequent mid-anneal Trellis (step 0.085 -> 0.065)
u6 = u5.replace("nextMerge+=.085;", "nextMerge+=.065;", 1)
write_and_check("u6_tre6k_moremtre_bandnet_cut90", u6)

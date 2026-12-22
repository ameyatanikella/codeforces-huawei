#!/usr/bin/env python3
"""Batch 14 (100-case dev screen): Test initprice/pEnd cost-overpricing, braid/four ablation, origin=0.49 speed, cutoff=0.94, and clean fast stack."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()
OUT = "research/experiments/v39_fresh/batch14"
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

def add_cut94_post_tre(code):
    c = code.replace("double cutoff=.82;", "double cutoff=.94;", 1)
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
    if(net.n)net.solve(cur,min(TL*.965,tm+TL*0.028));
    static Band w;
    int imps=w.apply(cur,rng,TL*.984);
    if(imps&&net.n&&elapsed()<TL*.988)net.solve(cur,TL*.992);
   }"""
    assert old_ba in c and old_post in c
    return c.replace(old_ba, new_ba, 1).replace(old_post, new_post, 1)

# t1_initp35: Lower initprice 0.71 -> 0.35
t1 = BASE.replace("initprice=0.71", "initprice=0.35", 1)
assert t1 != BASE
write_and_check("t1_initp35", t1)

# t2_initp00: initprice = 0.0 (pure true objective from frac=0!)
t2 = BASE.replace("initprice=0.71", "initprice=0.0", 1)
assert t2 != BASE
write_and_check("t2_initp00", t2)

# t3_pend45_cut94: pEnd=0.45 + cutoff=0.94 + post-Band Trellis
t3 = add_cut94_post_tre(BASE.replace("pEnd=0.747;", "pEnd=0.45;", 1))
write_and_check("t3_pend45_cut94", t3)

# t4_no_braid_four: Disable braid, four, and pairCuts (OPbest=0 on 24/25 cases, frees ~6% CPU)
t4 = (BASE.replace("const int mode=1,width=4,bias=6;", "const int mode=0,width=4,bias=6;", 1)
          .replace("pairCuts(s,u);pairCuts(s,(u+1)%N);", "", 1))
assert t4 != BASE
write_and_check("t4_no_braid_four", t4)

# t5_orig49_cut94: Restore origin=0.49 (3x faster DEC 2-4) + cutoff=0.94 + post-Band Trellis
t5 = add_cut94_post_tre(BASE.replace("origin=.34;", "origin=.49;", 1))
write_and_check("t5_orig49_cut94", t5)

# t6_fast_pend55_cut94: Clean fast core (if(!depth)continue, skip k==k0, hoist slopes, fused turn, CSR prec) + pEnd=0.55 + cutoff=0.94 + Trellis start=0.35 + post-Band Trellis
t6 = add_cut94_post_tre(BASE.replace("pEnd=0.747;", "pEnd=0.55;", 1))
t6 = t6.replace("double start=0.283,next=start;", "double start=0.35,next=start;", 1)
# 1. Exact leaf dead-code skip in chainStep
old_leaf = """   if(gain>0){
    if(!precedenceBlock(s,h))continue;
    turn(s,w,h,p);return true;
   }
   // Treat one transition as provisional."""
new_leaf = """   if(gain>0){
    if(!precedenceBlock(s,h))continue;
    turn(s,w,h,p);return true;
   }
   if(!depth)continue;
   // Treat one transition as provisional."""
assert old_leaf in t6
t6 = t6.replace(old_leaf, new_leaf, 1)
# 2. Skip duplicate k1==k0 + hoist slopes in chainStep
t6 = t6.replace(
    "   for(int side=0;side<2;side++){\n    int k=side?k1:k0;\n    if(k==a||k==b)continue;",
    "   for(int side=0;side<2;side++){\n    int k=side?k1:k0;\n    if((side&&k==k0)||k==a||k==b)continue;",
    1
).replace(
    "int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];",
    "int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];const double qSlope=s.invQG*.001,cSlope=price*INV_B;",
    1
).replace(
    "double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;",
    "double rem=room+h.dGi*qSlope-.000002*h.dEi-h.dC*cSlope;",
    1
)
# 3. Fused turn
old_turn = """static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){
 if(w.freeAll){applyMove(s,m);return;}

 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];
 if(x<y){
  memcpy(t,p,sizeof(int)*x);memmove(p,p+x,sizeof(int)*y);memcpy(p+y,t,sizeof(int)*x);
 }else{
  memcpy(t,p+x,sizeof(int)*y);memmove(p+y,p,sizeof(int)*x);memcpy(p,t,sizeof(int)*y);
 }

 int was=w.total;
 w.total+=diff;
 ll o=s.PO[m.a],r=s.PP[m.a];
 for(int k=m.a;k<=m.c;k++){
  int v=s.p[k];auto&z=data0[v];s.pos[v]=k;
  s.PO[k+1]=o+=z.o;
  s.PP[k+1]=r+=z.p;
  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
  w.D[k]=b*max(0,max(l,h));
 }
 if(w.total){
  if(!was)fill(w.prefix+1,w.prefix+m.a+1,0);
  int start=w.prefix[m.a];
  for(int k=m.a;k<=m.c;k++)w.prefix[k+1]=start+=w.D[k];
  if(!was)fill(w.prefix+m.c+2,w.prefix+N+1,start);
  else if(diff)for(int k=m.c+2;k<=N;k++)w.prefix[k]+=diff;
 }
 s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
}"""
new_turn = """static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){
 if(w.freeAll){applyMove(s,m);return;}
 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b;
 if(x==1){int tmp=p[0];memmove(p,p+1,sizeof(int)*y);p[y]=tmp;}
 else if(y==1){int tmp=p[x];memmove(p+1,p,sizeof(int)*x);p[0]=tmp;}
 else{
  int t[505];
  if(x<y){memcpy(t,p,sizeof(int)*x);memmove(p,p+x,sizeof(int)*y);memcpy(p+y,t,sizeof(int)*x);}
  else{memcpy(t,p+x,sizeof(int)*y);memmove(p+y,p,sizeof(int)*x);memcpy(p,t,sizeof(int)*y);}
 }
 int was=w.total;
 w.total+=diff;
 ll o=s.PO[m.a],r=s.PP[m.a];
 int* __restrict__ sp=s.p.data();
 int* __restrict__ spos=s.pos.data();
 ll* __restrict__ sPO=s.PO.data();
 ll* __restrict__ sPP=s.PP.data();
 if(w.total){
  if(!was)memset(w.prefix+1,0,sizeof(int)*m.a);
  int start=w.prefix[m.a];
  for(int k=m.a;k<=m.c;k++){
   int v=sp[k];const auto&z=data0[v];spos[v]=k;
   sPO[k+1]=o+=z.o;sPP[k+1]=r+=z.p;
   int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
   int dk=b*(l>h?(l>0?l:0):(h>0?h:0));
   w.D[k]=dk;w.prefix[k+1]=start+=dk;
  }
  if(!was)fill(w.prefix+m.c+2,w.prefix+N+1,start);
  else if(diff)for(int k=m.c+2;k<=N;k++)w.prefix[k]+=diff;
 }else{
  for(int k=m.a;k<=m.c;k++){
   int v=sp[k];const auto&z=data0[v];spos[v]=k;
   sPO[k+1]=o+=z.o;sPP[k+1]=r+=z.p;
   w.LOK[k]=z.e-k;w.HIK[k]=k-z.l;w.weight[k]=w.multiplier[v];w.D[k]=0;
  }
 }
 s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
}"""
assert old_turn in t6
t6 = t6.replace(old_turn, new_turn, 1)
# 4. CSR precedenceBlock
decl = "static int succOff[505],predOff[505],TOTAL_ARCS=0;\nstatic vector<int>succFlat,predFlat;\n"
t6 = t6.replace("static vector<vector<int>>succ,pred;", "static vector<vector<int>>succ,pred;\n"+decl, 1)
old_prec = """static inline bool precedenceBlock(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 if(lenA<=lenB){
  for(int k=a;k<b;k++)for(int y:succ[s.p[k]]){
   int q=s.pos[y];
   if(q>=b&&q<=c)return false;
  }
 }
 else{
  for(int k=b;k<=c;k++)for(int x:pred[s.p[k]]){
   int q=s.pos[x];
   if(q>=a&&q<b)return false;
  }
 }
 return true;
}"""
new_prec = """static inline bool precedenceBlock(const State&s,const Move&m){
 if(!TOTAL_ARCS)return true;
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 const int* __restrict__ sp=s.p.data();
 const int* __restrict__ spos=s.pos.data();
 if(lenA<=lenB){
  const int* __restrict__ sf=succFlat.data();
  for(int k=a;k<b;k++){
   int v=sp[k],e0=succOff[v],e1=succOff[v+1];
   for(int e=e0;e<e1;e++){int q=spos[sf[e]];if(q>=b&&q<=c)return false;}
  }
 }else{
  const int* __restrict__ pf=predFlat.data();
  for(int k=b;k<=c;k++){
   int v=sp[k],e0=predOff[v],e1=predOff[v+1];
   for(int e=e0;e<e1;e++){int q=spos[pf[e]];if(q>=a&&q<b)return false;}
  }
 }
 return true;
}"""
assert old_prec in t6
t6 = t6.replace(old_prec, new_prec, 1)
old_read = """ for(int e=0;e<M;e++){
  int u=(int)readInt()-1,v=(int)readInt()-1;
  succ[u].push_back(v);
  pred[v].push_back(u);
 }"""
new_read = old_read + """
 TOTAL_ARCS=M;succOff[0]=predOff[0]=0;
 for(int i=0;i<N;i++){
  for(int y:succ[i])succFlat.push_back(y);succOff[i+1]=(int)succFlat.size();
  for(int x:pred[i])predFlat.push_back(x);predOff[i+1]=(int)predFlat.size();
 }"""
assert old_read in t6
t6 = t6.replace(old_read, new_read, 1)
write_and_check("t6_fast_pend55_cut94", t6)

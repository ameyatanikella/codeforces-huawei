import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# 1. Add HAS_PREC + flat CSR succ/pred!
csr_decls = """
static bool HAS_PREC = false;
static int succOff[506], predOff[506];
static vector<int> succFlat, predFlat;
static void buildPrecCSR() {
 HAS_PREC = false;
 succFlat.clear(); predFlat.clear();
 for (int i = 0; i < N; ++i) {
  succOff[i] = (int)succFlat.size();
  for (int v : succ[i]) succFlat.push_back(v);
  predOff[i] = (int)predFlat.size();
  for (int v : pred[i]) predFlat.push_back(v);
 }
 succOff[N] = (int)succFlat.size();
 predOff[N] = (int)predFlat.size();
 HAS_PREC = !succFlat.empty();
}
"""
assert "static inline bool precedenceBlock(" in src
src = src.replace("static inline bool precedenceBlock(", csr_decls + "\nstatic inline bool precedenceBlock(", 1)

old_pb = """static inline bool precedenceBlock(const State&s,const Move&m){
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
new_pb = """static inline bool precedenceBlock(const State&s,const Move&m){
 if(!HAS_PREC)return true;
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 const int*p=s.p.data(),*pos=s.pos.data();
 if(lenA<=lenB){
  const int*adj=succFlat.data();
  for(int k=a;k<b;k++){
   int u=p[k];
   for(int e=succOff[u],ee=succOff[u+1];e<ee;++e){
    int q=pos[adj[e]];
    if(q>=b&&q<=c)return false;
   }
  }
 }
 else{
  const int*adj=predFlat.data();
  for(int k=b;k<=c;k++){
   int u=p[k];
   for(int e=predOff[u],ee=predOff[u+1];e<ee;++e){
    int q=pos[adj[e]];
    if(q>=a&&q<b)return false;
   }
  }
 }
 return true;
}"""
assert old_pb in src
src = src.replace(old_pb, new_pb, 1)

old_ps = """static inline bool precedenceSwap(const State&s,const Move&m){
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];"""
new_ps = """static inline bool precedenceSwap(const State&s,const Move&m){
 if(!HAS_PREC)return true;
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];"""
assert old_ps in src
src = src.replace(old_ps, new_ps, 1)

old_fp = """static inline bool fourPrec(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;"""
new_fp = """static inline bool fourPrec(const State&s,const Move&m){
 if(!HAS_PREC)return true;
 int a=m.a,b=m.b,c=m.j,d=m.c+1;"""
assert old_fp in src
src = src.replace(old_fp, new_fp, 1)

# Call buildPrecCSR right after propagateWindows()
assert "propagateWindows();" in src
src = src.replace("propagateWindows();", "propagateWindows();\n buildPrecCSR();", 1)

# 2. Exact 16-slot block summary in WindowPenalty!
old_wp = """ alignas(32) int16_t LOK[528],HIK[528],weight[528];
 void adjust(const State&s){
  for(int k=0;k<N;++k){
   int&w=multiplier[s.p[k]];
   w=clamp(w+(D[k]?2:-1),4,20);
  }
  init(s);
  for(int k=0;k<N;++k)prefix[k+1]=prefix[k]+D[k];
  total=prefix[N];
 }
 static int distance(int v,int k){
  return max({
   0,lo[v]-k,k-hi[v]
  }
  );
 }
 void refresh(const State&s,int k){
  int v=s.p[k];
  LOK[k]=lo[v]-k;
  HIK[k]=k-hi[v];
  weight[k]=multiplier[v];
  D[k]=weight[k]*distance(v,k);
 }
 void init(const State&s){
  for(int k=0;k<N;++k)refresh(s,k);
 }
 int before(const Move&m)const{
  return total?prefix[m.c+1]-prefix[m.a]:0;
 }
 template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  for(int j0=from;j0<=to;j0+=16){
   int mx=0,sum=0;
   if(j0+15<=to){
    for(int j=j0;j<j0+16;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }else{
    for(int j=j0;j<=to;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }
   if(mx>8)return false;
   diff+=sum;
   if(reject(diff))return false;
  }
  return true;
 }
 template<class Reject>int delta(const State&s,const Move&m,int old,Reject reject)const{
  if(freeAll)return 0;
  const int a=m.a,b=m.b,c=m.c;
  if(m.type==2){
   int j=m.j,d=c+1,z=-old;
   if(!run(a,b-1,d-b,z,reject)||!run(j,c,a-j,z,reject)||!run(b,j-1,d-j-b+a,z,reject))return forbidden;
   return z;
  }
  if(m.type){
   int x=s.p[a],y=s.p[c],u=distance(x,c),v=distance(y,a);
   if(max(u,v)>8)return forbidden;
   return weight[a]*u+weight[c]*v-D[a]-D[c];
  }
  int diff=-old;
  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  return diff;
 }
 void update(const State&s,const Move&m,int diff){
  if(freeAll)return;
  const int was=total;
  total+=diff;
  const int a=m.a,c=m.c;
  if(m.type==1){
   refresh(s,a);
   refresh(s,c);
  }
  else for(int k=a;k<=c;++k)refresh(s,k);
  // Only the changed interval requires a serial prefix calculation.
  // Every later prefix differs from its old value by exactly diff.
  if(total){
   for(int k=was?a:0;k<=(was?c:N-1);++k)prefix[k+1]=prefix[k]+D[k];
   if(was&&diff)for(int k=c+2;k<=N;k++)prefix[k]+=diff;
  }
 }"""

new_wp = """ alignas(32) int16_t LOK[528],HIK[528],weight[528];
 alignas(32) int16_t bLO[34],bHI[34];
 void syncBlock(int g){
  int l=g<<4, r=min(N,l+16);
  int16_t ml=-30000, mh=-30000;
  for(int j=l;j<r;++j){ ml=max(ml,LOK[j]); mh=max(mh,HIK[j]); }
  bLO[g]=ml; bHI[g]=mh;
 }
 void syncBlocks(int a,int c){
  for(int g=(a>>4), ge=(c>>4); g<=ge; ++g) syncBlock(g);
 }
 void adjust(const State&s){
  for(int k=0;k<N;++k){
   int&w=multiplier[s.p[k]];
   w=clamp(w+(D[k]?2:-1),4,20);
  }
  init(s);
  for(int k=0;k<N;++k)prefix[k+1]=prefix[k]+D[k];
  total=prefix[N];
 }
 static int distance(int v,int k){
  return max({
   0,lo[v]-k,k-hi[v]
  }
  );
 }
 void refresh(const State&s,int k){
  int v=s.p[k];
  LOK[k]=lo[v]-k;
  HIK[k]=k-hi[v];
  weight[k]=multiplier[v];
  D[k]=weight[k]*distance(v,k);
 }
 void init(const State&s){
  for(int k=0;k<N;++k)refresh(s,k);
  syncBlocks(0, max(0, N-1));
 }
 int before(const Move&m)const{
  return total?prefix[m.c+1]-prefix[m.a]:0;
 }
 template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  if(from>to)return true;
  int g=from>>4, ge=to>>4;
  // Partial first block if not aligned or single block
  if((from&15)!=0 || g==ge){
   if(bLO[g]>sh || bHI[g]>-sh){
    int r=min(to,(g<<4)+15), mx=0, sum=0;
    for(int j=from;j<=r;++j){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh)); mx=max(mx,w); sum+=w*weight[j];
    }
    if(mx>8)return false;
    diff+=sum;
    if(reject(diff))return false;
   }
   if(g==ge)return true;
   ++g;
  }
  // Full 16-element aligned blocks
  int gFullEnd = ((to+1)>>4) - 1;
  for(; g<=gFullEnd; ++g){
   int16_t ml=bLO[g], mh=bHI[g];
   if(ml<=sh && mh<=-sh) continue;
   if(ml-sh>8 || mh+sh>8) return false;
   int j0=g<<4, sum=0;
   for(int j=j0;j<j0+16;++j){
    int w=max(0,max(LOK[j]-sh,HIK[j]+sh)); sum+=w*weight[j];
   }
   diff+=sum;
   if(reject(diff))return false;
  }
  // Partial tail block
  if(g<=ge){
   if(bLO[g]>sh || bHI[g]>-sh){
    int j0=g<<4, mx=0, sum=0;
    for(int j=j0;j<=to;++j){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh)); mx=max(mx,w); sum+=w*weight[j];
    }
    if(mx>8)return false;
    diff+=sum;
    if(reject(diff))return false;
   }
  }
  return true;
 }
 template<class Reject>int delta(const State&s,const Move&m,int old,Reject reject)const{
  if(freeAll)return 0;
  const int a=m.a,b=m.b,c=m.c;
  if(m.type==2){
   int j=m.j,d=c+1,z=-old;
   if(!run(a,b-1,d-b,z,reject)||!run(j,c,a-j,z,reject)||!run(b,j-1,d-j-b+a,z,reject))return forbidden;
   return z;
  }
  if(m.type){
   int x=s.p[a],y=s.p[c],u=distance(x,c),v=distance(y,a);
   if(max(u,v)>8)return forbidden;
   return weight[a]*u+weight[c]*v-D[a]-D[c];
  }
  int diff=-old;
  // Check the shorter (larger-shift) segment first! 100% identical result.
  if(b-a <= c-b+1){
   if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  }else{
   if(!run(b,c,a-b,diff,reject)||!run(a,b-1,c-b+1,diff,reject))return forbidden;
  }
  return diff;
 }
 void update(const State&s,const Move&m,int diff){
  if(freeAll)return;
  const int was=total;
  total+=diff;
  const int a=m.a,c=m.c;
  if(m.type==1){
   refresh(s,a);
   refresh(s,c);
   syncBlock(a>>4);
   if((c>>4)!=(a>>4))syncBlock(c>>4);
  }
  else{
   for(int k=a;k<=c;++k)refresh(s,k);
   syncBlocks(a,c);
  }
  if(total){
   for(int k=was?a:0;k<=(was?c:N-1);++k)prefix[k+1]=prefix[k]+D[k];
   if(was&&diff)for(int k=c+2;k<=N;k++)prefix[k]+=diff;
  }
 }"""
assert old_wp in src
src = src.replace(old_wp, new_wp, 1)

# Also update bLO/bHI inside turn()!
old_turn_tail = """  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
  w.D[k]=b*max(0,max(l,h));
 }"""
new_turn_tail = """  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];
  w.D[k]=b*max(0,max(l,h));
 }
 w.syncBlocks(m.a, m.c);"""
assert old_turn_tail in src
src = src.replace(old_turn_tail, new_turn_tail, 1)

# 3. Early-reject inside chainStep's w.delta call!
old_cs_w = """   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
new_cs_w = """   auto rejC=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rejC);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
assert old_cs_w in src
src = src.replace(old_cs_w, new_cs_w, 1)

# Save clean version (without stderr print) for fake_clock equivalence check
open("research/experiments/v39_fresh/v38_fast_clean.cpp", "w").write(src)
# Save version with iter print for throughput benchmark
src_p = src.replace(" closeWindows();\n offerBest(s);", ' closeWindows();\n offerBest(s);\n if(mainPass) fprintf(stderr, "iters=%ld acc=%ld t=%.3fs\\n", iters, accepted, elapsed()-start);', 1)
open("research/experiments/v39_fresh/v38_fast_bench.cpp", "w").write(src_p)

subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/v38_fast_bench.cpp", "-o", "research/experiments/v39_fresh/v38_fast_bench"])
subprocess.check_call(["g++", "-O2", "-std=c++23", "research/experiments/v39_fresh/v38_fast_bench.cpp", "-o", "research/experiments/v39_fresh/v38_fast_bench_o2"])
print("Compiled v38_fast_bench OK!")

# 1. Bit-for-bit equivalence check under fake_clock.py!
subprocess.check_call(["python3", "research/experiments/v50/fake_clock.py", "research/sources/former_names/solver_v38_original.cpp", "research/experiments/v39_fresh/fc_orig.cpp"])
subprocess.check_call(["python3", "research/experiments/v50/fake_clock.py", "research/experiments/v39_fresh/v38_fast_clean.cpp", "research/experiments/v39_fresh/fc_fast.cpp"])
subprocess.check_call(["g++", "-O3", "-std=c++23", "research/experiments/v39_fresh/fc_orig.cpp", "-o", "research/experiments/v39_fresh/fc_orig"])
subprocess.check_call(["g++", "-O3", "-std=c++23", "research/experiments/v39_fresh/fc_fast.cpp", "-o", "research/experiments/v39_fresh/fc_fast"])

for f in ["p03_s00_N497", "p10_s00_N497", "p23_s00_N497", "p12_s00_N450", "p15_s00_N493"]:
    inp = f"bin/cf_local/cases/s1217a/{f}.in"
    env = {"ROUTE_TL": "2.0", "ROUTE_RNG": "12345", "FAKE_STEP": "0.0005"}
    o1 = subprocess.check_output(["research/experiments/v39_fresh/fc_orig"], stdin=open(inp), env=env)
    o2 = subprocess.check_output(["research/experiments/v39_fresh/fc_fast"], stdin=open(inp), env=env)
    print(f"  fake_clock {f}: {'IDENTICAL' if o1 == o2 else 'DIFF!!'}")

# 2. Measure iteration speedup!
for tag, binp in [("O3-native", "research/experiments/v39_fresh/v38_fast_bench"),
                  ("O2-plain ", "research/experiments/v39_fresh/v38_fast_bench_o2")]:
    print(f"=== FAST {tag} ===")
    for f in ["p03_s00_N497", "p10_s00_N497", "p23_s00_N497", "p12_s00_N450"]:
        p = subprocess.run([binp], stdin=open(f"bin/cf_local/cases/s1217a/{f}.in"),
                           env={"ROUTE_TL": "2.0", "ROUTE_RNG": "12345"}, capture_output=True, text=True)
        print(f"  {f}: {p.stderr.strip()}")

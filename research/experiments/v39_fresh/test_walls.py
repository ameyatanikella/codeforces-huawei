import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read()

# Add global env knobs right after `static double INV_B=1.0;`
knobs = """static double INV_B=1.0;
static int W_MX = 8;        // max window violation cap (default 8)
static int W_COAL = 16;     // max coalition chain length (default 16)
static int W_FWIDTH = 4;    // four/braid width (default 4)
static int W_GRATE = 256;   // heatBath period (default 256)
static int W_LENG = 7;      // heatBath lenG (default 7)
static int W_KEEPG = 5;     // heatBath keepG (default 5)
static double W_T0M = 1.0;  // T0 multiplier
static double W_ADJMAX = 1.0; // adj upper clamp
static int W_SHORT = 0;     // override shortlist if > 0
static int W_CHAINMV = 0;   // every W_CHAINMV iters, try whole-chain heatBath or equal-len chain swap
"""
assert "static double INV_B=1.0;" in src
src = src.replace("static double INV_B=1.0;", knobs, 1)

# Init knobs in main right after `const double TL=`
init_code = """const double TL=atof(envs("ROUTE_TL","4.75"));
 W_MX = atoi(envs("W_MX", "8"));
 W_COAL = atoi(envs("W_COAL", "16"));
 W_FWIDTH = atoi(envs("W_FWIDTH", "4"));
 W_GRATE = atoi(envs("W_GRATE", "256"));
 W_LENG = atoi(envs("W_LENG", "7"));
 W_KEEPG = atoi(envs("W_KEEPG", "5"));
 W_T0M = atof(envs("W_T0M", "1.0"));
 W_ADJMAX = atof(envs("W_ADJMAX", "1.0"));
 W_SHORT = atoi(envs("W_SHORT", "0"));
 W_CHAINMV = atoi(envs("W_CHAINMV", "0"));
"""
assert 'const double TL=atof(envs("ROUTE_TL","4.75"));' in src
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_code, 1)

# Wire W_MX
assert "if(mx>8)return false;" in src
src = src.replace("if(mx>8)return false;", "if(mx>W_MX)return false;")
assert "if(max(u,v)>8)return forbidden;" in src
src = src.replace("if(max(u,v)>8)return forbidden;", "if(max(u,v)>W_MX)return forbidden;")
assert "if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;" in src
src = src.replace(
    "if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;",
    "if(side?(x+int(left)<lo[v]-W_MX||x+int(left)>hi[v]+W_MX):(y-int(left)<lo[u]-W_MX||y-int(left)>hi[u]+W_MX))return false;"
)
assert "if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;" in src
src = src.replace(
    "if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;",
    "if(side?WindowPenalty::distance(v,i-(i>j))>W_MX:WindowPenalty::distance(u,j-(i<=j))>W_MX)return false;"
)
assert "if(d>8)return false;" in src
src = src.replace("if(d>8)return false;", "if(d>W_MX)return false;")

# Wire W_COAL
assert "if(i+1==N||ev[i]<thr||i-start+1>=16||!rng.range(16)){" in src
src = src.replace("if(i+1==N||ev[i]<thr||i-start+1>=16||!rng.range(16)){", "if(i+1==N||ev[i]<thr||i-start+1>=W_COAL||!rng.range(W_COAL)){")

# Wire W_FWIDTH, W_GRATE, W_LENG, W_KEEPG, W_T0M, W_ADJMAX, W_SHORT
assert "const int mode=1,width=4,bias=6;" in src
src = src.replace("const int mode=1,width=4,bias=6;", "const int mode=1,width=W_FWIDTH,bias=6;")
assert "const int chance=8, GRate=256;" in src
src = src.replace("const int chance=8, GRate=256;", "const int chance=8, GRate=W_GRATE;")
assert "therm=1.18;baseNoise=1;lenG=7;keepG=5;" in src
src = src.replace("therm=1.18;baseNoise=1;lenG=7;keepG=5;", "therm=1.18;baseNoise=1;lenG=W_LENG;keepG=W_KEEPG;")
assert "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);" in src
src = src.replace("double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);", "double T0=adapt?scale*(mainPass?0.38*W_T0M:0.135):heat*estimateT0(s,rng,1);")
assert "adj=clamp(adj+step,-1.8,1.0);" in src
src = src.replace("adj=clamp(adj+step,-1.8,1.0);", "adj=clamp(adj+step,-1.8,W_ADJMAX);")
assert "const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);" in src
src = src.replace("const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);", "const unsigned shortlist=N<50?0u:(W_SHORT>0?(unsigned)W_SHORT:(4*arcs<N?6:13));")

# Add a dedicated large-chain equal-swap & chain-relocate move when W_CHAINMV > 0
chain_mv_fn = """
static bool chainMacro(const State&s,RNG&r,Move&m,double invT,double price,double pressure,double&carry){
 // 50% equal-length large block swap (0 shift on middle -> window-friendly!), 50% full-coalition heatBath
 if(r.range(2)==0){
  int a = r.range(N);
  int len = coalFwd[s.p[a]];
  if(len < 2 || len > 32) len = 2 + r.range(min(24, N/4));
  if(a + len >= N) return false;
  // Pick partner block of SAME length at another position
  int bestC = -1; double bestV = -1e99; ll bestDC = 0; int bestDG = 0, bestDE = 0;
  double T = 1.0 / invT;
  for(int t=0; t<16; ++t){
   int c = r.range(N - len + 1);
   if(abs(c - a) <= len) continue;
   int A = min(a, c), C = max(a, c), B = A + len, D = C + len;
   // Quick window check on endpoints
   if(WindowPenalty::distance(s.p[A], C) > W_MX || WindowPenalty::distance(s.p[C], A) > W_MX) continue;
   auto cross = [&](int i, int j, int& dg, int& de){
    int x=s.at(i-1), y=s.at(j-1), v=s.at(i), w=s.at(j);
    uint32_t l=sr(x,v), h=sr(y,w), t1=sr(x,w), z=sr(y,v);
    dg += int((t1&131071)+(z&131071))-int((l&131071)+(h&131071));
    de += int((t1>>17)+(z>>17))-int((l>>17)+(h>>17));
   };
   int dg = 0, de = 0;
   cross(A, C, dg, de); cross(B, D, dg, de);
   ll dC = (s.PO[D]-s.PO[B])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B])*(s.PO[C]-s.PO[A]);
   double v = dg*s.invQG*.001 - de*2e-6 - price*INV_B*dC + shock[r.next()&65535]*T;
   if(v > bestV){ bestV = v; bestC = c; bestDC = dC; bestDG = dg; bestDE = de; }
  }
  if(bestC < 0) return false;
  int A = min(a, bestC), C = max(a, bestC), B = A + len, D = C + len;
  m.type = 2; m.a = A; m.b = B; m.j = C; m.c = D - 1;
  m.dC = bestDC; m.dGi = bestDG; m.dEi = bestDE;
  carry = -1;
  return true;
 } else {
  // Full coalition block heatBath (can move blocks up to length 32 anywhere!)
  int a = r.range(N);
  int len = coalFwd[s.p[a]];
  if(len < 2) len = 2 + r.range(min(20, N - a));
  len = min(len, N - a);
  int b = a + len, x = s.p[a], y = s.p[b-1], lo0 = 0, hi0 = N - len;
  for(int i=a;i<b;i++){
   int u=s.p[i];
   lo0=max(lo0,lo[u]-i+a-W_MX); hi0=min(hi0,hi[u]-i+a+W_MX);
   for(int v:pred[u])if(s.pos[v]<a)lo0=max(lo0,s.pos[v]+1);
   for(int v:succ[u])if(s.pos[v]>=b)hi0=min(hi0,s.pos[v]-len);
  }
  lo0 = max(lo0, 0); hi0 = min(hi0, N - len);
  if(lo0 > hi0) return false;
  int l=s.at(a-1), h=s.at(b);
  auto value=[&](int i,int j){uint32_t z=sr(i,j);return int(z&131071)*s.invQG*.001-int(z>>17)*2.e-6;};
  double alpha=price*INV_B*(s.PP[b]-s.PP[a]), beta0=price*INV_B*(s.PO[b]-s.PO[a]);
  double c0=value(l,x)+value(y,h)-value(l,h)-alpha*s.PO[a]+beta0*s.PP[a];
  unsigned mask=r.next()&65535; double T=therm/invT, ss=0;
  int pos=-1; double best=c0+T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8);
  for(int k=lo0;k<=hi0+len;k++){
   if((k>=a&&k<=b)||(k<a?k:k-len)<lo0||(k<a?k:k-len)>hi0)continue;
   int i=s.at(k-1), j=s.at(k);
   double z=value(i,x)+value(y,j)-value(i,j)-alpha*s.PO[k]+beta0*s.PP[k];
   double nx=shock[(mask+k)&65535]*T;
   if(z+nx>best) best=z+nx, pos=k, ss=nx;
  }
  if(pos<0) return false;
  m.type=0; m.a=min(a,pos); m.c=max(b,pos)-1; m.b=pos<a?a:b; deltaBlock(s,m);
  carry=max(0.,ss); return true;
 }
}
"""
assert "static bool heatBath(" in src
src = src.replace("static bool heatBath(", chain_mv_fn + "\nstatic bool heatBath(", 1)
assert "if(shortlist&&iters%GRate==0){" in src
src = src.replace(
    "if(shortlist&&iters%GRate==0){",
    "if(shortlist&&W_CHAINMV>0&&iters%W_CHAINMV==127){if(!chainMacro(s,rng,m,invT,price,soft?pressure:0,carry))continue;}else if(shortlist&&iters%GRate==0){",
    1
)

open("research/experiments/v39_fresh/solver_walls.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v39_fresh/solver_walls.cpp", "-o", "research/experiments/v39_fresh/solver_walls"])
print("Compiled solver_walls OK!")

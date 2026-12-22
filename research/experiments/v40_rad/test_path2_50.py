import subprocess, os, glob, math
from concurrent.futures import ThreadPoolExecutor

src = open("research/sources/former_names/solver_v39b.cpp").read().replace("\r\n", "\n")

# Apply 100%-exact speedups (csr + rejh + wpsimd + alignas(32)) + env knobs V_NOBRAID and V_CUT!
src = src.replace("static vector<vector<int>>succ,pred;", """static vector<vector<int>>succ,pred;
static bool HAS_PREC=false;
static int succOff[506],predOff[506];
static vector<int>succFlat,predFlat;
static void buildPrecCSR(){
 HAS_PREC=false;succFlat.clear();predFlat.clear();
 for(int u=0;u<N;++u){
  succOff[u]=(int)succFlat.size();for(int v:succ[u])succFlat.push_back(v);
  predOff[u]=(int)predFlat.size();for(int v:pred[u])predFlat.push_back(v);
  if(!succ[u].empty())HAS_PREC=true;
 }
 succOff[N]=(int)succFlat.size();predOff[N]=(int)predFlat.size();
}""", 1)
src = src.replace(" propagateWindows();", " propagateWindows();\n buildPrecCSR();", 1)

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
 const int* __restrict__ sp=s.p.data();const int* __restrict__ spos=s.pos.data();
 if(lenA<=lenB){
  const int* __restrict__ sf=succFlat.data();const unsigned span=(unsigned)(c-b);
  for(int k=a;k<b;++k){int u=sp[k],e=succOff[u+1];for(int i=succOff[u];i<e;++i)if((unsigned)(spos[sf[i]]-b)<=span)return false;}
 }else{
  const int* __restrict__ pf=predFlat.data();const unsigned span=(unsigned)(b-1-a);
  for(int k=b;k<=c;++k){int u=sp[k],e=predOff[u+1];for(int i=predOff[u];i<e;++i)if((unsigned)(spos[pf[i]]-a)<=span)return false;}
 }
 return true;
}"""
assert old_pb in src
src = src.replace(old_pb, new_pb, 1)

old_ps = """static inline bool precedenceSwap(const State&s,const Move&m){
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];
 for(int z:succ[x]){
  int q=s.pos[z];
  if(q>p1&&q<=p2)return false;
 }
 for(int z:pred[y]){
  int q=s.pos[z];
  if(q>=p1&&q<p2)return false;
 }
 return true;
}"""
new_ps = """static inline bool precedenceSwap(const State&s,const Move&m){
 if(!HAS_PREC)return true;
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];
 const int* __restrict__ spos=s.pos.data();
 {const int* __restrict__ sf=succFlat.data();int e=succOff[x+1];unsigned span=(unsigned)(p2-p1-1);
  for(int i=succOff[x];i<e;++i)if((unsigned)(spos[sf[i]]-(p1+1))<=span)return false;}
 {const int* __restrict__ pf=predFlat.data();int e=predOff[y+1];unsigned span=(unsigned)(p2-1-p1);
  for(int i=predOff[y];i<e;++i)if((unsigned)(spos[pf[i]]-p1)<=span)return false;}
 return true;
}"""
assert old_ps in src
src = src.replace(old_ps, new_ps, 1)

old_run = """ template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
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
 }"""
new_run = """ template<class Reject>inline bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  const int16_t* __restrict__ lk=LOK;
  const int16_t* __restrict__ hk=HIK;
  const int16_t* __restrict__ wt=weight;
  const int16_t sh16=(int16_t)sh;
  if(!total){
   const int16_t* __restrict__ arr=sh>0?hk:lk;
   const int16_t off=sh>0?sh16:(int16_t)(-sh16);
   for(int j0=from;j0<=to;j0+=16){
    int16_t mx=0,sum=0;
    if(j0+15<=to){
     for(int j=j0;j<j0+16;++j){
      int16_t v=(int16_t)(arr[j]+off);
      int16_t w=v>0?v:(int16_t)0;
      mx=w>mx?w:mx;sum=(int16_t)(sum+w*wt[j]);
     }
    }else{
     for(int j=j0;j<=to;++j){
      int16_t v=(int16_t)(arr[j]+off);
      int16_t w=v>0?v:(int16_t)0;
      mx=w>mx?w:mx;sum=(int16_t)(sum+w*wt[j]);
     }
    }
    if(mx>8)return false;
    diff+=sum;
    if(reject(diff))return false;
   }
   return true;
  }
  for(int j0=from;j0<=to;j0+=16){
   int16_t mx=0,sum=0;
   if(j0+15<=to){
    for(int j=j0;j<j0+16;++j){
     int16_t a=(int16_t)(lk[j]-sh16),b=(int16_t)(hk[j]+sh16);
     int16_t v=a>b?a:b;int16_t w=v>0?v:(int16_t)0;
     mx=w>mx?w:mx;sum=(int16_t)(sum+w*wt[j]);
    }
   }else{
    for(int j=j0;j<=to;++j){
     int16_t a=(int16_t)(lk[j]-sh16),b=(int16_t)(hk[j]+sh16);
     int16_t v=a>b?a:b;int16_t w=v>0?v:(int16_t)0;
     mx=w>mx?w:mx;sum=(int16_t)(sum+w*wt[j]);
    }
   }
   if(mx>8)return false;
   diff+=sum;
   if(reject(diff))return false;
  }
  return true;
 }"""
assert old_run in src
src = src.replace(old_run, new_run, 1)

old_cs = """   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
new_cs = """   auto rejH=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rejH);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
assert old_cs in src
src = src.replace(old_cs, new_cs, 1)

# Env knobs V_NOBRAID and V_CUT
assert "const int mode=1,width=4,bias=6;" in src
src = src.replace("const int mode=1,width=4,bias=6;",
                  "const int mode=atoi(envs(\"V_NOBRAID\",\"0\"))?0:1,width=4,bias=6;", 1)
src = src.replace("rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);",
                  "rerank(s,(u+1)%N);if(mode){pairCuts(s,u);pairCuts(s,(u+1)%N);}", 1)
src = src.replace("double cutoff=.82;",
                  "double cutoff=atof(envs(\"V_CUT\",\"0.82\"));", 1)

open("research/experiments/v40_rad/v40_p2.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v40_rad/v40_p2.cpp", "-o", "/tmp/v40_p2"])

# 50 cases: s00 + s01 across ALL 25 profiles!
cases = sorted(glob.glob("bin/cf_local/cases/s1217a/p*_s00_*.in") + glob.glob("bin/cf_local/cases/s1217a/p*_s01_*.in"))
arms = [
    ("v39b",     "bin/v39b_packed", {}),
    ("exact",    "/tmp/v40_p2",     {}),
    ("nobraid",  "/tmp/v40_p2",     {"V_NOBRAID": "1"}),
    ("cut88",    "/tmp/v40_p2",     {"V_CUT": "0.885"}),
    ("all",      "/tmp/v40_p2",     {"V_NOBRAID": "1", "V_CUT": "0.885"}),
]

def run_one(f, an, binp, aenv):
    bn = os.path.basename(f)[:-3]
    env = {"ROUTE_TL": "2.0", "ROUTE_RNG": "12345"}
    env.update(aenv)
    out = subprocess.check_output([binp], stdin=open(f), env=env, text=True)
    tf = f"/tmp/p2_{bn}_{an}.out"
    open(tf, "w").write(out)
    sc = subprocess.check_output(["bin/scorer", f, tf], text=True)
    assert "valid: yes" in sc, f"INVALID {bn} {an}"
    return float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])

jobs = [(f, an, bp, ae) for f in cases for an, bp, ae in arms]
with ThreadPoolExecutor(max_workers=6) as ex:
    futs = [((f, an), ex.submit(run_one, f, an, bp, ae)) for f, an, bp, ae in jobs]
    res = {k: fut.result() for k, fut in futs}

profs = sorted(set(os.path.basename(f).split("_")[0] for f in cases))
print(f"{'prof':4s} | {'v39b':>8s} | {'exact':>8s} | {'nobraid':>8s} | {'cut88':>8s} | {'all':>8s}")
print("-" * 58)
tot = {an: 0.0 for an, _, _ in arms}
diffs = {an: [] for an, _, _ in arms}
for p in profs:
    fs = [f for f in cases if os.path.basename(f).startswith(p + "_")]
    m = {an: sum(res[(f, an)] for f in fs) / len(fs) for an, _, _ in arms}
    for an in tot: tot[an] += m[an]
    for f in fs:
        b = res[(f, "v39b")]
        for an, _, _ in arms: diffs[an].append(res[(f, an)] - b)
    print(f"{p:4s} | {m['v39b']:8.4f} | {m['exact']-m['v39b']:+8.4f} | {m['nobraid']-m['v39b']:+8.4f} | {m['cut88']-m['v39b']:+8.4f} | {m['all']-m['v39b']:+8.4f}")
print("-" * 58)
print(f"{'SUM':4s} | {tot['v39b']:8.4f} | {tot['exact']-tot['v39b']:+8.4f} | {tot['nobraid']-tot['v39b']:+8.4f} | {tot['cut88']-tot['v39b']:+8.4f} | {tot['all']-tot['v39b']:+8.4f}")
for an in ["exact", "nobraid", "cut88", "all"]:
    ds = diffs[an]; n = len(ds); mn = sum(ds)/n
    sd = math.sqrt(sum((x-mn)**2 for x in ds)/(n-1))
    se25 = 25 * sd / math.sqrt(n)
    w = sum(x > 1e-9 for x in ds); l = sum(x < -1e-9 for x in ds)
    print(f"  {an:8s}: per25={25*mn:+.4f} +/- {se25:.4f} (SE)  W/L/T={w}/{l}/{n-w-l}")

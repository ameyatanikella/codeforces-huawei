import subprocess, time, os

# Build 100% deterministic fake_clock versions of each optimization so EVERY variant executes the EXACT SAME trace!
subprocess.check_call(["python3", "research/experiments/v50/fake_clock.py", "research/sources/former_names/solver_v39b.cpp", "/tmp/det_base.cpp"])
base_det = open("/tmp/det_base.cpp").read()

# Import the exact patchers from bench_opts.py cleanly
def p_csr(s):
    s = s.replace("static vector<vector<int>>succ,pred;", """static vector<vector<int>>succ,pred;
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
    s = s.replace(" propagateWindows();", " propagateWindows();\n buildPrecCSR();", 1)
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
    assert old_pb in s
    return s.replace(old_pb, new_pb, 1)

def p_rejh(s):
    old_cs = """   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
    new_cs = """   auto rejH=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rejH);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
    assert old_cs in s
    return s.replace(old_cs, new_cs, 1)

def p_wpsimd(s):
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
    assert old_run in s
    return s.replace(old_run, new_run, 1)

def p_unroll(s):
    return s.replace('#pragma GCC optimize("O3")', '#pragma GCC optimize("O3,unroll-loops")', 1)

variants = [
    ("base", lambda s: s),
    ("csr", p_csr),
    ("rejh", p_rejh),
    ("wpsimd", p_wpsimd),
    ("combo", lambda s: p_wpsimd(p_rejh(p_csr(s)))),
    ("combo_unr", lambda s: p_unroll(p_wpsimd(p_rejh(p_csr(s))))),
]

for name, fn in variants:
    p = f"/tmp/det_{name}.cpp"
    open(p, "w").write(fn(base_det))
    subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", p, "-o", f"/tmp/det_{name}"])

profs = ["p03_s00_N497", "p10_s00_N497", "p12_s00_N450", "p23_s00_N497"]
env = {"ROUTE_TL": "2.0", "ROUTE_RNG": "12345", "FAKE_STEP": "0.0001"} # ~16k fake ticks = ~4M iters!

print("=== 100% DETERMINISTIC IDENTICAL-TRACE TIMING (Mac Clang -O3 -march=native) ===")
print(f"{'case':14s} | " + " | ".join(f"{n:>9s}" for n, _ in variants[:5]))
print("-" * 72)
for prof in profs:
    f = f"bin/cf_local/cases/s1217a/{prof}.in"
    ts = {}; outs = {}
    for n, _ in variants[:5]:
        t0 = time.perf_counter()
        outs[n] = subprocess.check_output([f"/tmp/det_{n}"], stdin=open(f), env=env)
        ts[n] = time.perf_counter() - t0
        assert outs[n] == outs["base"], f"MISMATCH on {prof} {n}!"
    b = ts["base"]
    print(f"{prof:14s} | {b:8.3f}s | " + " | ".join(f"{b/ts[n]:8.3f}x" for n, _ in variants[1:5]))

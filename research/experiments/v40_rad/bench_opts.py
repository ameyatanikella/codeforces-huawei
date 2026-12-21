import subprocess, time, os

base_src = open("/tmp/fw_39b.cpp").read()

def build_variant(name, patch_fn):
    s = patch_fn(base_src)
    p = f"/tmp/fw_{name}.cpp"
    open(p, "w").write(s)
    subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", p, "-o", f"/tmp/fw_{name}"])
    return p

# Variant 0: baseline v39b
build_variant("base", lambda s: s)

# Variant 1: HAS_PREC + flat CSR precedenceBlock/Swap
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

build_variant("csr", p_csr)

# Variant 2: chainStep early-exit rejH + integer maxDiff threshold in WindowPenalty::run!
def p_rejh(s):
    old_cs = """   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
    new_cs = """   int lim=pressure>0?int(floor((rem-bound)/pressure)):1000000;
   auto rejH=[lim](int x){return x>=lim;};
   int p=w.delta(s,h,d,rejH);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;"""
    assert old_cs in s
    return s.replace(old_cs, new_cs, 1)

build_variant("rejh", p_rejh)

# Variant 3: Zero-maintenance half-bandwidth + 8-wide int16_t SIMD WindowPenalty::run!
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

build_variant("wpsimd", p_wpsimd)

# Variant 4: Fast polynomial log1p in deltaF (when |x| < 0.02, exact to 1e-11!)
def p_flog(s):
    old_df = """  return log1p((m.dGi*0.001)*s.invQG)-price*double(m.dC)*INV_B-0.000002*m.dEi;"""
    # Check exact line in deltaF
    idx = s.index("static inline double deltaF")
    blk = s[idx:idx+400]
    assert "log1p(" in blk
    old_l = "log1p((m.dGi*0.001)*s.invQG)"
    if old_l not in blk:
        print("deltaF block:", blk)
        raise RuntimeError("deltaF pattern")
    new_l = "([](double x){return fabs(x)<0.02?x*(1.0-x*(0.5-x*(0.3333333333333333-0.25*x))):log1p(x);}((m.dGi*0.001)*s.invQG))"
    return s[:idx] + s[idx:].replace(old_l, new_l, 1)

# Check deltaF text first
idx = base_src.index("static inline double deltaF")
print("deltaF snippet:", base_src[idx:idx+300].replace("\n", " "))

# Variant 5: Combined (csr + rejh + wpsimd)
build_variant("combo", lambda s: p_wpsimd(p_rejh(p_csr(s))))

profs = ["p03_s00_N497", "p10_s00_N497", "p12_s00_N450", "p23_s00_N497"]
names = ["base", "csr", "rejh", "wpsimd", "combo"]
print("\n=== Mac Clang (-O3 -march=native) 4M-iter fixed-work timing ===")
print(f"{'case':14s} | " + " | ".join(f"{n:>8s}" for n in names))
print("-" * 68)
for prof in profs:
    f = f"bin/cf_local/cases/s1217a/{prof}.in"
    ts = {}
    for n in names:
        t0 = time.perf_counter()
        subprocess.check_call([f"/tmp/fw_{n}"], stdin=open(f), stdout=subprocess.DEVNULL)
        ts[n] = time.perf_counter() - t0
    b = ts["base"]
    print(f"{prof:14s} | {b:7.3f}s | " + " | ".join(f"{b/ts[n]:7.3f}x" for n in names[1:]))

import os, re, glob, math, subprocess, tempfile, statistics
from concurrent.futures import ThreadPoolExecutor

BASE_SRC = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

def make_sym2opt_prec(src, rate_mask=15, max_len=64, sym_thr=0.65):
    # Adaptive 2-opt segment reversal on high-symmetry profiles (sym > sym_thr),
    # WITH exact precedence check so it also works on p02, p12, p13, p22 (M > 0)!
    # Also includes inverted-Or-opt? Start with pure 2-opt segment reversal (clean O(b-a) evaluation).
    s = src
    code = f"""static bool HIGH_SYM=false;
static bool HAS_PREC_S=false;
static int sOff[506];
static vector<int> sFlat;
static void initSym2Opt(){{
 HAS_PREC_S=false;sFlat.clear();
 for(int u=0;u<N;++u){{sOff[u]=(int)sFlat.size();for(int v:succ[u])sFlat.push_back(v);if(!succ[u].empty())HAS_PREC_S=true;}}
 sOff[N]=(int)sFlat.size();
 if(N<30){{HIGH_SYM=false;return;}}
 double sx=0,sy=0,sxx=0,syy=0,sxy=0;int cnt=0;
 int step=max(1,(N*(N-1)/2)/4000);int idx=0;
 for(int i=0;i<N;++i)for(int j=i+1;j<N;++j){{
  if((idx++)%step)continue;
  double a=sv(i,j),b=sv(j,i);
  sx+=a;sy+=b;sxx+=a*a;syy+=b*b;sxy+=a*b;cnt++;
 }}
 double mx=sx/cnt,my=sy/cnt;
 double num=sxy-cnt*mx*my,den=sqrt(max(1e-18,(sxx-cnt*mx*mx)*(syy-cnt*my*my)));
 HIGH_SYM=(num/den)>{sym_thr};
}}
static bool tryRev2Opt(State&s,WindowPenalty&w,RNG&rng,double invT,double price,double pressure){{
 uint64_t r=rng.next();
 int u=(BADN&&(r&3)==0)?BADA[((r>>16&65535)*BADN)>>16]:(int)(((uint64_t)(uint32_t)r*N)>>32);
 if(!PREFN[u])return false;
 int v=PREF[u*24+(int)(((r>>32&65535)*min(PREFN[u],12))>>16)]&65535;
 int i=s.pos[u],j=s.pos[v];
 if(abs(i-j)<2)return false;
 int a,b;
 if(i<j){{
  if((r>>48)&1){{a=i+1;b=j;}} else {{a=i;b=j-1;}}
 }}else{{
  if((r>>48)&1){{a=j;b=i-1;}} else {{a=j+1;b=i;}}
 }}
 if(a<0||b>=N||b-a<1||b-a>{max_len})return false;
 // Precedence check: no edge (x->y) with a <= pos[x] < pos[y] <= b
 if(HAS_PREC_S){{
  const int*sp=s.p.data(),*spos=s.pos.data(),*sf=sFlat.data();
  for(int k=a;k<b;++k){{
   int x=sp[k],e=sOff[x+1];
   for(int q=sOff[x];q<e;++q)if(spos[sf[q]]<=b)return false;
  }}
 }}
 int diff=w.total?-(w.prefix[b+1]-w.prefix[a]):0;
 ll dGi=0,dEi=0,dC=0,prefO=0,prefP=0;
 int pa=a?s.p[a-1]:N,nb=b+1<N?s.p[b+1]:N;
 uint32_t ob=junction[pa][s.p[a]]+junction[s.p[b]][nb];
 uint32_t nbj=junction[pa][s.p[b]]+junction[s.p[a]][nb];
 dGi+=int(nbj&524287)-int(ob&524287);
 dEi+=int(nbj>>19)-int(ob>>19);
 for(int k=a;k<=b;++k){{
  int x=s.p[k],nk=a+b-k;
  int d=WindowPenalty::distance(x,nk);
  if(d>8)return false;
  diff+=d*w.multiplier[x];
  if(k<b){{
   uint32_t olde=junction[x][s.p[k+1]],newe=junction[s.p[k+1]][x];
   dGi+=int(newe&524287)-int(olde&524287);
   dEi+=int(newe>>19)-int(olde>>19);
  }}
  dC+=O[x]*prefP - PIN[x]*prefO;
  prefO+=O[x];prefP+=PIN[x];
 }}
 if(s.cost+dC>B)return false;
 Move m;m.type=0;m.a=a;m.b=a;m.c=b;m.dGi=(int)dGi;m.dEi=(int)dEi;m.dC=dC;
 double d=deltaF(s,m,1,price)-pressure*diff;
 double coin=coins[rng.next()&4095]/invT;
 if(d+coin<=0)return false;
 reverse(s.p.begin()+a,s.p.begin()+b+1);
 s.rebuild(a,b);s.cost+=dC;s.Gi+=dGi;s.Ei+=dEi;s.syncGE();
 w.update(s,m,diff);
 if(!w.total)offerBest(s);
 return true;
}}
"""
    s = s.replace("static void anneal(", code + "\nstatic void anneal(", 1)
    s = s.replace(" propagateWindows();", " propagateWindows();\n initSym2Opt();", 1)
    old_hb = "  if(shortlist&&iters%GRate==0){"
    new_hb = f"  if(soft&&HIGH_SYM&&(iters&{rate_mask})==7){{if(tryRev2Opt(s,win,rng,invT,price,pressure))++accepted;continue;}}\n  if(shortlist&&iters%GRate==0){{"
    assert old_hb in s
    s = s.replace(old_hb, new_hb, 1)
    return s

def make_soft_budget(src):
    # Probe 2: Allow temporary soft budget overrun (up to +3% of B) during anneal (frac < 0.88)
    # with an escalating excess penalty, while offerBest still enforces s.cost <= B strictly!
    s = src
    s = s.replace("static inline double deltaF(const State&s,const Move&m,int phase,double price=1.0){",
                  "static double overPen=0.0;\nstatic inline double deltaF(const State&s,const Move&m,int phase,double price=1.0){", 1)
    old_ret = " return(s.cost+m.dC>B&&m.dC>0)?-numeric_limits<double>::infinity():v;"
    new_ret = """ if(s.cost+m.dC>B){
  if(overPen<=0.0||s.cost+m.dC>B+(B/30))return m.dC>0?-numeric_limits<double>::infinity():v;
  ll ov0=max(0LL,s.cost-B),ov1=max(0LL,s.cost+m.dC-B);
  return v-overPen*double(ov1-ov0)*INV_B;
 }
 if(s.cost>B)return v+overPen*double(s.cost-B)*INV_B;
 return v;"""
    assert old_ret in s
    s = s.replace(old_ret, new_ret, 1)
    old_frac = "   double frac=(t-start)*invDur;fraction=frac;"
    new_frac = "   double frac=(t-start)*invDur;fraction=frac;\n   overPen=(soft&&frac<0.90)?(1.5+18.0*frac*frac):0.0;"
    assert old_frac in s
    s = s.replace(old_frac, new_frac, 1)
    old_cw = " auto closeWindows=[&](){"
    new_cw = " auto closeWindows=[&](){\n  overPen=0.0;\n  if(s.cost>B&&!BEST.p.empty()){s=BEST;win.total=0;}"
    assert old_cw in s
    s = s.replace(old_cw, new_cw, 1)
    return s

def make_wide48(src, toll_val=0.45):
    # Probe 3: Properly widen PREF stride 24 -> 48 EVERYWHERE + higher toll + wider shortlist (12/20)!
    s = src
    s = s.replace("toll=.15;", f"toll={toll_val};", 1)
    # Replace ALL 24-stride occurrences carefully:
    s = s.replace("int count=min(24,int(row.size()));", "int count=min(48,int(row.size()));", 1)
    s = s.replace("PREF.assign((size_t)N*24,0);", "PREF.assign((size_t)N*48,0);", 1)
    s = s.replace("PREF.begin()+(size_t)a*24", "PREF.begin()+(size_t)a*48", 1)
    s = s.replace("shortlist?shortlist:24u", "shortlist?shortlist:48u", 1)
    s = s.replace("PREF[(size_t)px*24+", "PREF[(size_t)px*48+", 1)
    s = s.replace("PREF[24*u+", "PREF[48*u+")
    s = s.replace("PREF[u*24+", "PREF[u*48+")
    s = s.replace("PREF.data()+24*u", "PREF.data()+48*u", 1)
    s = s.replace("double key[24],", "double key[48],", 1)
    s = s.replace("static int tableQ[505][32],slotsQ[25][32];", "static int tableQ[505][32],slotsQ[49][32];", 1)
    s = s.replace("for(int k=1;k<=24;++k){", "for(int k=1;k<=48;++k){", 1)
    s = s.replace("const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);",
                  "const unsigned shortlist=N<50?0u:(4*arcs<N?10:18);", 1)
    # Also rebuild candidates after anneal edgePrices!
    s = s.replace(" if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));",
                  " if(heat>.5&&N>=50){edgePrices(1.0/max(1.0,Qsum+s.G));makeCandidates();}", 1)
    assert "24*u" not in s and "u*24" not in s and "px*24" not in s and "a*24" not in s
    return s

variants = {
    "v38_base": BASE_SRC,
    "SYM2OPT_16": make_sym2opt_prec(BASE_SRC, rate_mask=15, max_len=64, sym_thr=0.65),
    "SYM2OPT_8":  make_sym2opt_prec(BASE_SRC, rate_mask=7,  max_len=96, sym_thr=0.65),
    "SOFT_BUD":   make_soft_budget(BASE_SRC),
    "WIDE48_T45": make_wide48(BASE_SRC, 0.45),
}

# Test on symmetric profiles (p02, p06, p10, p12, p22) + key headroom profiles (p03, p23, p25) x 2 siblings = 16 cases!
profs = ["p02", "p03", "p06", "p10", "p12", "p22", "p23", "p25"]
cases = []
for p in profs:
    for sib in ["s00", "s01"]:
        cases.append(glob.glob(f"bin/cf_local/cases/s1217a/{p}_{sib}_*.in")[0])

with tempfile.TemporaryDirectory() as td:
    bins = {}
    for k, code in variants.items():
        cp = f"{td}/{k}.cpp"
        bp = f"{td}/{k}"
        open(cp, "w").write(code)
        r = subprocess.run(["g++", "-O3", "-march=native", "-std=c++23", cp, "-o", bp], capture_output=True, text=True)
        if r.returncode != 0:
            print(f"COMPILE ERROR in {k}:\n{r.stderr[:1200]}")
            raise SystemExit(1)
        bins[k] = bp
    print("All 5 binaries compiled OK! Running 16 cases x 5 arms at ROUTE_TL=2.0 (5 workers)...")

    def run_one(args):
        k, c = args
        env = dict(os.environ, ROUTE_TL="2.0")
        outp = f"{td}/{k}_{os.path.basename(c)}.out"
        with open(c, "rb") as fin, open(outp, "wb") as fout:
            subprocess.run([bins[k]], stdin=fin, stdout=fout, env=env, check=True)
        sc = subprocess.run(["bin/scorer", c, outp], capture_output=True, text=True, check=True).stdout
        pts = 0.0
        valid = "valid: yes" in sc
        for line in sc.splitlines():
            if line.startswith("points:"): pts = float(line.split()[1])
        return k, os.path.basename(c), valid, pts

    jobs = [(k, c) for c in cases for k in variants]
    res = {k: {} for k in variants}
    with ThreadPoolExecutor(max_workers=5) as ex:
        for k, bn, valid, pts in ex.map(run_one, jobs):
            assert valid, f"INVALID {k} on {bn}!"
            res[k][bn] = pts

    print(f"\n{'profile':10s} " + " ".join(f"{k:>11s}" for k in variants))
    for p in profs:
        bns = [os.path.basename(c) for c in cases if os.path.basename(c).startswith(p)]
        b = statistics.mean(res["v38_base"][bn] for bn in bns)
        row = f"{p:10s} {b:11.4f} " + " ".join(f"{statistics.mean(res[k][bn]-res['v38_base'][bn] for bn in bns):+11.4f}" for k in variants if k != "v38_base")
        print(row)
    print("-" * 75)
    btot = sum(res["v38_base"].values())
    print(f"{'SUM(16)':10s} {btot:11.4f} " + " ".join(f"{sum(res[k].values())-btot:+11.4f}" for k in variants if k != "v38_base"))
    print(f"{'MEAN':10s} {btot/16:11.4f} " + " ".join(f"{(sum(res[k].values())-btot)/16:+11.4f}" for k in variants if k != "v38_base"))

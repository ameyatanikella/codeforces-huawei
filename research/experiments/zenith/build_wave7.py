import subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

base = Path('research/sources/former_names/solver_summit.cpp').read_text()
v38_base = Path('research/sources/former_names/solver_v38_original.cpp').read_text()

ckey = '#else\nstatic double elapsed(){\n'
fk_body = ' {static long long c=0;static double st=atof(getenv("FAKE_STEP")?getenv("FAKE_STEP"):"6e-5");return (double)(++c)*st;}\n'

def make_fake(src):
    assert src.count(ckey) == 1
    return src.replace(ckey, ckey + fk_body, 1)

def must_replace(s, old, new, label=''):
    c = s.count(old)
    assert c == 1, f"{label}: expected 1 occurrence of {old[:70]!r}, found {c}"
    return s.replace(old, new, 1)

base_fk = make_fake(base)
variants = {
    'w7_summit': base_fk,
    'w7_v38': make_fake(v38_base),
}

# 1. w7_saw3: 3-cycle sawtooth reheat around T_c on ONE trajectory (at 0.35 and 0.65 with mirror)
s = base_fk
s = must_replace(s,
    'double reflect=.45;',
    'double reflect=.35;int cycleId=0;', 'saw3_ref')
s = must_replace(s,
    'if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){\n    reflect+=.25;\n    mirror(s,win,shortlist);\n    high=-1e20;\n    for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);\n   }',
    '''if(soft&&frac>=reflect&&frac<.956&&!(iters&4095)){
    reflect+=.30;
    ++cycleId;
    mirror(s,win,shortlist);
    high=-1e20;
    adj=0.0;ema=-1.0;control=1.0;feasibleSamples=0;
    for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);
   }''', 'saw3_mir')
# Sawtooth local cycle progress cfrac in [0, 1] for T, pressure, target
s = must_replace(s,
    'double u=frac/stopsoft;\n    if(u>=1.0)closeWindows();\n    else{\n     if(iters&&!win.total)++feasibleSamples;\n     if(iters&&(iters&8191)==0){\n      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);\n      feasibleSamples=0;\n      if(!win.freeAll&&(iters&65535)==0)win.adjust(s);\n     }\n     pressure=scale*.075*.25*control*pow(2.0/.075,u*u);\n    }',
    '''double cStart=cycleId==0?0.0:(cycleId==1?0.35:0.65);
    double cEnd=cycleId==0?0.35:(cycleId==1?0.65:stopsoft);
    double cfrac=clamp((frac-cStart)/max(1e-6,cEnd-cStart),0.0,1.0);
    double u=frac/stopsoft;
    if(u>=1.0)closeWindows();
    else{
     if(iters&&!win.total)++feasibleSamples;
     if(iters&&(iters&8191)==0){
      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);
      feasibleSamples=0;
      if(!win.freeAll&&(iters&65535)==0)win.adjust(s);
     }
     // Ramp pressure at end of EVERY cycle so every cycle produces legal routes!
     pressure=scale*.075*.25*control*pow(2.0/.075,cfrac*cfrac);
    }''', 'saw3_pres')
s = must_replace(s,
    'double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);',
    '''double cStartT=cycleId==0?0.0:(cycleId==1?0.35:0.65);
    double cEndT=cycleId==0?0.35:(cycleId==1?0.65:1.0);
    double cfT=clamp((frac-cStartT)/max(1e-6,cEndT-cStartT),0.0,1.0);
    double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,cfT*(1+curve*(1-cfT))*cooldown);''', 'saw3_tgt')
s = must_replace(s,
    'invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));',
    '''double cStartI=cycleId==0?0.0:(cycleId==1?0.35:0.65);
   double cEndI=cycleId==0?0.35:(cycleId==1?0.65:1.0);
   double cfI=clamp((frac-cStartI)/max(1e-6,cEndI-cStartI),0.0,1.0);
   double cT0=cycleId==0?T0:(cycleId==1?T0*0.60:T0*0.45);
   double cTe=cycleId==0?Tend*0.85:(cycleId==1?Tend*0.75:Tend*0.60);
   invT=1.0/(cT0*pow(cTe/cT0,cfI)*exp(adj));''', 'saw3_invT')
variants['w7_saw3'] = s

# 2. w7_kick3: 3-cycle Basin-Hopping ILS (close -> re-center on BEST -> mirror -> strong structural kick -> reheat)
s = variants['w7_saw3']
s = must_replace(s,
    '++cycleId;\n    mirror(s,win,shortlist);',
    '''++cycleId;
    if(!BEST.p.empty()){s=BEST;win.total=0;win.init(s);}
    mirror(s,win,shortlist);
    // Strong basin-escape kick: 18 random precedence-feasible block rotations / swaps (preserving soft windows <= 8)
    for(int kk=0;kk<45&&N>=30;++kk){
     int len=2+rng.range(min(10,N/10));
     int a=rng.range(N-len+1);
     int dst=rng.range(N-len+1);
     if(abs(dst-a)<3||abs(dst-a)>N/4)continue;
     Move km;km.type=0;
     if(dst>a){km.a=a;km.b=a+len;km.c=dst+len-1;}
     else{km.a=dst;km.b=a;km.c=a+len-1;}
     if(!precedenceBlock(s,km))continue;
     int kd=win.delta(s,km,win.before(km),[](int){return false;});
     if(kd==WindowPenalty::forbidden)continue;
     deltaBlock(s,km);
     turn(s,win,km,kd);
    }''', 'kick3_pert')
variants['w7_kick3'] = s

# 3. w7_tcrit: Critical-slowing-down sigmoidal cooling (spend 2.2x more time inside T_c phase transition)
s = base_fk
s = must_replace(s,
    'double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);',
    '''double wfrac=clamp(frac+0.55*sin(6.283185307179586*frac)/6.283185307179586,0.0,1.0);
    double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,wfrac*(1+curve*(1-wfrac))*cooldown);''', 'tcrit_tgt')
s = must_replace(s,
    'invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));',
    '''double wfracI=clamp(frac+0.55*sin(6.283185307179586*frac)/6.283185307179586,0.0,1.0);
   invT=1.0/(T0*pow(Tend/T0,wfracI)*exp(adj));''', 'tcrit_invT')
variants['w7_tcrit'] = s

# 4. w7_hung: Exact Hungarian duals (blended 0.70 exact + 0.30 2nd-best) + expanded preferred pool (24 -> 36) + shortlist 9 for M=0
s = base_fk
s = must_replace(s,
    'static void edgePrices(double t){\n alpha=.72;bPrice=.55;gammaX=.48;\n depth=4;\n for(int u=0;u<N;++u)for(int v=0;v<N;++v)\n  weight[u][v]=canBeAdj(u,v)?sv(u,v)*t-.002*rv(u,v)-toll*tax[u][v]:-1e9;\n for(int pass=0;pass<depth;++pass){\n  for(int i=0;i<N;++i){\n   double best=-1e6,second=best;\n   for(int j=0;j<N;++j){\n    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];\n    if(q>best)second=best,best=q;\n    else if(q>second)second=q;\n   }\n   if(second<-10)second=best<-10?0:best;\n   double &x=pass%2?bid[i]:res[i];\n   x=.55*x+.45*(bPrice*second+(1-bPrice)*best);\n  }\n }\n}',
    '''static void edgePrices(double t){
 alpha=.72;bPrice=.55;gammaX=.48;
 depth=4;
 for(int u=0;u<N;++u)for(int v=0;v<N;++v)
  weight[u][v]=canBeAdj(u,v)?sv(u,v)*t-.002*rv(u,v)-toll*tax[u][v]:-1e9;
 // Solve exact Hungarian duals on (N+1)x(N+1) path assignment!
 if(N>=20&&N<=505){
  int m=N+1;
  vector<double>U(m+1,0),V(m+1,0),mn(m+1);
  vector<int>p(m+1,0),way(m+1,0);
  vector<char>used(m+1);
  const double INF=1e18;
  for(int i=1;i<=m;++i){
   p[0]=i;int j0=0;
   fill(mn.begin(),mn.end(),INF);fill(used.begin(),used.end(),0);
   do{
    used[j0]=1;int i0=p[j0],j1=0;double delta=INF;
    for(int j=1;j<=m;++j)if(!used[j]){
     double wv=(i0<=N&&j<=N)?weight[i0-1][j-1]:0.0;
     double cur=(wv<-1e8?1e7:-wv)-U[i0]-V[j];
     if(cur<mn[j]){mn[j]=cur;way[j]=j0;}
     if(mn[j]<delta){delta=mn[j];j1=j;}
    }
    for(int j=0;j<=m;++j)if(used[j]){U[p[j]]+=delta;V[j]-=delta;}else mn[j]-=delta;
    j0=j1;
   }while(p[j0]!=0);
   do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);
  }
  for(int i=0;i<N;++i){res[i]=-U[i+1];bid[i]=-V[i+1];}
 }
 // 2 gentle smoothing passes to incorporate 2nd-best margin
 for(int pass=0;pass<2;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6,second=best;
   for(int j=0;j<N;++j){
    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];
    if(q>best)second=best,best=q;
    else if(q>second)second=q;
   }
   if(second<-10)second=best<-10?0:best;
   double &x=pass%2?bid[i]:res[i];
   x=.70*x+.30*(bPrice*second+(1-bPrice)*best);
  }
 }
}''', 'hung_ep')
# Expand preferred pool from 24 -> 36 (update PREF stride everywhere cleanly!)
s = must_replace(s, 'int count=min(24,int(row.size()));', 'int count=min(36,int(row.size()));', 'hung_mc1')
s = must_replace(s, 'PREF.assign((size_t)N*24,0);', 'PREF.assign((size_t)N*36,0);', 'hung_mc2')
s = must_replace(s, 'PREF.begin()+(size_t)a*24);', 'PREF.begin()+(size_t)a*36);', 'hung_mc3')
s = must_replace(s, 'double key[24],scale=0.002+100.0*s.invQG;\n int*row=PREF.data()+24*u;',
                    'double key[36],scale=0.002+100.0*s.invQG;\n int*row=PREF.data()+36*u;', 'hung_rr')
s = must_replace(s, 'tableQ[u][i]=cs?PREF[u*24+h]:u;', 'tableQ[u][i]=cs?PREF[u*36+h]:u;', 'hung_fq')
s = must_replace(s, 'int b=s.pos[PREF[24*u+z]&65535];', 'int b=s.pos[PREF[36*u+z]&65535];', 'hung_pc')
s = must_replace(s, 'j=s.pos[PREF[u*24+z]&65535];', 'j=s.pos[PREF[u*36+z]&65535];', 'hung_cs')
# Also check any other occurrences of PREF[...24...]
s = must_replace(s, 'int entry=PREF[(size_t)px*24+rng.range((int)k1)];', 'int entry=PREF[(size_t)px*36+rng.range((int)k1)];', 'hung_p1')
s = must_replace(s, 'PREF[24*u+rng.range(1+rng.range(min(12,PREFN[u])))]', 'PREF[36*u+rng.range(1+rng.range(min(12,PREFN[u])))]', 'hung_p2')
assert not any('PREF' in ln and ('*24' in ln or '24*' in ln) for ln in s.splitlines()), "Remaining PREF 24 found!"
s = must_replace(s, 'const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);',
                    'const unsigned shortlist=N<50?0u:(4*arcs<N?9:14);', 'hung_sh')
variants['w7_hung'] = s

# 5. w7_sym2opt: Candidate-guided 2-opt segment reversal (for low-M near-symmetric) + Coalition-scale braid (4-opt)
s = base_fk
s = must_replace(s, 'const int mode=1,width=4,bias=6;', 'const int mode=2,width=4,bias=6;', 'sym_mode')
s = must_replace(s,
    'int i=1+int(((w>>32)*width)>>32);\n  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);',
    '''int i=1+int(((w>>32)*width)>>32);
  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  if((w&32)&&j==1){
   int ci=w&16?coalBwd[s.p[x-1]]:coalFwd[s.p[x]];
   int ck=w&16?coalBwd[s.p[y-1]]:coalFwd[s.p[y]];
   if(ci>1)i=min(ci,10);
   if(ck>1)k=min(ck,10);
  }''', 'sym_braid')
# Add 2-opt reversal helper right before anneal() and invoke it on M==0 low-asymmetry cases inside anneal
rev_helper = '''static bool tryTwoOpt(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int u=r.range(N);
 if(BADN&&r.range(3)==0)u=BADA[r.range(BADN)];
 int v=tableQ[u][r.range(32)]&65535;
 int pu=s.pos[u],pv=s.pos[v];
 if(pv<=pu+1||pv-pu>40)return false;
 int a=pu+1,b=pv;
 // Reverse segment [a..b]: connects u->v and p[a]->p[b+1], reverses all internal edges
 int nxt=b+1<N?s.p[b+1]:N;
 uint32_t add=junction[u][v]+junction[s.p[a]][nxt];
 uint32_t sub=junction[u][s.p[a]]+junction[v][nxt];
 int dGi=int(add&524287)-int(sub&524287),dEi=int(add>>19)-int(sub>>19);
 ll dC=0,ctxF=s.PO[a],ctxB=s.PO[a];
 int dW=0;
 for(int k=a;k<=b;++k){
  int x=s.p[k],y=s.p[a+b-k];
  if(k<b){
   uint32_t nf=junction[s.p[k+1]][x],of=junction[x][s.p[k+1]];
   dGi+=int(nf&524287)-int(of&524287);dEi+=int(nf>>19)-int(of>>19);
  }
  dC+=ctxB*PIN[y]-ctxF*PIN[x];
  ctxF+=O[x];ctxB+=O[y];
  if(!w.freeAll){
   int dist=WindowPenalty::distance(y,k);
   if(dist>8)return false;
   dW+=dist*w.multiplier[y]-w.D[k];
  }
 }
 if(s.cost+dC>B&&s.cost<=B)return false;
 double dF=logq(s.G+dGi*0.001)-logq(s.G)-price*double(dC)*INV_B-0.002*(dEi*0.001);
 double coin=coins[r.next()&4095]/invT;
 if(dF-pressure*dW+coin<=0.0)return false;
 reverse(s.p.begin()+a,s.p.begin()+b+1);
 s.rebuild(a,b);s.cost+=dC;s.Gi+=dGi;s.Ei+=dEi;s.syncGE();
 Move rm;rm.type=0;rm.a=a;rm.b=a;rm.c=b;
 w.update(s,rm,dW);
 if(!w.total&&s.cost<=B)offerBest(s);
 return true;
}
static void anneal('''
s = must_replace(s, 'static void anneal(', rev_helper, 'sym_2opt_def')
s = must_replace(s,
    'if(soft&&frac>=archStart&&!(iters&(archEvery-1)))',
    '''static int sym2opt=-1;
    if(sym2opt<0){
     if(arcs==0&&N>=50){
      double ds=0,sm=0;
      for(int i=0;i<N;i+=3)for(int j=i+1;j<N;j+=3){ds+=fabs(sv(i,j)-sv(j,i));sm+=sv(i,j)+sv(j,i);}
      sym2opt=(ds/(sm+1e-9)<0.30)?1:0;
     }else sym2opt=0;
    }
    if(soft&&sym2opt&&!(iters&255))for(int j=0;j<8;++j)accepted+=tryTwoOpt(s,win,rng,invT,price,pressure);
    if(soft&&frac>=archStart&&!(iters&(archEvery-1)))''', 'sym_2opt_call')
variants['w7_sym2opt'] = s

# 6. w7_deepch: Relaxed soft-window barrier (mx <= 14) + larger block moves (GAP=10)
s = base_fk
s = must_replace(s, 'if(mx>8)return false;', 'if(mx>14)return false;', 'deep_mx')
s = must_replace(s, 'if(max(u,v)>8)return forbidden;', 'if(max(u,v)>14)return forbidden;', 'deep_sw')
s = must_replace(s, 'if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;',
                    'if(side?(x+int(left)<lo[v]-14||x+int(left)>hi[v]+14):(y-int(left)<lo[u]-14||y-int(left)>hi[u]+14))return false;', 'deep_q')
s = must_replace(s, 'if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;',
                    'if(side?WindowPenalty::distance(v,i-(i>j))>14:WindowPenalty::distance(u,j-(i<=j))>14)return false;', 'deep_f')
s = must_replace(s, 'rare=13;activeP=4;oldP=4;GAP=6;coalP=5;', 'rare=13;activeP=4;oldP=4;GAP=10;coalP=5;', 'deep_gap')
s = must_replace(s, 'multiK=4;nShift=GAP;', 'multiK=4;nShift=10;', 'deep_nsh')
variants['w7_deepch'] = s

outd = Path('bin/zenith/w7'); outd.mkdir(parents=True, exist_ok=True)
def build_one(kv):
    k, code = kv
    cpp = outd / f'{k}.cpp'
    exe = Path('bin/zenith') / k
    cpp.write_text(code)
    subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', '-Wall', '-Wno-unused-function', '-Wno-unused-variable',
                    str(cpp), '-o', str(exe)], check=True)
    return k

with ThreadPoolExecutor(max_workers=4) as ex:
    built = list(ex.map(build_one, variants.items()))
print("Compiled:", built)

# Smoke test all on p03, p06, p10, p23
smoke = [next(Path('bin/cf_local/cases/s1217a').glob(f'{p}_s00_*.in')) for p in ['p03', 'p06', 'p10', 'p23']]
for k in built:
    for f in smoke:
        outp = outd / f'{k}_{f.stem}.out'
        with f.open() as inp, outp.open('w') as out:
            subprocess.run([f'bin/zenith/{k}'], stdin=inp, stdout=out,
                           env={'ROUTE_TL': '1.8', 'FAKE_STEP': '2e-4', 'ROUTE_RNG': '12345'}, check=True)
        sc = subprocess.check_output(['bin/zenith/scorer', str(f), str(outp)], text=True).splitlines()
        assert sc[0] == 'valid: yes', f"SMOKE FAIL {k} on {f.name}: {sc}"
print("All smoke tests PASSED (valid: yes)!")

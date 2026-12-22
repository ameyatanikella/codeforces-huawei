import os, glob, subprocess, tempfile
from concurrent.futures import ThreadPoolExecutor

BASE_SRC = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

tabu_code = r"""
static void granularTabu(State&s,RNG&rng,double deadline){
 // Granular Tabu Search starting from converged v38 route `s`!
 // Explores ALL candidate block rotations (u -> PREF[u][0..15], both sides, gap in {1,2,3,4,coal}) + swaps
 // at EVERY step, picks the best non-tabu move (with aspiration if it beats BEST_F),
 // uses soft windows (mx<=8) + edge tabu tenure + long-term frequency penalty!
 WindowPenalty w;
 fill_n(w.multiplier,N,4);
 w.init(s);
 w.freeAll=true;
 for(int u=0;u<N;++u)if(lo[u]||hi[u]!=N-1)w.freeAll=false;

 // Tabu table: tabuUntil[u][v] = iteration until which creating/breaking edge (u,v) is tabu
 static int tabuAdd[505][505], tabuFreq[505][505];
 for(int i=0;i<N;++i){memset(tabuAdd[i],0,sizeof(int)*N);memset(tabuFreq[i],0,sizeof(int)*N);}

 double f0=BEST_F;
 double unit=0.001+38.0*min(0.01,s.invQG);
 double pressure=0.22*unit;
 double t0=elapsed(),dur=max(1e-6,deadline-t0);
 int steps=0,hits=0,bestStep=0;
 int noImp=0;

 // Build wider top-16 candidate list per node (from PREF + invQ)
 vector<vector<int>> cand(N);
 for(int u=0;u<N;++u){
  int k=min(16,PREFN[u]);
  for(int i=0;i<k;++i)cand[u].push_back(PREF[u*24+i]&65535);
 }

 for(int it=1;;++it){
  if((it&3)==0&&elapsed()>deadline)break;
  double frac=min(1.0,(elapsed()-t0)/dur);
  // Oscillate window pressure gently so tabu can step into soft-window=1..6 and return to 0!
  double pOsc=(it%40<20)?(0.10*unit):(0.45*unit);
  if(w.total>12)pOsc=1.2*unit;
  pressure=pOsc;
  double freqW=0.015*unit;

  double bestScore=-1e30;
  Move bestM;int bestDiff=0;bool found=false;
  double slope=0.001*s.invQG;

  // Evaluate granular neighborhood across ALL vertices u!
  for(int u=0;u<N;++u){
   int x=s.pos[u];
   for(int v:cand[u]){
    int y=s.pos[v];
    if(y==x||y==x+1)continue;
    bool left=x<y;
    // Try both sides (move v next to u, or move u next to v) and gap in {1, 2, 3, coal}
    for(int side=0;side<2;++side){
     if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))continue;
     int gaps[4]={1,2,3,side?coalFwd[v]:coalBwd[u]};
     int ng=(gaps[3]>3&&gaps[3]<=12)?4:3;
     for(int gi=0;gi<ng;++gi){
      int gap=gaps[gi];
      int z=side?y+gap:x+1-gap;
      Move m;m.type=0;
      int a=m.a=left?min(x+1,max(0,z)):y;
      int b=m.b=left?(side?y:x+1):min(x,max(y+1,z));
      int c=left?max(y,min(N,z)):x+1;m.c=c-1;
      if(a>=b||b>m.c)continue;
      int i0=a?s.p[a-1]:N,j0=s.p[b-1],k0=s.p[c-1],A=s.p[a],D=s.p[b],C=c==N?N:s.p[c];
      uint32_t g=junction[i0][D]+junction[j0][C]+junction[k0][A],h=junction[i0][A]+junction[j0][D]+junction[k0][C];
      m.dGi=int(g&524287)-int(h&524287);
      m.dEi=int(g>>19)-int(h>>19);
      m.dC=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
      if(m.dC>0&&s.cost+m.dC>B)continue;

      double approx=m.dGi*slope-2e-6*m.dEi-double(m.dC)*INV_B;
      int old=w.before(m);
      // Quick bound before window delta!
      double maxPossible=approx+pressure*old;
      bool isAsp=(s.F()+approx>BEST_F+1e-11&&w.total-old==0);
      if(!isAsp&&maxPossible<=bestScore)continue;

      // Tabu check: creating an edge that was recently broken (or reversing recent move)
      bool isTabu=false;
      if(i0<N&&tabuAdd[i0][D]>it)isTabu=true;
      if(C<N&&tabuAdd[j0][C]>it)isTabu=true;
      if(tabuAdd[k0][A]>it)isTabu=true;
      if(isTabu&&!isAsp)continue;

      auto rej=[&](int diff){return !isAsp&&(approx-pressure*diff<=bestScore);};
      int diff=w.delta(s,m,old,rej);
      if(diff==WindowPenalty::forbidden)continue;
      double exactD=deltaF(s,m,1,1.0);
      double trueNewF=s.F()+exactD;
      bool asp=(w.total+diff==0&&s.cost+m.dC<=B&&trueNewF>BEST_F+1e-12);
      if(isTabu&&!asp)continue;
      if(!precedenceBlock(s,m))continue;

      // Frequency diversification penalty on created edges when non-improving
      int fpen=(i0<N?tabuFreq[i0][D]:0)+(C<N?tabuFreq[j0][C]:0)+tabuFreq[k0][A];
      double sc=exactD-pressure*diff-(asp?0.0:freqW*min(20,fpen));
      if(asp)sc+=100.0; // always take strict new global BEST!
      if(sc>bestScore){
       bestScore=sc;bestM=m;bestDiff=diff;found=true;
      }
     }
    }
   }
  }
  if(!found)break;
  // Record broken edges as tabu so we don't immediately undo them!
  int a=bestM.a,b=bestM.b,c=bestM.c+1;
  int i0=a?s.p[a-1]:N,j0=s.p[b-1],k0=s.p[c-1],A=s.p[a],D=s.p[b],C=c==N?N:s.p[c];
  int ten=14+rng.range(18);
  if(i0<N){tabuAdd[i0][A]=it+ten;tabuFreq[i0][D]++;}
  tabuAdd[j0][D]=it+ten;tabuFreq[k0][A]++;
  if(C<N){tabuAdd[k0][C]=it+ten;tabuFreq[j0][C]++;}

  turn(s,w,bestM,bestDiff);
  steps++;
  if(!w.total&&s.cost<=B){
   double prev=BEST_F;
   offerBest(s);
   if(BEST_F>prev+1e-12){hits++;bestStep=steps;noImp=0;}
   else noImp++;
  }else noImp++;

  // Periodically restart from BEST with a fresh tabu memory if stuck far away
  if(noImp>=80&&!BEST.p.empty()){
   s=BEST;w.total=0;w.init(s);noImp=0;
  }
 }
 fprintf(stderr,"TABU steps=%d hits=%d bestStep=%d dF=%+.6f\n",steps,hits,bestStep,BEST_F-f0);
}
"""

src = BASE_SRC
src = src.replace("static void polish(", tabu_code + "\nstatic void polish(", 1)
anchor = " const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;"
assert anchor in src
hook = """
 if(N>=50&&!BEST.p.empty()){
  State ts=BEST;
  granularTabu(ts,rng,elapsed()+1.0);
 }
"""
src = src.replace(anchor, hook + anchor, 1)

profs = ["p01", "p02", "p03", "p06", "p10", "p12", "p18", "p22", "p23", "p25"]
cases = [glob.glob(f"bin/cf_local/cases/s1217a/{p}_s00_*.in")[0] for p in profs]

with tempfile.TemporaryDirectory() as td:
    open(f"{td}/tabu.cpp", "w").write(src)
    r = subprocess.run(["g++", "-O3", "-march=native", "-std=c++23", f"{td}/tabu.cpp", "-o", f"{td}/tabu"], capture_output=True, text=True)
    if r.returncode != 0:
        print("COMPILE ERROR:\n", r.stderr[:1200])
        raise SystemExit(1)
    print("Compiled Granular Tabu Search probe OK! Running on 10 converged v38 routes (2.0s v38 + 1.0s GTS)...")
    def run_c(c):
        env = dict(os.environ, ROUTE_TL="2.0")
        with open(c, "rb") as fin:
            p = subprocess.run([f"{td}/tabu"], stdin=fin, capture_output=True, text=True, env=env, check=True)
        return os.path.basename(c), p.stderr.strip()
    with ThreadPoolExecutor(max_workers=5) as ex:
        for bn, err in ex.map(run_c, cases):
            print(f"  {bn:18s}: {err}")

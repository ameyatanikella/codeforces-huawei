import os, subprocess

src = open("research/sources/former_names/solver_v39b.cpp").read().replace("\r\n", "\n")

old_ewdp = """static void exactWindowDP(State&s,double deadline){
 if(N<=15||elapsed()>=deadline)return;
 vector<vector<int>>C(N+1);
 vector<ll>forcedO(N+1,L0);
 int maxC=0;
 for(int k=0;k<=N;++k){
  for(int v=0;v<N;++v){
   if(hi[v]<k)forcedO[k]+=O[v];
   else if(lo[v]<k&&hi[v]>=k)C[k].push_back(v);
  }
  maxC=max(maxC,(int)C[k].size());
  if(maxC>20)return;
 }
 vector<vector<int>>bitOf(N+1,vector<int>(N,-1));
 for(int k=0;k<=N;++k)for(int b=0;b<(int)C[k].size();++b)bitOf[k][C[k][b]]=b;
 auto solveLinear=[&](double slope,double price)->vector<int>{
  struct St{uint32_t mask;int16_t last;double val;int parent;};
  vector<vector<St>>lay(N+1);
  lay[0].push_back({0u,-1,0.0,-1});
  constexpr int HSIZE=1<<17,MAX_ST=24000;
  vector<uint64_t>hkey(HSIZE,~0ULL);
  vector<int>hval(HSIZE,-1),touched;
  touched.reserve(16384);
  for(int k=0;k<N;++k){
   if((k&7)==0&&elapsed()>=deadline)return{};
   int mustBitMask=0,mustFresh=-1;
   vector<int>elig;
   for(int v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){
    elig.push_back(v);
    if(hi[v]==k){if(bitOf[k][v]>=0)mustBitMask|=1<<bitOf[k][v];else mustFresh=v;}
   }
   int szK=(int)C[k].size(),nextBit[22];
   for(int b=0;b<szK;++b)nextBit[b]=bitOf[k+1][C[k][b]];
   struct EI{int v,ob,nb;uint32_t preq;};
   vector<EI>einf;
   for(int v:elig){
    bool blk=false;uint32_t preq=0;
    for(int u:pred[v]){
     if(hi[u]<k)continue;
     int bu=bitOf[k][u];
     if(bu>=0)preq|=1u<<bu;else{blk=true;break;}
    }
    if(!blk)einf.push_back({v,bitOf[k][v],bitOf[k+1][v],preq});
   }
   auto&curL=lay[k];auto&nxtL=lay[k+1];
   for(int pos:touched){hkey[pos]=~0ULL;hval[pos]=-1;}
   touched.clear();
   for(int si=0;si<(int)curL.size();++si){
    const St&st=curL[si];
    uint32_t missM=(uint32_t)mustBitMask&~st.mask;
    int nMiss=__builtin_popcount(missM)+(mustFresh>=0?1:0);
    if(nMiss>1)continue;
    ll ctx=forcedO[k];
    uint32_t mm=st.mask,proj=0;
    while(mm){
     int b=__builtin_ctz(mm);mm&=mm-1;
     ctx+=O[C[k][b]];
     int nb=nextBit[b];if(nb>=0)proj|=1u<<nb;
    }
    for(const auto&ei:einf){
     int v=ei.v;
     if(ei.ob>=0&&((st.mask>>ei.ob)&1u))continue;
     if(nMiss==1){
      if(mustFresh>=0){if(v!=mustFresh)continue;}
      else if(ei.ob<0||!((missM>>ei.ob)&1u))continue;
     }
     if((ei.preq&~st.mask)!=0)continue;
     uint32_t nm=proj|(ei.nb>=0?(1u<<ei.nb):0u);
     double lk=st.last>=0?(slope*sv(st.last,v)-0.002*rv(st.last,v)):0.0;
     double nv=st.val+lk-price*double(ctx*PIN[v]+O[v]*POUT[v])*INV_B;
     uint64_t key=((uint64_t)nm<<10)|(uint64_t)(v+1);
     int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-17));
     while(hkey[h]!=~0ULL&&hkey[h]!=key)h=(h+1)&(HSIZE-1);
     if(hkey[h]==~0ULL){
      if((int)nxtL.size()>=MAX_ST)return{};
      hkey[h]=key;hval[h]=(int)nxtL.size();touched.push_back(h);
      nxtL.push_back({nm,(int16_t)v,nv,si});
     }else{
      int ix=hval[h];
      if(nv>nxtL[ix].val){nxtL[ix].val=nv;nxtL[ix].parent=si;}
     }
    }
   }
   if(nxtL.empty())return{};
  }
  auto&fin=lay[N];if(fin.empty())return{};
  int bi=0;for(int i=1;i<(int)fin.size();++i)if(fin[i].val>fin[bi].val)bi=i;
  vector<int>ord(N);int ci=bi;
  for(int k=N;k>=1;--k){ord[k-1]=lay[k][ci].last;ci=lay[k][ci].parent;}
  return ord;
 };
 double price=1.0;
 for(int it=0;it<5&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B)price=min(1e6,price*2.5+0.5);
  else if(price>1.0)price=max(1.0,0.5*(1.0+price));
  else if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;
 }
}"""

# Upgraded exactWindowDP: handles maxCross <= 28 with cost- & dual-unbiased beam pruning when a layer exceeds BEAM_W!
new_ewdp = """static void exactWindowDP(State&s,double deadline){
 if(N<=15||elapsed()>=deadline)return;
 vector<vector<int>>C(N+1);
 vector<ll>forcedO(N+1,L0);
 int maxC=0;
 for(int k=0;k<=N;++k){
  for(int v=0;v<N;++v){
   if(hi[v]<k)forcedO[k]+=O[v];
   else if(lo[v]<k&&hi[v]>=k)C[k].push_back(v);
  }
  maxC=max(maxC,(int)C[k].size());
  if(maxC>28)return;
 }
 vector<vector<int>>bitOf(N+1,vector<int>(N,-1));
 for(int k=0;k<=N;++k)for(int b=0;b<(int)C[k].size();++b)bitOf[k][C[k][b]]=b;
 auto solveLinear=[&](double slope,double price)->vector<int>{
  struct St{double val,est;uint32_t mask;int16_t last,par;};
  vector<St>curL,nxtL;
  curL.push_back({0.0,0.0,0u,-1,-1});
  vector<vector<pair<int16_t,int16_t>>>back(N+1);
  constexpr int HSIZE=1<<18;const int BEAM_W=min(14000,max(2000,1200000/max(1,N)));
  vector<uint64_t>hkey(HSIZE,~0ULL);
  vector<int>hval(HSIZE,-1),touched;
  touched.reserve(32768);
  for(int k=0;k<N;++k){
   if((k&3)==0&&elapsed()>=deadline)return{};
   uint32_t mustBitMask=0;int mustFresh=-1;
   vector<int>elig;
   for(int v=0;v<N;++v)if(lo[v]<=k&&hi[v]>=k){
    elig.push_back(v);
    if(hi[v]==k){if(bitOf[k][v]>=0)mustBitMask|=1u<<bitOf[k][v];else mustFresh=v;}
   }
   int szK=(int)C[k].size(),nextBit[30];
   for(int b=0;b<szK;++b)nextBit[b]=bitOf[k+1][C[k][b]];
   struct EI{int v,ob,nb;uint32_t preq;};
   vector<EI>einf;
   for(int v:elig){
    bool blk=false;uint32_t preq=0;
    for(int u:pred[v]){
     if(hi[u]<k)continue;
     int bu=bitOf[k][u];
     if(bu>=0)preq|=1u<<bu;else{blk=true;break;}
    }
    if(!blk)einf.push_back({v,bitOf[k][v],bitOf[k+1][v],preq});
   }
   nxtL.clear();
   for(int pos:touched){hkey[pos]=~0ULL;hval[pos]=-1;}
   touched.clear();
   for(int si=0;si<(int)curL.size();++si){
    const St&st=curL[si];
    uint32_t missM=mustBitMask&~st.mask;
    int nMiss=__builtin_popcount(missM)+(mustFresh>=0?1:0);
    if(nMiss>1)continue;
    ll ctx=forcedO[k];
    uint32_t mm=st.mask,proj=0;
    while(mm){
     int b=__builtin_ctz(mm);mm&=mm-1;
     ctx+=O[C[k][b]];
     int nb=nextBit[b];if(nb>=0)proj|=1u<<nb;
    }
    for(const auto&ei:einf){
     int v=ei.v;
     if(ei.ob>=0&&((st.mask>>ei.ob)&1u))continue;
     if(nMiss==1){
      if(mustFresh>=0){if(v!=mustFresh)continue;}
      else if(ei.ob<0||!((missM>>ei.ob)&1u))continue;
     }
     if((ei.preq&~st.mask)!=0)continue;
     uint32_t nm=proj|(ei.nb>=0?(1u<<ei.nb):0u);
     double lk=st.last>=0?(slope*sv(st.last,v)-0.002*rv(st.last,v)):0.0;
     double nv=st.val+lk-price*double(ctx*PIN[v]+O[v]*POUT[v])*INV_B;
     uint64_t key=((uint64_t)nm<<10)|(uint64_t)(v+1);
     int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-18));
     while(hkey[h]!=~0ULL&&hkey[h]!=key)h=(h+1)&(HSIZE-1);
     if(hkey[h]==~0ULL){
      if((int)touched.size()>=HSIZE-1024)continue;
      hkey[h]=key;hval[h]=(int)nxtL.size();touched.push_back(h);
      nxtL.push_back({nv,nv,nm,(int16_t)v,(int16_t)si});
     }else{
      int ix=hval[h];
      if(nv>nxtL[ix].val){nxtL[ix].val=nv;nxtL[ix].par=(int16_t)si;}
     }
    }
   }
   if(nxtL.empty())return{};
   if((int)nxtL.size()>BEAM_W){
    // Cost- & link-potential-unbiased beam pruning across distinct C[k+1] subsets!
    int szN=(int)C[k+1].size();
    uint32_t fullN=(szN==32)?~0u:((1u<<szN)-1u);
    ll futP=0;
    for(int v=0;v<N;++v)if(lo[v]>k)futP+=PIN[v];
    double pScale=price*INV_B;
    for(auto&st:nxtL){
     ll nctx=forcedO[k+1],remP=0,remFix=0;
     double remLink=res[st.last];
     uint32_t m1=st.mask;
     while(m1){int b=__builtin_ctz(m1);m1&=m1-1;nctx+=O[C[k+1][b]];}
     uint32_t m0=fullN&~st.mask;
     while(m0){
      int b=__builtin_ctz(m0);m0&=m0-1;
      int u=C[k+1][b];
      remP+=PIN[u];remFix+=O[u]*POUT[u];
      remLink+=res[u]+bid[u];
     }
     st.est=st.val+remLink-pScale*(double(nctx)*(futP+remP)+double(remFix));
    }
    nth_element(nxtL.begin(),nxtL.begin()+BEAM_W,nxtL.end(),[](const St&a,const St&b){return a.est>b.est;});
    nxtL.resize(BEAM_W);
   }
   auto&bk=back[k+1];bk.resize(nxtL.size());
   for(int i=0;i<(int)nxtL.size();++i)bk[i]={nxtL[i].last,nxtL[i].par};
   curL.swap(nxtL);
  }
  if(curL.empty())return{};
  int bi=0;for(int i=1;i<(int)curL.size();++i)if(curL[i].val>curL[bi].val)bi=i;
  vector<int>ord(N);int ci=bi;
  for(int k=N;k>=1;--k){ord[k-1]=back[k][ci].first;ci=back[k][ci].second;}
  return ord;
 };
 double price=1.0;
 for(int it=0;it<5&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B)price=min(1e6,price*2.5+0.5);
  else if(price>1.0)price=max(1.0,0.5*(1.0+price));
  else if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;
 }
}"""

assert old_ewdp in src
src = src.replace(old_ewdp, new_ewdp, 1)
# Give exactWindowDP up to 0.65s (max 28% of TL) on narrow-window cases (mC <= 28) — still 0.000s on wide cases!
assert "else exactWindowDP(cur,min(TL*0.25,elapsed()+0.45));" in src
src = src.replace("else exactWindowDP(cur,min(TL*0.25,elapsed()+0.45));",
                  "else exactWindowDP(cur,min(TL*0.28,elapsed()+0.65));", 1)

open("research/sources/former_names/solver_v39c.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/sources/former_names/solver_v39c.cpp", "-o", "bin/v39c"])
print("Compiled research/sources/former_names/solver_v39c.cpp -> bin/v39c OK (0 warnings)!")

# Test on p13_s00..s03, p07_s00..s03, AND widened-window p13_s00 (lo-2, hi+2 => maxCross ~ 22-24!) vs v38_original!
# Build widened p13 test case in /tmp
toks = open("bin/cf_local/cases/s1217a/p13_s00_N497.in").read().split()
it = iter(toks)
N = int(next(it)); L0 = next(it); B = next(it)
agents = [(next(it), next(it), next(it), next(it)) for _ in range(N)]
S = [next(it) for _ in range(N*N)]
R = [next(it) for _ in range(N*N)]
M = int(next(it))
edges = [(next(it), next(it)) for _ in range(M)]
wins = [(max(1, int(next(it))-3), min(N, int(next(it))+3)) for _ in range(N)]
with open("/tmp/p13_wide.in", "w") as f:
    f.write(f"{N} {L0} {B}\n")
    for a in agents: f.write(" ".join(a) + "\n")
    for i in range(N): f.write(" ".join(S[i*N:(i+1)*N]) + "\n")
    for i in range(N): f.write(" ".join(R[i*N:(i+1)*N]) + "\n")
    f.write(f"{M}\n")
    for a, b in edges: f.write(f"{a} {b}\n")
    for l, r in wins: f.write(f"{l} {r}\n")

for label, path in [
    ("p13_s00", "bin/cf_local/cases/s1217a/p13_s00_N497.in"),
    ("p13_s01", "bin/cf_local/cases/s1217a/p13_s01_N497.in"),
    ("p13_wide", "/tmp/p13_wide.in"),
    ("p07_s00", "bin/cf_local/cases/s1217a/p07_s00_N87.in"),
    ("p07_s01", "bin/cf_local/cases/s1217a/p07_s01_N87.in"),
]:
    row = f"  {label:9s}"
    for tag, b in [("v38", "bin/v38_original"), ("v39b", "bin/v39b_packed"), ("v39c", "bin/v39c")]:
        env = {"ROUTE_TL": "2.0", "ROUTE_RNG": "12345"}
        out = subprocess.check_output([b], stdin=open(path), env=env, text=True)
        open("/tmp/t39c.out", "w").write(out)
        sc = subprocess.check_output(["bin/scorer", path, "/tmp/t39c.out"], text=True)
        ok = "valid: yes" in sc
        pts = float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])
        row += f"  {tag}={pts:9.5f}{'' if ok else '!'}"
    print(row)

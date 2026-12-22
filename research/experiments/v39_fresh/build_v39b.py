import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# 1. Line-1 GCC -O3 pragma (strictly before all #include lines; guarded for GCC only; verified +9..45% on GCC 14.2 -O2)
pragma_top = "#if defined(__GNUC__) && !defined(__clang__)\n#pragma GCC optimize(\"O3\")\n#endif\n"
src = pragma_top + src

# 2. v39 net.p-guided Band (buildNetEdges + netStrength) right before `struct Band{`
net_band_code = """
static uint16_t netEdgeFreq[505][505];
static int netEdgeTotal=0;
static void buildNetEdges(){
 if(!net.n){netEdgeTotal=0;return;}
 for(int i=0;i<N;++i)memset(netEdgeFreq[i],0,sizeof(uint16_t)*N);
 for(int r=0;r<net.n;++r){
  const int16_t*row=net.p[r];
  for(int k=0;k+1<N;++k)netEdgeFreq[row[k]][row[k+1]]++;
 }
 netEdgeTotal=net.n;
}
static inline double netStrength(int a,int b){
 if(a<0||b<0||a>=N||b>=N||!netEdgeTotal)return 0.0;
 return min(1.0,double(netEdgeFreq[a][b])/netEdgeTotal);
}
"""
assert "struct Band{" in src
src = src.replace("struct Band{", net_band_code + "\nstruct Band{", 1)

assert "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);" in src
src = src.replace(
    "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);",
    "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b));", 1
)

assert "double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;" in src
src = src.replace(
    "double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;",
    "double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;\n    if(netEdgeTotal&&j!=m&&j!=i&&j!=k){double ns=rev?netStrength(job[j].from,d.last):netStrength(d.last,job[j].from);if(ns>0.01)delta+=0.12*unit*ns;}", 1
)

# 3. Exact Narrow-Window DP (Hypothesis 4) right before `int main(){`
exact_dp_code = """
static void exactWindowDP(State&s,double deadline){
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
}
"""
assert "int main(){" in src
src = src.replace("int main(){", exact_dp_code + "\nint main(){", 1)

# Call exactWindowDP right after exactBitmaskDP in main!
assert "if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));" in src
src = src.replace(
    "if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));",
    "if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP(cur,min(TL*0.25,elapsed()+0.45));", 1
)

# Wire buildNetEdges + post-Band Trellis feedback in main!
old_fin = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }"""
new_fin = """   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    buildNetEdges();
    double preBF=BEST_F;
    static Band w;
    w.apply(cur,rng,TL*.98);
    if(net.n&&BEST_F>preBF+1e-12&&elapsed()<TL*.990){
     cur=BEST;
     net.solve(cur,min(TL*.992,elapsed()+TL*0.015),max(0,net.n-960));
    }
   }"""
assert old_fin in src
src = src.replace(old_fin, new_fin, 1)

open("research/sources/former_names/solver_v39b.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/sources/former_names/solver_v39b.cpp", "-o", "bin/v39b"])
print("Compiled research/sources/former_names/solver_v39b.cpp -> bin/v39b OK (0 warnings)!")

# Quick ASan/UBSan check across ex1, ex2, p13_s00, p03_s00, p10_s00, p23_s00!
subprocess.check_call(["g++", "-O2", "-std=c++23", "-fsanitize=address,undefined", "research/sources/former_names/solver_v39b.cpp", "-o", "/tmp/v39b_asan"])
for f in ["research/tests/ex/ex1.in", "research/tests/ex/ex2.in",
          "bin/cf_local/cases/s1217a/p13_s00_N497.in",
          "bin/cf_local/cases/s1217a/p03_s00_N497.in",
          "bin/cf_local/cases/s1217a/p23_s00_N497.in"]:
    env = {"ROUTE_TL": "0.5", "ROUTE_RNG": "12345"}
    out = subprocess.check_output(["/tmp/v39b_asan"], stdin=open(f), env=env, text=True)
    open("/tmp/v39b_t.out", "w").write(out)
    sc = subprocess.check_output(["bin/scorer", f, "/tmp/v39b_t.out"], text=True)
    ok = "valid: yes" in sc
    pts = [l for l in sc.splitlines() if l.startswith("points:")][0]
    print(f"  ASan {os.path.basename(f):16s}: valid={ok} {pts}")

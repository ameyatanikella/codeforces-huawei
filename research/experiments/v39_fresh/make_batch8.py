#!/usr/bin/env python3
"""Generate Batch 8 clean single-change structural variants from solver_v38_original.cpp."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()
OUT = "research/experiments/v39_fresh/batch8"
os.makedirs(OUT, exist_ok=True)

def write_and_check(name, code):
    p = os.path.join(OUT, f"{name}.cpp")
    b = os.path.join(OUT, f"{name}")
    open(p, "w").write(code)
    r = subprocess.run(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", p, "-o", b],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print(f"COMPILE FAILED {name}:\n{r.stderr}", file=sys.stderr)
        sys.exit(1)
    if r.stderr.strip():
        print(f"WARN {name}: {r.stderr.strip()[:300]}")
    # quick sanity on ex1
    if os.path.exists("research/tests/ex/ex1.in"):
        outf = os.path.join(OUT, f"{name}_ex1.out")
        env = os.environ.copy(); env["ROUTE_TL"] = "0.5"
        subprocess.check_call([b], stdin=open("research/tests/ex/ex1.in"), stdout=open(outf, "w"), env=env)
        sc = subprocess.check_output(["bin/scorer", "research/tests/ex/ex1.in", outf], text=True)
        assert "valid: yes" in sc, f"ex1 invalid for {name}: {sc}"
    print(f"OK {name}")

# j1_cut_dual: chainStep chooses which of the 3 cuts to reopen by dual opportunity loss
# (res[x] + bid[y] - raw_link_val), matching rescue() and weak() in chainStep!
j1 = BASE
old_cut = """ for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  uint32_t e=junction[x][y];
  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);
  if(z<low)g=k,low=z;
 }"""
new_cut = """ for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  uint32_t e=junction[x][y];
  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-(res[x]+bid[y]);
  if(z<low)g=k,low=z;
 }"""
assert old_cut in j1
j1 = j1.replace(old_cut, new_cut, 1)
write_and_check("j1_cut_dual", j1)

# j2_dyn_invq: Keep top-24 static incoming candidates invCand[v], dynamically rerank
# into invQ[v][0..11] using current dC, window slack, forgone outgoing link, tax, trust!
j2 = BASE
old_prep = """static int invK,invQ[505][12],nr[505];
static void prepareIncoming(){
 for(int v=0;v<N;v++){
  int n=0;double rank[12];
  for(int u=0;u<N;u++){
   if(weight[u][v]<-1e6)continue;
   double x=weight[u][v]-alpha*res[u];int t=min(11,n);
   if(n==12&&x<=rank[11])continue;
   while(t&&x>rank[t-1])rank[t]=rank[t-1],invQ[v][t]=invQ[v][t-1],t--;
   rank[t]=x;invQ[v][t]=u;n=min(12,n+1);
  }
  nr[v]=n;
 }
}"""
new_prep = """static int invK,invQ[505][12],nr[505];
static int invCand[505][24],nInvCand[505];
static void prepareIncoming(){
 for(int v=0;v<N;v++){
  int n=0;double rank[24];
  for(int u=0;u<N;u++){
   if(weight[u][v]<-1e6)continue;
   double x=weight[u][v]-alpha*res[u];int t=min(23,n);
   if(n==24&&x<=rank[23])continue;
   while(t&&x>rank[t-1])rank[t]=rank[t-1],invCand[v][t]=invCand[v][t-1],t--;
   rank[t]=x;invCand[v][t]=u;n=min(24,n+1);
  }
  nInvCand[v]=n;
  nr[v]=min(12,n);
  for(int t=0;t<nr[v];t++)invQ[v][t]=invCand[v][t];
 }
}
static void rerankIncoming(const State&s,int v){
 int m=nInvCand[v];
 if(!m)return;
 int j=s.pos[v],cnt=0;
 double r=1./(.001+38*min(.01,s.invQG));
 double key[12],scale=0.002+100.0*s.invQG;
 int*row=invQ[v];
 for(int idx=0;idx<m;idx++){
  int u=invCand[v][idx];
  int i=s.pos[u],nx=s.at(i+1);
  double join=sv(u,v)*s.invQG-0.002*rv(u,v),lost=nx<0?0:sv(u,nx)*s.invQG-0.002*rv(u,nx);
  int dv=WindowPenalty::distance(v,i+(i<j)),du=WindowPenalty::distance(u,j-(i<j));
  ll dCv,dCu;
  if(i<j){
   ll om=s.PO[j]-s.PO[i+1],pm=s.PP[j]-s.PP[i+1];
   dCv=O[v]*pm-PIN[v]*om;
   dCu=om*PIN[u]-pm*O[u];
  }else{
   ll om1=s.PO[i+1]-s.PO[j+1],pm1=s.PP[i+1]-s.PP[j+1],om2=s.PO[i]-s.PO[j],pm2=s.PP[i]-s.PP[j];
   dCv=om1*PIN[v]-pm1*O[v];
   dCu=O[u]*pm2-PIN[u]*om2;
  }
  double penV=scale*min(0.5,0.06*dv)+clamp(0.65*double(dCv)*INV_B,-0.5*scale,2.0*scale);
  double penU=scale*min(0.5,0.06*du)+clamp(0.65*double(dCu)*INV_B,-0.5*scale,2.0*scale);
  double forgone=nx<0?0:lost-bid[nx];
  double value=join-rent*tax[u][v]-gammaX*forgone-(1-gammaX)*res[u]*alpha-min(penV,penU)-scale*(0.25*abs(i-j)/N);
  if(nx>=0)value-=prior*scale*(trust[u]/16.0);
  if(idx==0)value+=.35*scale;
  value=value*(r*4.9)-drop*(i+1==j);
  if(cnt==12&&value<=key[11])continue;
  int k=min(11,cnt);
  while(k&&key[k-1]<value){key[k]=key[k-1];row[k]=row[k-1];--k;}
  key[k]=value;row[k]=u;
  if(cnt<12)cnt++;
 }
 nr[v]=cnt;
}"""
assert old_prep in j2
j2 = j2.replace(old_prep, new_prep, 1)
old_rr = """    if((iters&511)==0){
     int u=int((iters>>8)%N);
     rerank(s,u);
     rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);
    }"""
new_rr = """    if((iters&511)==0){
     int u=int((iters>>8)%N);
     rerank(s,u);
     rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);
     if(invK){rerankIncoming(s,u);rerankIncoming(s,(u+1)%N);}
    }"""
assert old_rr in j2
j2 = j2.replace(old_rr, new_rr, 1)
write_and_check("j2_dyn_invq", j2)

# j3_bigtre_cut89: Zero-overhead row-major BigTrellis (12K deduped snapshots + save BEST,
# fast mid-anneal mwin=1000, cutoff=0.89, early-stop Band feeding into post-Band BigTrellis!)
j3 = BASE
old_tre_cfg = """ static constexpr int M=3841,H=8192,K=12288,J=4096;
 struct Arc{short v,prev;};
 struct Front{int tail,next;double score;};
 struct Set{U64 key;int head;ll tokens;U64 sig;};
 struct Map{
  Set cells[M+1];int count=0;
  int row[H]={};
  int16_t first[4][J],next[4][M+1];
  void init(){count=0;memset(row,0,sizeof(row));memset(first,0,sizeof first);}
  int slot(U64 x){
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>(64-13);
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   return g;
  }
  int add(U64 x,U64 sig=0){
   int&i=row[slot(x)];
   if(!i){
    i=++count;cells[i]={x,-1,0,sig};
    for(int b=0;b<4;b++){
     auto &w=first[b][(sig>>(b*12))&(J-1)];
     next[b][i]=w;w=i;
    }
   }
   return i;
  }
 } tables[2];"""
new_tre_cfg = """ static constexpr int M=12289,H=32768,K=32768,J=16384;
 struct Arc{short v,prev;};
 struct Front{int tail,next;double score;};
 struct Set{U64 key;int head;ll tokens;U64 sig;};
 struct Map{
  Set cells[M+1];int count=0;
  int row[H]={};
  int16_t first[4][J],next[4][M+1];
  void init(){count=0;memset(row,0,sizeof(row));memset(first,0,sizeof first);}
  int slot(U64 x){
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>(64-15);
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   return g;
  }
  int add(U64 x,U64 sig=0){
   int&i=row[slot(x)];
   if(!i){
    i=++count;cells[i]={x,-1,0,sig};
    for(int b=0;b<4;b++){
     auto &w=first[b][(sig>>(b*14))&(J-1)];
     next[b][i]=w;w=i;
    }
   }
   return i;
  }
 } tables[2];"""
assert old_tre_cfg in j3
j3 = j3.replace(old_tre_cfg, new_tre_cfg, 1)
old_tre_init = """ int n=0;
 int size=3840;
 double start=0.283,next=start;

 Trellis(){RNG r(93979);
  for(int z=0;z<512;z++){
   key[z]=(r.next()&~511ull)|z;
   if(z<505)tag[z]=r.next()&~(U64(J-1)<<((z&3)*12));
  }
 }
 void save(const State&s,double frac){
  if(frac<next||n>=size||n>=M-1)return;
  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;
 }"""
new_tre_init = """ int n=0;
 long lastAcc=-1;
 int size=12000;
 double start=0.25,next=start;

 Trellis(){RNG r(93979);
  for(int z=0;z<512;z++){
   key[z]=(r.next()&~511ull)|z;
   if(z<505)tag[z]=r.next()&~(U64(J-1)<<((z&3)*14));
  }
 }
 void save(const State&s,double frac,long acc=-1){
  if(frac<next||n>=size||n>=M-64)return;
  if(acc>=0&&acc==lastAcc){next=max(next+(.985-start)/size,frac);return;}
  lastAcc=acc;
  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;
 }
 void forceSave(const State&s){
  if(n<M-1)copy_n(s.p.data(),N,p[n++]);
 }"""
assert old_tre_init in j3
j3 = j3.replace(old_tre_init, new_tre_init, 1)
j3 = j3.replace("(from.sig>>(12*b))&(J-1)", "(from.sig>>(14*b))&(J-1)", 1)
j3 = j3.replace("if(mainPass&&shortlist)net.save(s,frac);", "if(mainPass&&shortlist)net.save(s,frac,accepted);", 1)
j3 = j3.replace("net.solve(b,deadline,max(0,net.n-960));", "net.solve(b,deadline,max(0,net.n-1000));", 1)
# Band early stop + post-Band Trellis + cutoff=0.89
old_band_apply = """ void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
  }
 }"""
new_band_apply = """ int apply(State&s,RNG&rng,double stop,int maxIdle=40){
  int idle=0,imps=0;
  while(elapsed()<stop&&idle<maxIdle){
   double bf=s.F();
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
   if(s.F()>bf+1e-12){idle=0;imps++;net.forceSave(s);}
   else idle++;
  }
  return imps;
 }"""
assert old_band_apply in j3
j3 = j3.replace(old_band_apply, new_band_apply, 1)
old_main_post = """   double cutoff=.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;

   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }"""
new_main_post = """   double cutoff=.89;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;

   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.055));
    static Band w;
    int imps=w.apply(cur,rng,TL*.98,40);
    if(imps&&net.n&&elapsed()<TL*.985)net.solve(cur,TL*.99);
   }"""
assert old_main_post in j3
j3 = j3.replace(old_main_post, new_main_post, 1)
write_and_check("j3_bigtre_cut89", j3)

# j4_cut92: Pure cutoff=0.92 control (reclaim idle Band tail back into anneal)
j4 = BASE.replace("double cutoff=.82;", "double cutoff=.92;", 1)
write_and_check("j4_cut92", j4)

# j5_mtre_no_reset: Mid-anneal Trellis updates BEST without collapsing SA walk s back to BEST
j5 = BASE
old_mtre_rst = """    if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B){
     s=BEST;
     if(soft){
      // The incumbent is legal. No prefix charge survives this replacement.
      win.total=0;
      win.init(s);
     }
    }"""
new_mtre_rst = """    (void)f; // keep BEST improvement without resetting SA trajectory"""
assert old_mtre_rst in j5
j5 = j5.replace(old_mtre_rst, new_mtre_rst, 1)
write_and_check("j5_mtre_no_reset", j5)

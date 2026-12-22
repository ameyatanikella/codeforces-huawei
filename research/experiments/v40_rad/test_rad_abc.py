import os, re, glob, math, subprocess, tempfile, statistics
from concurrent.futures import ThreadPoolExecutor

BASE_SRC = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

def make_gls(src):
    # Radical A: Guided Local Search (GLS) — penalize high-regret/high-tax edges of BEST in junction[]
    # during a mid-anneal escape phase [0.42..0.56] and [0.68..0.78], while keeping true junction_orig for offerBest/deltaF!
    # Wait: even cleaner — add static int glsPen[505][505] (in milligain units, subtracted from dGi ONLY in anneal scoring, NEVER in State!)
    # Actually simplest & fastest zero-overhead way:
    # Keep a backup uint32_t juncOrig[505][505]; during GLS escape window [0.45..0.58], add risk penalty to junction[u][v]
    # for the worst K edges of BEST? NO! Modifying junction[] would corrupt State.Gi/Ei!
    # Instead: at frac==0.46 and frac==0.70, apply a targeted GLS-guided Ruin-and-Recreate / Edge-Breaking kick to `s`
    # + temporary GLS penalty array `double glsEdge[505][505]` applied ONLY inside `d` in anneal's acceptance test (zero overhead when !glsActive)!
    s = src
    gls_decl = """static bool glsActive=false;
static double glsPen[505][505];
static int glsCount[505][505];
static void glsUpdate(const State&b,double unit){
 if(b.p.empty())return;
 vector<pair<double,pair<int,int>>> cand;
 double invQG=b.invQG;
 for(int k=0;k+1<N;++k){
  int u=b.p[k],v=b.p[k+1];
  double w=sv(u,v)*invQG-0.002*rv(u,v);
  // Badness: regret vs res[u]+bid[v] plus Smith tax
  double bad=max(0.0, res[u]+bid[v]-w) + 0.35*tax[u][v];
  double util=bad/(1.0+glsCount[u][v]);
  cand.push_back({util,{u,v}});
 }
 sort(cand.begin(),cand.end(),[](auto&a,auto&b){return a.first>b.first;});
 int K=min((int)cand.size(),max(8,N/20));
 for(int i=0;i<K;++i){
  int u=cand[i].second.first,v=cand[i].second.second;
  glsCount[u][v]++;
  glsPen[u][v]+=0.35*unit;
 }
}
static inline double glsDelta(const State&s,const Move&m){
 if(!glsActive||m.type!=0)return 0.0;
 int a=m.a,b=m.b,c=m.c;
 int pa=a?s.p[a-1]:-1,x1=s.p[a],xb=s.p[b-1],y1=s.p[b],yc=s.p[c],nc=c+1<N?s.p[c+1]:-1;
 double pen=0.0;
 if(pa>=0)pen+=glsPen[pa][y1]-glsPen[pa][x1];
 pen+=glsPen[yc][x1]-glsPen[xb][y1];
 if(nc>=0)pen+=glsPen[xb][nc]-glsPen[yc][nc];
 return -pen;
}
"""
    s = s.replace("static void anneal(", gls_decl + "\nstatic void anneal(", 1)
    # Initialize gls in anneal
    old_init = " double nextMerge=.625;"
    new_init = """ double nextMerge=.625;
 int glsStage=0;
 if(mainPass&&shortlist){glsActive=false;for(int i=0;i<N;++i){memset(glsPen[i],0,sizeof(double)*N);memset(glsCount[i],0,sizeof(int)*N);}}"""
    assert old_init in s
    s = s.replace(old_init, new_init, 1)

    old_frac = "   double frac=(t-start)*invDur;fraction=frac;"
    new_frac = """   double frac=(t-start)*invDur;fraction=frac;
   if(mainPass&&shortlist){
    if(glsStage==0&&frac>=0.42&&!BEST.p.empty()){glsUpdate(BEST,scale);glsActive=true;adj=min(1.0,adj+0.55);glsStage=1;}
    else if(glsStage==1&&frac>=0.52){glsActive=false;glsStage=2;}
    else if(glsStage==2&&frac>=0.66&&!BEST.p.empty()){glsUpdate(BEST,scale);glsActive=true;adj=min(1.0,adj+0.45);glsStage=3;}
    else if(glsStage==3&&frac>=0.75){glsActive=false;glsStage=4;}
   }"""
    assert old_frac in s
    s = s.replace(old_frac, new_frac, 1)

    old_d = "  double d=deltaF(s,m,1,price);"
    new_d = "  double d=deltaF(s,m,1,price)+glsDelta(s,m);"
    assert old_d in s
    s = s.replace(old_d, new_d, 1)
    return s

def make_dynpref_blockswap(src):
    # Radical C:
    # 1. Rebuild preferred[] (top 36 instead of 24? Keep 24 stride for simplicity, OR rebuild preferred[] AFTER edgePrices in anneal!)
    #    AND dynamically refresh invQ[] periodically using live state (like rerank does for PREF!)
    # 2. Replace dead braid() with guided 2-block equal/near-equal swap (L1 in 1..10, |L1-L2|<=1) that preserves middle windows!
    s = src
    # 1. Rebuild preferred + PREF after edgePrices(1.0/max(1.0,Qsum+s.G)) in anneal, using stronger toll=0.45 when cGap is high!
    old_ep = " if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));"
    new_ep = """ if(heat>.5&&N>=50){
  edgePrices(1.0/max(1.0,Qsum+s.G));
  makeCandidates();
 }"""
    assert old_ep in s
    s = s.replace(old_ep, new_ep, 1)

    # 2. Live refresh of invQ[v] inside the 512-iter rerank loop!
    # Wait: rerank uses preferred[u]. Let's also allow a live incoming candidate list invCand[v] of size 24 built in prepareIncoming,
    # and rerank invQ[v] using live Smith cost + window distance + regret!
    old_pi = """static int invK,invQ[505][12],nr[505];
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
    new_pi = """static int invK,invQ[505][24],nr[505];
static vector<int>invPref[505];
static void prepareIncoming(){
 for(int v=0;v<N;v++){
  invPref[v].clear();
  int n=0;double rank[24];
  for(int u=0;u<N;u++){
   if(weight[u][v]<-1e6)continue;
   double x=weight[u][v]-alpha*res[u];int t=min(23,n);
   if(n==24&&x<=rank[23])continue;
   while(t&&x>rank[t-1])rank[t]=rank[t-1],invQ[v][t]=invQ[v][t-1],t--;
   rank[t]=x;invQ[v][t]=u;n=min(24,n+1);
  }
  nr[v]=n;
  for(int i=0;i<n;++i)invPref[v].push_back(invQ[v][i]);
 }
}
static void rerankInv(const State&s,int v){
 int j=s.pos[v],cnt=0;
 double key[24],scale=0.002+100.0*s.invQG;
 int p=s.at(j-1);
 for(int u:invPref[v]){
  int i=s.pos[u];
  double join=sv(u,v)*s.invQG-0.002*rv(u,v);
  int du=WindowPenalty::distance(u,j-(i<j));
  ll dCu=0;
  if(i<j){ll om=s.PO[j]-s.PO[i+1],pm=s.PP[j]-s.PP[i+1];dCu=om*PIN[u]-pm*O[u];}
  else{ll om=s.PO[i]-s.PO[j],pm=s.PP[i]-s.PP[j];dCu=O[u]*pm-PIN[u]*om;}
  double pen=scale*min(0.5,0.06*du)+clamp(0.65*double(dCu)*INV_B,-0.5*scale,2.0*scale);
  double val=join-rent*tax[u][v]-alpha*res[u]-pen-scale*(0.2*abs(i-j)/N)-(i+1==j?2.0*scale:0.0);
  int k=cnt++;
  while(k&&key[k-1]<val){key[k]=key[k-1];invQ[v][k]=invQ[v][k-1];--k;}
  key[k]=val;invQ[v][k]=u;
 }
}"""
    assert old_pi in s
    s = s.replace(old_pi, new_pi, 1)
    s = s.replace("rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);",
                  "rerank(s,(u+1)%N);rerankInv(s,u);rerankInv(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);", 1)

    # 3. Replace braid() with wider block-swap (L1 in 1..10, L2 in max(1,L1-1)..min(10,L1+1))
    old_braid_call = "  }else if(shortlist && (rng.s>>60)<(unsigned)mode){\n   if(!((rng.s&7)?braid(s,rng,m,width,bias):four(s,rng,m,width,bias)))continue;"
    new_braid_call = "  }else if(shortlist && (rng.s>>60)<(unsigned)mode){\n   if(!((rng.s&7)?braid(s,rng,m,10,12):four(s,rng,m,width,bias)))continue;"
    assert old_braid_call in s
    s = s.replace(old_braid_call, new_braid_call, 1)
    return s

def make_sym2opt(src):
    # Radical D: Adaptive 2-opt segment reversal ONLY when instance has high symmetry (symCorr > 0.70) and M == 0!
    s = src
    sym_code = """static bool HIGH_SYM=false;
static void detectSym(){
 if(N<30){HIGH_SYM=false;return;}
 for(int u=0;u<N;++u)if(!succ[u].empty()){HIGH_SYM=false;return;}
 double sx=0,sy=0,sxx=0,syy=0,sxy=0;int cnt=0;
 int step=max(1,(N*(N-1)/2)/4000);int idx=0;
 for(int i=0;i<N;++i)for(int j=i+1;j<N;++j){
  if((idx++)%step)continue;
  double a=sv(i,j),b=sv(j,i);
  sx+=a;sy+=b;sxx+=a*a;syy+=b*b;sxy+=a*b;cnt++;
 }
 double mx=sx/cnt,my=sy/cnt;
 double num=sxy-cnt*mx*my,den=sqrt(max(1e-18,(sxx-cnt*mx*mx)*(syy-cnt*my*my)));
 HIGH_SYM=(num/den)>0.72;
}
static bool tryRev2Opt(State&s,WindowPenalty&w,RNG&rng,double invT,double price,double pressure){
 // Pick a bad or random vertex u, find a preferred neighbor v (u->v or v->u), reverse segment between them!
 int u=(BADN&&(rng.next()&3)==0)?BADA[rng.range(BADN)]:rng.range(N);
 if(!PREFN[u])return false;
 int v=PREF[u*24+rng.range(min(PREFN[u],12))]&65535;
 int i=s.pos[u],j=s.pos[v];
 if(abs(i-j)<2)return false;
 int a,b;
 if(i<j){
  // connect u (at i) -> v (at j): reverse [i+1..j]
  a=i+1;b=j;
 }else{
  // connect v (at j) -> u (at i) or u->v: reverse [j..i-1]
  a=j;b=i-1;
 }
 if(b-a>64)return false;
 // Compute exact dGi, dEi, dC, window diff!
 int diff=-w.prefix[b+1]+w.prefix[a];
 if(!w.total)diff=0;
 ll dGi=0,dEi=0;
 // boundary edges: (a-1)->a becomes (a-1)->b; b->(b+1) becomes a->(b+1)
 int pa=a?s.p[a-1]:N,nb=b+1<N?s.p[b+1]:N;
 uint32_t ob=junction[pa][s.p[a]]+junction[s.p[b]][nb];
 uint32_t nbj=junction[pa][s.p[b]]+junction[s.p[a]][nb];
 dGi+=int(nbj&524287)-int(ob&524287);
 dEi+=int(nbj>>19)-int(ob>>19);
 // internal reversed edges + cost + windows
 ll dC=0;
 ll prefO=0,prefP=0;
 for(int k=a;k<=b;++k){
  int x=s.p[k],nk=a+b-k;
  int d=WindowPenalty::distance(x,nk);
  if(d>8)return false;
  diff+=d*w.multiplier[x];
  if(k<b){
   uint32_t olde=junction[x][s.p[k+1]],newe=junction[s.p[k+1]][x];
   dGi+=int(newe&524287)-int(olde&524287);
   dEi+=int(newe>>19)-int(olde>>19);
  }
  // Exact cost change of reversing [a..b]: sum_{a<=p<q<=b} (O[q]*PIN[p] - O[p]*PIN[q])
  dC+=O[x]*prefP - PIN[x]*prefO;
  prefO+=O[x];prefP+=PIN[x];
 }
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
}
"""
    s = s.replace("static void anneal(", sym_code + "\nstatic void anneal(", 1)
    s = s.replace(" propagateWindows();", " propagateWindows();\n detectSym();", 1)
    old_hb = "  if(shortlist&&iters%GRate==0){"
    new_hb = "  if(soft&&HIGH_SYM&&(iters&31)==17){if(tryRev2Opt(s,win,rng,invT,price,pressure))++accepted;continue;}\n  if(shortlist&&iters%GRate==0){"
    assert old_hb in s
    s = s.replace(old_hb, new_hb, 1)
    return s

def make_coarsen_pair(src):
    # Radical B: True Multilevel Coarsening (N -> ~N/2) BEFORE main anneal!
    # Contract high-value compatible pairs (u->v) into 2-node super-agents (no internal prec conflict, low Smith inversion),
    # solve the N/2 problem with a fast 0.25*TL SA (with 2-slot stride windows!), expand back to N, and hand to main anneal!
    # Wait: even cleaner — run a 0.25*TL "chain-locked" SA inside anneal where pairs (u,v) from a max-weight greedy matching
    # are glued as indivisible length-2 super-blocks (via coalFwd/coalBwd? No, true N/2 coarse state with exact cost/G/E!),
    # then expand to N for the remaining 0.75*TL!
    s = src
    # Build a clean standalone coarseSA() called right before main anneal on N>=200!
    coarse_code = """static vector<int> coarsePreSolve(const vector<int>&initP,RNG&rng,double deadline){
 if(N<200)return initP;
 // 1. Greedy max-weight matching on directed pairs (u->v) with zero prec cycle and compatible windows
 // Edge score = w(u,v) - 0.5*tax[u][v] - 0.5*(res[u]+bid[v])
 struct Cand{double w;int u,v;};
 vector<Cand> cands;
 double invQG=1.0/QG_EST;
 for(int u=0;u<N;++u){
  for(int v:preferred[u]){
   if(u==v||!canBeAdj(u,v))continue;
   if(isAnc(v,u))continue;
   // Check window overlap for (u,v)
   if(max(lo[u],lo[v]-1)>min(hi[u],hi[v]-1))continue;
   double w=sv(u,v)*invQG-0.002*rv(u,v)-0.5*tax[u][v]-0.45*(res[u]+bid[v]);
   cands.push_back({w,u,v});
  }
 }
 sort(cands.begin(),cands.end(),[](const Cand&a,const Cand&b){return a.w>b.w;});
 // Union-find + DAG cycle check for super-nodes of size 2 (chains of length 2)
 vector<int> paired(N,0),nxtPair(N,-1),comp(N);
 iota(comp.begin(),comp.end(),0);
 // Check transitive closure for cycle prevention when contracting u->v:
 // Contracting u->v creates a cycle iff there is a path u -> ... -> x -> ... -> v with x != u,v, which is ALREADY checked by !hasInter(u,v) in canBeAdj!
 // Wait: contracting multiple pairs simultaneously can create a cycle in the quotient DAG!
 // Maintain quotient DAG reachability bitset (up to 505 nodes) to guarantee 100% acyclic contraction!
 int W=(N+63)/64;
 vector<vector<uint64_t>> reach(N,vector<uint64_t>(W,0));
 for(int u=0;u<N;++u){
  reach[u][u>>6]|=1ULL<<(u&63);
  for(int w=0;w<ANC_W;++w)reach[u][w]|=DESC_BS[(size_t)u*ANC_W+w];
 }
 int merged=0;
 int targetPairs=N/3;
 for(const auto&c:cands){
  if(merged>=targetPairs)break;
  int u=c.u,v=c.v;
  if(paired[u]||paired[v])continue;
  // Can contract u->v iff no path from v to u AND no intermediate node z with u->z->v in current quotient
  if((reach[v][u>>6]>>(u&63))&1ULL)continue;
  bool inter=false;
  for(int z=0;z<N;++z){
   if(z==u||z==v||paired[z]==2)continue;
   if(((reach[u][z>>6]>>(z&63))&1ULL)&&((reach[z][v>>6]>>(v&63))&1ULL)){inter=true;break;}
  }
  if(inter)continue;
  paired[u]=1;paired[v]=2;nxtPair[u]=v;merged++;
  // Merge reachability: everything reaching u or v now reaches union(reach[u], reach[v])
  vector<uint64_t> uni(W);
  for(int w=0;w<W;++w)uni[w]=reach[u][w]|reach[v][w];
  reach[u]=uni;reach[v]=uni;
  for(int x=0;x<N;++x){
   if(((reach[x][u>>6]>>(u&63))&1ULL)||((reach[x][v>>6]>>(v&63))&1ULL)){
    for(int w=0;w<W;++w)reach[x][w]|=uni[w];
   }
  }
 }
 if(merged<N/6)return initP;
 // Build coarse super-items
 struct Super{vector<int> nodes;ll o,p;int head,tail,lo,hi;};
 vector<Super> S;
 vector<int> node2s(N,-1);
 for(int u=0;u<N;++u){
  if(paired[u]==2)continue;
  int id=(int)S.size();
  Super sp;
  if(paired[u]==1){
   int v=nxtPair[u];
   sp.nodes={u,v};sp.o=O[u]+O[v];sp.p=PIN[u]+PIN[v];sp.head=u;sp.tail=v;
   sp.lo=max(lo[u],lo[v]-1);sp.hi=min(hi[u],hi[v]-1);
   node2s[u]=node2s[v]=id;
  }else{
   sp.nodes={u};sp.o=O[u];sp.p=PIN[u];sp.head=u;sp.tail=u;
   sp.lo=lo[u];sp.hi=hi[u];
   node2s[u]=id;
  }
  S.push_back(sp);
 }
 int M=(int)S.size();
 vector<vector<int>> cSucc(M),cPred(M);
 {
  vector<vector<char>> seen(M,vector<char>(M,0));
  for(int u=0;u<N;++u)for(int v:succ[u]){
   int a=node2s[u],b=node2s[v];
   if(a!=b&&!seen[a][b]){seen[a][b]=1;cSucc[a].push_back(b);cPred[b].push_back(a);}
  }
 }
 // Build valid initial coarse topo order by EDF / Smith ratio
 vector<int> indeg(M,0);
 for(int a=0;a<M;++a)for(int b:cSucc[a])indeg[b]++;
 vector<int> ord;ord.reserve(M);
 vector<char> used(M,0);
 for(int step=0;step<M;++step){
  int best=-1;double bestK=-1e30;
  for(int a=0;a<M;++a)if(!used[a]&&indeg[a]==0){
   double k=S[a].o?(double)S[a].p/S[a].o:1e12;
   k-=0.001*S[a].hi;
   if(k>bestK){bestK=k;best=a;}
  }
  if(best<0)return initP;
  used[best]=1;ord.push_back(best);
  for(int b:cSucc[best])indeg[b]--;
 }
 // Expand helper
 auto expand=[&](const vector<int>&co){
  vector<int> p;p.reserve(N);
  for(int a:co)for(int u:S[a].nodes)p.push_back(u);
  return p;
 };
 // Fast coarse SA on M super-items (block rotations + swaps, soft windows + true F!)
 vector<int> pos(M);for(int i=0;i<M;++i)pos[ord[i]]=i;
 vector<int> slotPos(M+1,0);
 auto calcSlots=[&](){slotPos[0]=0;for(int i=0;i<M;++i)slotPos[i+1]=slotPos[i]+(int)S[ord[i]].nodes.size();};
 calcSlots();
 auto evalFull=[&](const vector<int>&co,int&winV,ll&costOut)->double{
  ll ctx=L0,cost=0,Gi=0,Ei=0;winV=0;int posk=0;
  int prev=-1;
  for(int a:co){
   for(int u:S[a].nodes){
    cost+=PIN[u]*ctx+POUT[u]*O[u];ctx+=O[u];
    if(prev>=0){uint32_t e=sr(prev,u);Gi+=e&0x1FFFFu;Ei+=e>>17;}
    prev=u;
    if(posk<lo[u])winV+=lo[u]-posk;
    else if(posk>hi[u])winV+=posk-hi[u];
    posk++;
   }
  }
  costOut=cost;
  return logq(Gi*0.001)-(double)cost*INV_B-0.002*(Ei*0.001);
 };
 int curW=0;ll curC=0;
 double curF=evalFull(ord,curW,curC);
 vector<int> bestOrd=ord;int bestW=curW;ll bestC=curC;double bestF=curF;
 // Precompute top-12 coarse neighbors per super-node
 vector<vector<int>> cPref(M);
 for(int a=0;a<M;++a){
  vector<pair<double,int>> tmp;
  for(int b=0;b<M;++b)if(a!=b){
   int u=S[a].tail,v=S[b].head;
   double w=sv(u,v)*invQG-0.002*rv(u,v)-0.15*tax[u][v];
   tmp.push_back({w,b});
  }
  int K=min(12,(int)tmp.size());
  partial_sort(tmp.begin(),tmp.begin()+K,tmp.end(),[](auto&x,auto&y){return x.first>y.first;});
  for(int i=0;i<K;++i)cPref[a].push_back(tmp[i].second);
 }
 // Maintain prefix PO, PP, len for O(1) delta!
 vector<ll> PO(M+1,0),PP(M+1,0);
 auto rebuildPref=[&](){
  PO[0]=PP[0]=slotPos[0]=0;
  for(int i=0;i<M;++i){
   int a=ord[i];pos[a]=i;
   PO[i+1]=PO[i]+S[a].o;PP[i+1]=PP[i]+S[a].p;slotPos[i+1]=slotPos[i]+(int)S[a].nodes.size();
  }
 };
 rebuildPref();
 double t0=elapsed(),dur=max(1e-6,deadline-t0);
 double T0=0.015,T1=0.0004;
 for(int it=0;;++it){
  if((it&255)==0&&elapsed()>deadline)break;
  double frac=min(1.0,(elapsed()-t0)/dur);
  double T=T0*pow(T1/T0,frac);
  double penW=0.002+0.08*frac*frac;
  // Propose coarse block rotation [a..b) <-> [b..c] guided by cPref!
  int u=rng.range(M);
  int v=cPref[u][rng.range((int)cPref[u].size())];
  int x=pos[u],y=pos[v];
  if(x==y||x+1==y)continue;
  int gap=1+rng.range(4);
  int a,b,c;
  if(x<y){a=x+1;b=y;c=min(M-1,y+gap-1);}
  else{a=y;b=max(y+1,x+1-gap);c=x;}
  if(a>=b||b>c)continue;
  // Precedence check on coarse DAG
  bool ok=true;
  if(b-a<=c-b+1){
   for(int k=a;k<b&&ok;++k)for(int z:cSucc[ord[k]])if(pos[z]>=b&&pos[z]<=c){ok=false;break;}
  }else{
   for(int k=b;k<=c&&ok;++k)for(int z:cPred[ord[k]])if(pos[z]>=a&&pos[z]<b){ok=false;break;}
  }
  if(!ok)continue;
  // Compute O(1) dC and dG/dE
  ll dC=(PO[c+1]-PO[b])*(PP[b]-PP[a])-(PP[c+1]-PP[b])*(PO[b]-PO[a]);
  if(curC+dC>B&&curC<=B)continue;
  int pa=a?S[ord[a-1]].tail:-1,x1=S[ord[a]].head,xb=S[ord[b-1]].tail,y1=S[ord[b]].head,yc=S[ord[c]].tail,nc=c+1<M?S[ord[c+1]].head:-1;
  uint32_t o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);
  ll dGi=int((n1&0x1FFFFu)+(n2&0x1FFFFu)+(n3&0x1FFFFu))-int((o1&0x1FFFFu)+(o2&0x1FFFFu)+(o3&0x1FFFFu));
  ll dEi=int((n1>>17)+(n2>>17)+(n3>>17))-int((o1>>17)+(o2>>17)+(o3>>17));
  // Window delta
  int lenA=slotPos[b]-slotPos[a],lenB=slotPos[c+1]-slotPos[b];
  int dW=0;
  for(int k=a;k<b;++k){
   int s0=slotPos[k];
   for(int q=0;q<(int)S[ord[k]].nodes.size();++q){
    int nd=S[ord[k]].nodes[q],op=s0+q,np=op+lenB;
    int ov=max({0,lo[nd]-op,op-hi[nd]}),nv=max({0,lo[nd]-np,np-hi[nd]});
    dW+=nv-ov;
   }
  }
  for(int k=b;k<=c;++k){
   int s0=slotPos[k];
   for(int q=0;q<(int)S[ord[k]].nodes.size();++q){
    int nd=S[ord[k]].nodes[q],op=s0+q,np=op-lenA;
    int ov=max({0,lo[nd]-op,op-hi[nd]}),nv=max({0,lo[nd]-np,np-hi[nd]});
    dW+=nv-ov;
   }
  }
  double dF=dGi*0.001*invQG-(double)dC*INV_B-0.002*(dEi*0.001);
  double dObj=dF-penW*dW;
  if(dObj<0&&rng.uni()>=exp(max(-20.0,dObj/T)))continue;
  rotate(ord.begin()+a,ord.begin()+b,ord.begin()+c+1);
  rebuildPref();
  curC+=dC;curW+=dW;curF+=dF;
  if(curW==0&&curC<=B&&curF>bestF){bestF=curF;bestW=0;bestC=curC;bestOrd=ord;}
 }
 if(bestW==0){
  auto ep=expand(bestOrd);
  if(validOrder(ep)&&fullCost(ep)<=B)return ep;
 }
 auto ep=repairToward(expand(ord));
 if(validOrder(ep)&&fullCost(ep)<=B)return ep;
 return initP;
}
"""
    s = s.replace("static void anneal(", coarse_code + "\nstatic void anneal(", 1)
    # Call coarsePreSolve for 0.20*TL right before main anneal!
    old_ma = "   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"
    new_ma = """   if(N>=200){
    double tCoarse=elapsed()+min(0.45,0.20*TL);
    auto cp=coarsePreSolve(cur.p,rng,tCoarse);
    State cs;cs.init(cp);offerBest(cs);
    if(cs.cost<=B&&cs.F()>cur.F()-0.08)cur=cs;
   }
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"""
    assert old_ma in s
    s = s.replace(old_ma, new_ma, 1)
    return s

variants = {
    "v38_base": BASE_SRC,
    "A_GLS": make_gls(BASE_SRC),
    "B_COARSEN": make_coarsen_pair(BASE_SRC),
    "C_DYNPREF": make_dynpref_blockswap(BASE_SRC),
    "D_SYM2OPT": make_sym2opt(BASE_SRC),
}

profs = ["p03", "p06", "p10", "p12", "p23"]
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
            print(f"COMPILE ERROR in {k}:\n{r.stderr[:1000]}")
            raise SystemExit(1)
        bins[k] = bp
    print("All 5 binaries compiled OK! Running 10 cases x 5 arms at ROUTE_TL=2.0 (interleaved, 5 workers)...")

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

    print(f"\n{'case':18s} " + " ".join(f"{k:>10s}" for k in variants))
    for c in cases:
        bn = os.path.basename(c)
        b = res["v38_base"][bn]
        row = f"{bn:18s} {b:10.4f} " + " ".join(f"{res[k][bn]-b:+10.4f}" for k in variants if k != "v38_base")
        print(row)
    print("-" * 75)
    for p in profs:
        bns = [os.path.basename(c) for c in cases if os.path.basename(c).startswith(p)]
        b = statistics.mean(res["v38_base"][bn] for bn in bns)
        row = f"{p + ' mean':18s} {b:10.4f} " + " ".join(f"{statistics.mean(res[k][bn]-res['v38_base'][bn] for bn in bns):+10.4f}" for k in variants if k != "v38_base")
        print(row)
    print("-" * 75)
    btot = sum(res["v38_base"].values())
    print(f"{'SUM (10 cases)':18s} {btot:10.4f} " + " ".join(f"{sum(res[k].values())-btot:+10.4f}" for k in variants if k != "v38_base"))
    print(f"{'MEAN / case':18s} {btot/10:10.4f} " + " ".join(f"{(sum(res[k].values())-btot)/10:+10.4f}" for k in variants if k != "v38_base"))

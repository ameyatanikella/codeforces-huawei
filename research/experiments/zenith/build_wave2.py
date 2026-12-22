import subprocess
from pathlib import Path

BASE_SRC = Path('research/sources/former_names/solver_summit.cpp').read_text()

def rep(s, a, b):
    assert s.count(a) == 1, f"Pattern not unique ({s.count(a)}): {a[:80]!r}"
    return s.replace(a, b)

def build_exe(name, src):
    cpp = Path(f'bin/zenith/{name}.cpp')
    exe = Path(f'bin/zenith/{name}')
    cpp.write_text(src)
    subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', '-Wall', '-Wno-unused-variable', '-Wno-unused-but-set-variable', str(cpp), '-o', str(exe)], check=True)
    print(f"Built {exe}")

def add_quench(s):
    # Fix Discovery #1: prevent adj from heating T back up at frac > 0.72,
    # ensure clean cooling tail and enforce pressure floor so high-sF routes land at wtot=0!
    s = rep(s, 'control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);',
               'double minCtrl=frac>.76?(0.04+1.2*(frac-.76)):.04;\n      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),minCtrl,4.0);')
    s = rep(s, 'adj=clamp(adj+step,-1.8,1.0);',
               'double maxAdj=frac>.72?max(-0.8,1.0-7.5*(frac-.72)):1.0;\n    adj=clamp(adj+step,-2.4,maxAdj);')
    # Also cool Tend slightly lower in the last 18% of anneal so the final basin settles to true local min
    s = rep(s, 'invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));',
               'double qCool=frac>.82?exp(-4.5*(frac-.82)):1.0;\n   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*qCool);')
    return s

def add_combo1(s):
    # 1. Fast startup + integer early-exit in chainStep
    old_ch = '''   // Concavity bounds the log gain from above. Screen before the
   // more expensive window, budget and precedence checks.
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
    new_ch = '''   if(s.cost+h.dC>B&&h.dC>0)continue;
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   int p;
   if(pressure>1e-12&&Qsum+s.G>=1.0&&Qsum+s.G+h.dGi*.001>=1.0){
    int limI=(int)ceil((rem-bound)/pressure);
    p=w.delta(s,h,d,[limI](int x){return x>=limI;});
   }else p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
    s = rep(s, old_ch, new_ch)

    s = rep(s, ''' if(N>1)seeds.push_back({
  "sidney",repairToward(sidneyOrder(min(TL*0.14,elapsed()+0.55)))
 }
 );''', ''' if(N>1&&fullCost(edf)>B)seeds.push_back({
  "sidney",repairToward(sidneyOrder(min(TL*0.14,elapsed()+0.55)))
 }
 );''')
    s = rep(s, 'if(N>1&&N<=600)seeds.push_back({\n  "cc",repairToward(cycleCoverPath(coverBound))\n }\n );',
               'if(N>1&&N<=250)seeds.push_back({\n  "cc",repairToward(cycleCoverPath(coverBound))\n }\n );')
    s = rep(s, 'for(double price:prices){',
               'int jcnt=0;for(double price:prices){if(N>250&&++jcnt>6)break;')

    # 2. Soft-window frequent heatBath
    s = rep(s, 'const int chance=8, GRate=256;', 'const int chance=8, GRate=128;')
    s = rep(s, 'lo0=max(lo0,lo[u]-i+a);hi0=min(hi0,hi[u]-i+a);',
               'lo0=max(lo0,lo[u]-i+a-(pressure>0?4:0));hi0=min(hi0,hi[u]-i+a+(pressure>0?4:0));')

    # 3. Dynamic res/bid refresh inside mirror()
    s = rep(s, 'makeCandidates();initQ(shortlist);prepareIncoming();',
               '''for(int pass=0;pass<2;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6,second=best;
   for(int j=0;j<N;++j){
    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];
    if(q>best)second=best,best=q;
    else if(q>second)second=q;
   }
   if(second<-10)second=best<-10?0:best;
   double &x=pass%2?bid[i]:res[i];
   x=.5*x+.5*(bPrice*second+(1-bPrice)*best);
  }
 }
 makeCandidates();initQ(shortlist);prepareIncoming();''')

    # 4. End-only Cost-Aware Wide Band (without cutting main anneal short!)
    s = rep(s, 'int width=244,degree=15,span=112,cap=6;',
               'int width=480,degree=20,span=124,cap=9;')
    s = rep(s, 'cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b));',
               'double curMix=(rng.next()&1)?mix:0.25;\n   cash[i]=(ev-grip*(res[a]+bid[b]))/unit+curMix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b));')
    s = rep(s, 'double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));',
               '''double costSav=0.0;
     if(j>k){
      ll dC=(pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p;
      costSav=-double(dC)*INV_B;
     }
     double z=delta+0.65*costSav-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));''')
    s = rep(s, 'int n=1,best=-1,ix=0;double high=1.e-12,low=-1.;int owner=0,id0=-1;',
               'int n=1,ix=0;double low=-1.;struct Cand{double sc;int k,ow,id;};Cand tops[4]={{1e-12,-1,0,-1},{1e-12,-1,0,-1},{1e-12,-1,0,-1},{1e-12,-1,0,-1}};')
    s = rep(s, '''     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }''', '''     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>tops[3].sc){
       int pos=3;
       while(pos>0&&cost>tops[pos-1].sc){tops[pos]=tops[pos-1];--pos;}
       tops[pos]={cost,k,j,i};
      }
     }''')
    s = rep(s, '''  if(best>=0){
   int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){
    auto&z=job[ids[rev?best-k:k]];
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(!validOrder(p))return;
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);
  }''', '''  for(int ci=0;ci<4;ci++){
   if(tops[ci].k<0)break;
   int best=tops[ci].k,owner=tops[ci].ow,id0=tops[ci].id;
   int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){
    auto&z=job[ids[rev?best-k:k]];
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){s.init(p);offerBest(s);break;}
  }''')

    # 5. Proper Lagrangian binary search in exactWindowDP + larger state table
    s = rep(s, 'constexpr int HSIZE=1<<17,MAX_ST=24000;', 'constexpr int HSIZE=1<<18,MAX_ST=48000;')
    s = rep(s, 'int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-17));', 'int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-18));')
    s = rep(s, ''' double price=1.0;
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
 }''', ''' double price=1.0,loP=1.0,hiP=-1.0;
 for(int it=0;it<8&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B){
   loP=price;
   price=(hiP>0)?0.5*(loP+hiP):min(1e6,price*2.5+0.5);
  }else{
   if(price<=1.0+1e-9){if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;continue;}
   hiP=price;
   price=0.5*(loP+hiP);
  }
 }''')
    return s

def add_coarse_sa(s):
    # True Multilevel Coarse-Chain SA on m <= 140 super-agents!
    coarse_code = '''
// Multilevel coarse-chain SA: contract strong edges of the current route into
// m <= 140 super-agents, run fast global SA (rotations + swaps + full-scan heatBath
// with variable-length prefix sums and soft windows up to +-16 original slots),
// then expand back to all N agents!
static void coarseChainSA(State&s,RNG&rng,double deadline,int targetM=130){
 if(N<100||elapsed()>=deadline)return;
 int m=min(targetM,N-1);
 // Cut the (m-1) weakest edges (plus small noise so repeated rounds cut different seams)
 vector<pair<double,int>> edges;
 edges.reserve(N-1);
 double unit=.001+38*min(.01,s.invQG);
 for(int i=1;i<N;i++){
  int a=s.p[i-1],b=s.p[i];
  double ev=sv(a,b)*s.invQG-.002*rv(a,b);
  double sc=(ev-(res[a]+bid[b]))/unit + 0.35*(netEdgeTotal?netStrength(a,b):0.0) + 0.18*(rng.uni()-0.5);
  edges.push_back({sc,i});
 }
 nth_element(edges.begin(),edges.begin()+m-1,edges.end());
 vector<char> cut(N,0);
 for(int k=0;k<m-1;k++)cut[edges[k].second]=1;

 struct Super{
  int at,to,len,head,tail,loR,hiR;
  ll o,p;
  vector<int> pr,sc;
 };
 vector<Super> S;
 vector<int> own(N,-1);
 for(int i=0;i<N;){
  int j=i+1;
  while(j<N&&!cut[j])j++;
  int id=(int)S.size();
  Super z;z.at=i;z.to=j;z.len=j-i;z.head=s.p[i];z.tail=s.p[j-1];
  z.o=s.PO[j]-s.PO[i];z.p=s.PP[j]-s.PP[i];
  int loR=0,hiR=N-z.len;
  for(int k=i;k<j;k++){
   int u=s.p[k];own[u]=id;
   loR=max(loR,lo[u]-(k-i));
   hiR=min(hiR,hi[u]-(k-i));
  }
  z.loR=loR;z.hiR=hiR;
  S.push_back(z);
  i=j;
 }
 int M=(int)S.size();
 if(M<8)return;
 // Build deduplicated precedence between super-agents (DAG guaranteed since chains are contiguous in valid order!)
 for(int i=0;i<M;i++){
  vector<int> prs,scs;
  for(int k=S[i].at;k<S[i].to;k++){
   int u=s.p[k];
   for(int v:pred[u])if(own[v]!=i)prs.push_back(own[v]);
   for(int v:succ[u])if(own[v]!=i)scs.push_back(own[v]);
  }
  sort(prs.begin(),prs.end());prs.erase(unique(prs.begin(),prs.end()),prs.end());
  sort(scs.begin(),scs.end());scs.erase(unique(scs.begin(),scs.end()),scs.end());
  S[i].pr=std::move(prs);S[i].sc=std::move(scs);
 }

 // Coarse state
 vector<int> ord(M),pos(M);
 iota(ord.begin(),ord.end(),0);
 iota(pos.begin(),pos.end(),0);
 vector<ll> PO(M+1,0),PP(M+1,0);
 vector<int> PL(M+1,0);
 auto rebuild=[&](int a,int c){
  for(int k=a;k<=c;k++){
   int u=ord[k];pos[u]=k;
   PO[k+1]=PO[k]+S[u].o;
   PP[k+1]=PP[k]+S[u].p;
   PL[k+1]=PL[k]+S[u].len;
  }
 };
 rebuild(0,M-1);
 ll curC=s.cost,curGi=s.Gi,curEi=s.Ei;
 double curG=s.G,curE=s.E,invQG=s.invQG;
 int wtot=0;
 vector<int> wD(M,0);
 auto wDist=[&](int u,int slot){return max({0,S[u].loR-slot,slot-S[u].hiR});};

 auto checkAndSave=[&](){
  if(wtot>0||curC>B)return;
  double f=logq(curG)-(double)curC*INV_B-0.002*curE;
  if(f>BEST_F+1e-12){
   vector<int> full;full.reserve(N);
   for(int k=0;k<M;k++)for(int j=S[ord[k]].at;j<S[ord[k]].to;j++)full.push_back(s.p[j]);
   if(validOrder(full)&&fullCost(full)<=B&&scoreF(full)>BEST_F+1e-12){
    State ns;ns.init(full);offerBest(ns);
   }
  }
 };

 double t0=elapsed(),dur=max(1e-9,deadline-t0);
 double T0=unit*0.24,T1=unit*0.004,invT=1.0/T0;
 double press=unit*0.02;
 auto junc=[&](int a,int b)->uint32_t{
  int u=(a<0||a>=M)?N:S[ord[a]].tail;
  int v=(b<0||b>=M)?N:S[ord[b]].head;
  return junction[u][v];
 };

 for(long it=0;;it++){
  if((it&511)==0){
   double t=elapsed();
   if(t>=deadline)break;
   double frac=(t-t0)/dur;
   invT=1.0/(T0*pow(T1/T0,frac));
   press=unit*(frac>0.85?2.5:(0.015*pow(80.0,frac*frac)));
  }
  bool isSwap=(rng.next()&3)==0;
  if(!isSwap){
   // Super-agent block rotation [a, b, c]
   int a=rng.range(M),b=rng.range(M),c=rng.range(M);
   if(a==b||b==c||a==c)continue;
   if(a>b)swap(a,b);if(b>c)swap(b,c);if(a>b)swap(a,b);
   // [a..b) and [b..c]
   ll OA=PO[b]-PO[a],PA=PP[b]-PP[a],OB=PO[c+1]-PO[b],PB=PP[c+1]-PP[b];
   ll dC=OB*PA-OA*PB;
   if(curC+dC>B&&dC>0)continue;
   uint32_t add=junc(a-1,b)+junc(c,a)+junc(b-1,c+1);
   uint32_t sub=junc(a-1,a)+junc(b-1,b)+junc(c,c+1);
   int dGi=int(add&524287)-int(sub&524287),dEi=int(add>>19)-int(sub>>19);
   double dF=dlogqFast(curG,invQG,dGi*0.001)-(double)dC*INV_B-dEi*2e-6;
   double coin=coins[rng.next()&4095]/invT;
   int oldW=0;for(int k=a;k<=c;k++)oldW+=wD[k];
   if(dF+coin+press*oldW<=0)continue;
   // Check windows (allow up to 16 original slots violation during early coarse SA, 0 late)
   int maxV=(press>unit*1.5)?0:16;
   int shA=PL[c+1]-PL[b],shB=-(PL[b]-PL[a]);
   int newW=0;bool ok=true;
   for(int k=a;k<b;k++){int d=wDist(ord[k],PL[k]+shA);if(d>maxV){ok=false;break;}newW+=d;}
   if(!ok)continue;
   for(int k=b;k<=c;k++){int d=wDist(ord[k],PL[k]+shB);if(d>maxV){ok=false;break;}newW+=d;}
   if(!ok)continue;
   int diff=newW-oldW;
   if(dF+coin-press*diff<=0)continue;
   // Precedence check
   if(b-a<=c-b+1){
    for(int k=a;k<b&&ok;k++)for(int v:S[ord[k]].sc)if(pos[v]>=b&&pos[v]<=c){ok=false;break;}
   }else{
    for(int k=b;k<=c&&ok;k++)for(int u:S[ord[k]].pr)if(pos[u]>=a&&pos[u]<b){ok=false;break;}
   }
   if(!ok)continue;
   rotate(ord.begin()+a,ord.begin()+b,ord.begin()+c+1);
   rebuild(a,c);
   for(int k=a;k<=c;k++)wD[k]=wDist(ord[k],PL[k]);
   wtot+=diff;curC+=dC;curGi+=dGi;curEi+=dEi;
   curG=curGi*0.001;curE=curEi*0.001;invQG=(Qsum+curG>=1.0)?1.0/(Qsum+curG):2.0;
   if(!wtot)checkAndSave();
  }else{
   // Super-agent swap a <-> c (a < c - 1)
   int a=rng.range(M),c=rng.range(M);
   if(a>c)swap(a,c);
   if(c-a<2)continue;
   ll OM=PO[c]-PO[a+1],PM=PP[c]-PP[a+1];
   int ua=ord[a],uc=ord[c];
   ll dC=(S[uc].o-S[ua].o)*PM+S[uc].o*S[ua].p+OM*S[ua].p-S[ua].o*S[uc].p-OM*S[uc].p;
   if(curC+dC>B&&dC>0)continue;
   uint32_t add=junc(a-1,c)+junc(c,a+1)+junc(c-1,a)+junc(a,c+1);
   uint32_t sub=junc(a-1,a)+junc(a,a+1)+junc(c-1,c)+junc(c,c+1);
   int dGi=int(add&524287)-int(sub&524287),dEi=int(add>>19)-int(sub>>19);
   double dF=dlogqFast(curG,invQG,dGi*0.001)-(double)dC*INV_B-dEi*2e-6;
   double coin=coins[rng.next()&4095]/invT;
   int shM=S[uc].len-S[ua].len;
   int oldW=wD[a]+wD[c];
   if(shM)for(int k=a+1;k<c;k++)oldW+=wD[k];
   if(dF+coin+press*oldW<=0)continue;
   int maxV=(press>unit*1.5)?0:16;
   int d1=wDist(uc,PL[a]),d2=wDist(ua,PL[c]+shM);
   if(d1>maxV||d2>maxV)continue;
   int newW=d1+d2;bool ok=true;
   if(shM)for(int k=a+1;k<c;k++){int d=wDist(ord[k],PL[k]+shM);if(d>maxV){ok=false;break;}newW+=d;}
   if(!ok)continue;
   int diff=newW-oldW;
   if(dF+coin-press*diff<=0)continue;
   for(int v:S[ua].sc)if(pos[v]>a&&pos[v]<=c){ok=false;break;}
   if(!ok)continue;
   for(int u:S[uc].pr)if(pos[u]>=a&&pos[u]<c){ok=false;break;}
   if(!ok)continue;
   swap(ord[a],ord[c]);
   rebuild(a,c);
   wD[a]=d1;wD[c]=d2;
   if(shM)for(int k=a+1;k<c;k++)wD[k]=wDist(ord[k],PL[k]);
   wtot+=diff;curC+=dC;curGi+=dGi;curEi+=dEi;
   curG=curGi*0.001;curE=curEi*0.001;invQG=(Qsum+curG>=1.0)?1.0/(Qsum+curG):2.0;
   if(!wtot)checkAndSave();
  }
 }
 if(!BEST.p.empty())s=BEST;
}
'''
    s = rep(s, 'static void polish(State&s,double deadline){', coarse_code + '\nstatic void polish(State&s,double deadline){')
    # Run coarseChainSA for 0.08 TL right after main anneal (before Band) with cutoff slightly earlier (0.85/0.78)
    s = rep(s, 'double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;',
               'double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.84:.76;')
    s = rep(s, '    buildNetEdges();\n    double preBF=BEST_F;\n    static Band w;\n    w.apply(cur,rng,TL*.98);',
               '    buildNetEdges();\n    coarseChainSA(cur,rng,min(TL*.92,elapsed()+TL*0.08),130);\n    cur=BEST;\n    double preBF=BEST_F;\n    static Band w;\n    w.apply(cur,rng,TL*.985);')
    return s

def add_reinsertK(s):
    # Exact Bitmask Simultaneous Reinsertion DP for K=6 correlated agents!
    rein_code = '''
// Exact bitmask DP simultaneous reinsertion of K=6 correlated agents across all N-K+1 gaps.
// Evaluates exact windows, exact transitive precedence (ANC_BS), exact token context, and exact S/R.
static void reinsertK(State&s,RNG&rng,double deadline){
 if(N<20||elapsed()>=deadline)return;
 constexpr int K=6,MS=1<<K;
 double slope=1.0/max(1.0,Qsum+s.G);
 auto lk=[&](int a,int b){return (a<0||b<0)?0.0:(sv(a,b)*slope-0.002*rv(a,b));};
 vector<int> U,back,posB(N);
 vector<char> inU(N,0);
 vector<ll> PO(N+1);
 // Precompute bad links
 vector<pair<double,int>> bad;
 for(int i=0;i+1<N;i++){
  int u=s.p[i],v=s.p[i+1];
  double val=lk(u,v)-(res[u]+bid[v]);
  bad.push_back({val,i});
 }
 sort(bad.begin(),bad.end());
 int nBad=min((int)bad.size(),max(12,N/8));

 static double dp[2][MS][K+1];
 static int16_t parMask[505][MS][K+1];
 static int8_t parLast[505][MS][K+1];
 const double NEG=-1e100;

 for(int trial=0;trial<45&&elapsed()<deadline;trial++){
  fill(inU.begin(),inU.end(),0);
  U.clear();
  auto addU=[&](int v){if(v>=0&&v<N&&!inU[v]&&(int)U.size()<K){inU[v]=1;U.push_back(v);}};
  if(trial%3==0){
   // Pick 2 bad links and their preferred partners
   int idx=bad[rng.range(nBad)].second;
   addU(s.p[idx]);addU(s.p[idx+1]);
   int u0=s.p[idx];
   if(PREFN[u0])addU(PREF[24*u0+rng.range(min(6,PREFN[u0]))]&65535);
   int idx2=bad[rng.range(nBad)].second;
   addU(s.p[idx2]);addU(s.p[idx2+1]);
   while((int)U.size()<K)addU(s.p[clamp(idx+rng.range(25)-12,0,N-1)]);
  }else if(trial%3==1){
   // Contiguous 6-agent block around a bad link
   int idx=bad[rng.range(nBad)].second;
   int st=clamp(idx-2,0,N-K);
   for(int i=st;i<st+K;i++)addU(s.p[i]);
  }else{
   // High-Smith-regret + window-overlapping agents
   int seed=s.p[rng.range(N)];
   addU(seed);
   for(int t=0;t<40&&(int)U.size()<K;t++){
    int v=s.p[rng.range(N)];
    if(max(lo[v],lo[seed])<=min(hi[v],hi[seed]))addU(v);
   }
   while((int)U.size()<K)addU(rng.range(N));
  }
  int k=(int)U.size();
  if(k!=K)continue;
  back.clear();back.reserve(N-K);
  for(int i=0;i<N;i++)if(!inU[s.p[i]]){posB[s.p[i]]=(int)back.size();back.push_back(s.p[i]);}
  int L=(int)back.size();
  PO[0]=L0;
  for(int i=0;i<L;i++)PO[i+1]=PO[i]+O[back[i]];

  // Precompute U-U precedence masks and U-back bounds
  int uNeed[K]={};
  int uMinI[K],uMaxI[K];
  for(int a=0;a<K;a++){
   uMinI[a]=0;uMaxI[a]=L;
   for(int b=0;b<K;b++)if(a!=b&&isAnc(U[b],U[a]))uNeed[a]|=1<<b;
   for(int i=0;i<L;i++){
    if(isAnc(back[i],U[a]))uMinI[a]=max(uMinI[a],i+1);
    if(isAnc(U[a],back[i]))uMaxI[a]=min(uMaxI[a],i);
   }
  }
  // Mask token sums & popcounts
  ll maskO[MS]={};int popc[MS]={};
  for(int m=1;m<MS;m++){int b=__builtin_ctz(m);maskO[m]=maskO[m^(1<<b)]+O[U[b]];popc[m]=popc[m^(1<<b)]+1;}

  // Exact DP over total position t = 0..N:
  // State at step t: mask m of U placed so far -> backbone index i = t - popc[m] (0 <= i <= L)!
  // Last placed agent is either K (backbone[i-1]) or a in 0..K-1 (U[a] with bit a set in m).
  for(int m=0;m<MS;m++)for(int l=0;l<=K;l++)dp[0][m][l]=NEG;
  dp[0][0][K]=0.0;
  slope=1.0/max(1.0,Qsum+s.G);
  double cw=INV_B;

  for(int t=0;t<N;t++){
   int curL=t&1,nxtL=curL^1;
   for(int m=0;m<MS;m++)for(int l=0;l<=K;l++)dp[nxtL][m][l]=NEG;
   for(int m=0;m<MS;m++){
    int i=t-popc[m];
    if(i<0||i>L)continue;
    ll ctx=PO[i]+maskO[m];
    // Find best valid transition from (m, last)
    // Option 1: place backbone[i] (if i < L and lo/hi OK)
    if(i<L){
     int v=back[i];
     if(t>=lo[v]&&t<=hi[v]){
      // Check no unplaced U[a] is ancestor of v! i.e. if uMaxI[a] <= i then a must be in m!
      bool pok=true;
      for(int a=0;a<K;a++)if(!((m>>a)&1)&&uMaxI[a]<=i){pok=false;break;}
      if(pok){
       double costTerm=cw*double(ctx*PIN[v]+O[v]*POUT[v]);
       double bv=NEG;int bl=-1;
       for(int l=0;l<=K;l++){
        double val=dp[curL][m][l];
        if(val<-1e90)continue;
        int prevA=(t==0)?-1:(l==K?back[i-1]:U[l]);
        double nv=val+lk(prevA,v)-costTerm;
        if(nv>bv){bv=nv;bl=l;}
       }
       if(bl>=0&&bv>dp[nxtL][m][K]){
        dp[nxtL][m][K]=bv;parMask[t+1][m][K]=m;parLast[t+1][m][K]=(int8_t)bl;
       }
      }
     }
    }
    // Option 2: place U[a] not in m
    for(int a=0;a<K;a++)if(!((m>>a)&1)){
     if((uNeed[a]&~m)!=0)continue;
     if(i<uMinI[a]||i>uMaxI[a])continue;
     int v=U[a];
     if(t<lo[v]||t>hi[v])continue;
     double costTerm=cw*double(ctx*PIN[v]+O[v]*POUT[v]);
     int nm=m|(1<<a);
     double bv=NEG;int bl=-1;
     for(int l=0;l<=K;l++){
      double val=dp[curL][m][l];
      if(val<-1e90)continue;
      int prevA=(t==0)?-1:(l==K?back[i-1]:U[l]);
      double nv=val+lk(prevA,v)-costTerm;
      if(nv>bv){bv=nv;bl=l;}
     }
     if(bl>=0&&bv>dp[nxtL][nm][a]){
      dp[nxtL][nm][a]=bv;parMask[t+1][nm][a]=m;parLast[t+1][nm][a]=(int8_t)bl;
     }
    }
   }
  }
  int finL=N&1;
  double bv=NEG;int bl=-1;
  for(int l=0;l<=K;l++)if(dp[finL][MS-1][l]>bv){bv=dp[finL][MS-1][l];bl=l;}
  if(bl<0)continue;
  vector<int> ord(N);
  int cm=MS-1,cl=bl;
  for(int t=N;t>=1;t--){
   int pm=parMask[t][cm][cl],pl=parLast[t][cm][cl];
   if(cl==K)ord[t-1]=back[t-1-popc[pm]];
   else ord[t-1]=U[cl];
   cm=pm;cl=pl;
  }
  if(validOrder(ord)&&fullCost(ord)<=B&&scoreF(ord)>s.F()+1e-12){
   s.init(ord);offerBest(s);
   // Refresh bad links on improvement
   bad.clear();
   for(int i=0;i+1<N;i++){int u=s.p[i],v=s.p[i+1];bad.push_back({lk(u,v)-(res[u]+bid[v]),i});}
   sort(bad.begin(),bad.end());
  }
 }
}
'''
    s = rep(s, 'static void polish(State&s,double deadline){', rein_code + '\nstatic void polish(State&s,double deadline){')
    s = rep(s, '  State s=BEST.p.empty()?cur:BEST;\n  polish(s,TL*0.994);',
               '  State s=BEST.p.empty()?cur:BEST;\n  reinsertK(s,rng,min(TL*0.992,elapsed()+0.04));\n  s=BEST.p.empty()?s:BEST;\n  polish(s,TL*0.996);')
    return s

build_exe('w2_quench', add_quench(BASE_SRC))
build_exe('w2_combo1', add_combo1(BASE_SRC))
build_exe('w2_combo_q', add_quench(add_combo1(BASE_SRC)))
build_exe('w2_coarse', add_coarse_sa(add_combo1(BASE_SRC)))
build_exe('w2_reinsert', add_reinsertK(add_combo1(BASE_SRC)))
print("All 5 Wave-2 prototypes built cleanly!")

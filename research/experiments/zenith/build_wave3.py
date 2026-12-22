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

def add_coalch(s):
    # In chainStep: len=1 tries single agent (gap=1); len=2 tries coalition length
    # coalBwd[s.p[i-1]] on side==0 and coalFwd[s.p[j]] on side==1!
    # Also increase nextK from 30 to 40 so all 10 candidates get both single and coalition tries!
    old = '''   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);'''
    new = '''   int g0=gap,g1=gap;
   if(gap==2){
    g0=min(8,max(2,i>0?coalBwd[s.p[i-1]]:2));
    g1=min(8,max(2,j<N?coalFwd[s.p[j]]:2));
   }
   int k0=i>j?max(a+1,b-g0):max(0,a-g0),k1=i>j?min(b-1,a+g1):min(N,b+g1);'''
    s = rep(s, old, new)
    s = rep(s, 'nextK=30;stepK=5;origin=.34;', 'nextK=40;stepK=5;origin=.34;')
    return s

def add_toll(s):
    # Fix toll=0.15 -> 0.45, shortlist 6 -> 10 on M=0 profiles, stepK=6, and refresh res/bid in mirror()
    s = rep(s, 'toll=.15;slotPrices();edgePrices(1.0/QG_EST);', 'toll=.45;slotPrices();edgePrices(1.0/QG_EST);')
    s = rep(s, 'const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);', 'const unsigned shortlist=N<50?0u:(4*arcs<N?10:14);')
    s = rep(s, 'stepK=5;', 'stepK=6;')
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
    return s

def add_gls(s):
    # Guided Local Search (GLS) basin pulse inside ONE continuous walk!
    # At frac=0.40 and 0.65, mark current route's high-regret edges and apply a decaying
    # GLS repulsion penalty for 0.08 of the walk + brief T bump so the single walk explores
    # genuinely distinct basins and feeds diverse prefix ideals into Trellis!
    gls_struct = '''
struct GLSPulse{
 uint8_t pen[505][505]={};
 double amp=0.0, startF=-1.0;
 void trigger(const State&s,double frac){
  for(int i=0;i<N;i++)memset(pen[i],0,N);
  // Penalize the 40% most mediocre/regretful edges in the current route (keep ultra-strong cores intact, push seams apart!)
  pair<double,int> rk[505];
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];
   double ev=sv(u,v)*s.invQG-.002*rv(u,v);
   rk[i]={ev-(res[u]+bid[v]),i};
  }
  int cnt=max(1,int((N-1)*0.40));
  nth_element(rk,rk+cnt,rk+(N-1));
  for(int k=0;k<cnt;k++){
   int i=rk[k].second;
   pen[s.p[i]][s.p[i+1]]=1;
  }
  startF=frac;
 }
 void transpose(){
  for(int i=0;i<N;i++)for(int j=0;j<i;j++)swap(pen[i][j],pen[j][i]);
 }
 int delta(const State&s,const Move&m)const{
  if(m.type==0){
   int a=m.a,b=m.b,c=m.c+1;
   int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],u=s.p[a],v=s.p[b],t=c==N?N:s.p[c];
   return int(pen[i][v])+int(pen[j][t])+int(pen[k][u])-int(pen[i][u])-int(pen[j][v])-int(pen[k][t]);
  }
  return 0;
 }
} gls;
'''
    s = rep(s, 'static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',
               gls_struct + '\nstatic void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){')
    s = rep(s, 'double reflect=.45;', 'double reflect=.45,nextPulse=.40;')
    s = rep(s, 'mirror(s,win,shortlist);', 'mirror(s,win,shortlist);gls.transpose();')
    s = rep(s, '   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){',
               '''   if(soft&&frac>=nextPulse&&frac<.72){
    nextPulse+=.25;
    gls.trigger(s,frac);
    adj=max(adj,0.25);
   }
   if(gls.startF>0){
    double age=frac-gls.startF;
    gls.amp=(age>=0&&age<0.075)?(scale*0.35*(1.0-age/0.075)):0.0;
   }
   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){''')
    s = rep(s, '  double d=deltaF(s,m,1,price);\n  if(soft){',
               '  double d=deltaF(s,m,1,price);\n  if(gls.amp>0.0&&!m.type)d-=gls.amp*gls.delta(s,m);\n  if(soft){')
    return s

def add_fastband(s):
    # Fast Cost-Aware Band (width=280, degree=18, cap=7 -> zero starvation!) + soft heatBath + fast startup + chainStep early-exit + exactWindowDP bsearch
    old_ch = '''   // Concavity bounds the log gain from above. Screen before the
   // more expensive window, budget and precedence checks.
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;'''
    new_ch = '''   if(s.cost+h.dC>B&&h.dC>0)continue;
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;'''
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

    # Soft-window frequent heatBath
    s = rep(s, 'const int chance=8, GRate=256;', 'const int chance=8, GRate=128;')
    s = rep(s, 'lo0=max(lo0,lo[u]-i+a);hi0=min(hi0,hi[u]-i+a);',
               'lo0=max(lo0,lo[u]-i+a-(pressure>0?4:0));hi0=min(hi0,hi[u]-i+a+(pressure>0?4:0));')

    # Fast Cost-Aware Band (width=280, degree=18, span=116, cap=7)
    s = rep(s, 'int width=244,degree=15,span=112,cap=6;',
               'int width=280,degree=18,span=116,cap=7;')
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

    # ExactWindowDP binary search + MAX_ST=48000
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

def add_gentle_quench(s):
    s = rep(s, 'control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);',
               'double minCtrl=frac>.78?(0.04+1.0*(frac-.78)):.04;\n      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),minCtrl,4.0);')
    s = rep(s, 'adj=clamp(adj+step,-1.8,1.0);',
               'double maxAdj=frac>.76?max(-0.5,1.0-6.5*(frac-.76)):1.0;\n    adj=clamp(adj+step,-2.2,maxAdj);')
    s = rep(s, 'invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));',
               'double qCool=frac>.85?exp(-3.5*(frac-.85)):1.0;\n   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*qCool);')
    return s

build_exe('w3_coalch', add_coalch(BASE_SRC))
build_exe('w3_toll', add_toll(BASE_SRC))
build_exe('w3_gls', add_gls(BASE_SRC))
build_exe('w3_fastband', add_fastband(BASE_SRC))
build_exe('w3_all', add_gentle_quench(add_fastband(add_toll(add_coalch(BASE_SRC)))))
print("All 5 Wave-3 prototypes built cleanly!")

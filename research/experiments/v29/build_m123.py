with open('research/sources/former_names/solver_v27.cpp') as f:
    base = f.read()

# --- M1: Dynamic dual price & candidate refresh ---
m1 = base
# Cleanly initialize res/bid in edgePrices and run 6 passes
old_ep = '''static void edgePrices(double t){
 alpha=.72;bPrice=.55;gammaX=.48;
 depth=4;'''
new_ep = '''static void edgePrices(double t){
 alpha=.72;bPrice=.55;gammaX=.48;
 depth=6;
 fill_n(res,N,0.0);fill_n(bid,N,0.0);'''
assert old_ep in m1
m1 = m1.replace(old_ep, new_ep, 1)

# Track last calibrated QG and refresh edgePrices/invQ/merit/preferred when QG shifts > 6%
old_ann_start = ''' if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));'''
new_ann_start = ''' double lastCalQG=max(1.0,Qsum+s.G);
 if(heat>.5&&N>=50)edgePrices(1.0/lastCalQG);'''
assert old_ann_start in m1
m1 = m1.replace(old_ann_start, new_ann_start, 1)

old_refresh_hook = '''   if(N>=20&&(iters&16383)==0){'''
new_refresh_hook = '''    if(mainPass&&shortlist&&(iters&65535)==0&&frac>=0.12&&frac<=0.75){
     double curQG=max(1.0,Qsum+s.G);
     if(fabs(curQG-lastCalQG)>0.06*lastCalQG){
      lastCalQG=curQG;
      edgePrices(1.0/curQG);
      if(invK)prepareIncoming();
      double qq2=1.0/curQG;
      double es2=29000/(qq2*100+.002);
      for(int i=0;i<N;++i)for(int j=0;j<N;++j)merit[i][j]=int(es2*(qq2*sv(i,j)-.002*rv(i,j)));
      edgeScale=es2*INV_B;
      makeCandidates();
      for(int u=0;u<N;++u)fillQ(u,shortlist);
      for(int a=0;a<N;++a){
       BESTV[a]=-1e9;
       for(int c:preferred[a])BESTV[a]=max(BESTV[a],sv(a,c)*s.invQG-0.002*rv(a,c)-gammaX*bid[c]);
      }
     }
    }
   if(N>=20&&(iters&16383)==0){'''
assert old_refresh_hook in m1
m1 = m1.replace(old_refresh_hook, new_refresh_hook, 1)

with open('research/experiments/v29/v29_m1.cpp', 'w') as f:
    f.write(m1)

# --- M2: Opportunity-loss cut selection in chainStep ---
m2 = base
old_cut = ''' int g=-1;double low=1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  double z=sv(x,y)*s.invQG-.002*rv(x,y);
  if(z<low)g=k,low=z;
 }'''
new_cut = ''' int g=-1;double low=1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  double z=sv(x,y)*s.invQG-.002*rv(x,y)-res[x]-bid[y];
  if(z<low)g=k,low=z;
 }'''
assert old_cut in m2
m2 = m2.replace(old_cut, new_cut, 1)

with open('research/experiments/v29/v29_m2.cpp', 'w') as f:
    f.write(m2)

# --- M3: Earlier price->1.0 + stagnation reheat + full 2-pass splice ---
m3 = base
old_price = '''   if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-1.4*frac);'''
new_price = '''   if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-1.85*frac);'''
assert old_price in m3
m3 = m3.replace(old_price, new_price, 1)

# Track stagnation of BEST_F and trigger controlled reheat
old_acc_decl = ''' long accepted=0,iters=0;'''
new_acc_decl = ''' long accepted=0,iters=0;
 double lastBestF=BEST_F,lastImpFrac=0.0,reheatBoost=0.0;
 int reheats=0;'''
assert old_acc_decl in m3
m3 = m3.replace(old_acc_decl, new_acc_decl, 1)

old_invT = '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));'''
new_invT = '''   if(BEST_F>lastBestF+1e-12){lastBestF=BEST_F;lastImpFrac=frac;}
   if(mainPass&&shortlist&&frac>=0.48&&frac<=0.82&&reheats<2&&frac-lastImpFrac>=0.09){
    reheats++;
    lastImpFrac=frac;
    reheatBoost=0.85;
    if(!BEST.p.empty())stash[ns++%64]=BEST;
   }
   if(reheatBoost>0.0)reheatBoost=max(0.0,reheatBoost-0.015);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj+reheatBoost));'''
assert old_invT in m3
m3 = m3.replace(old_invT, new_invT, 1)

# Full 2-pass splice (j++ instead of j+=2)
old_splice = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.949;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }'''
new_splice = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.955;
    for(int pass=0;pass<2&&elapsed()<TL*f;pass++){
     double before=BEST_F;
     for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j++)
      splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
     if(BEST_F<=before+1e-12)break;
    }
   }'''
assert old_splice in m3
m3 = m3.replace(old_splice, new_splice, 1)

with open('research/experiments/v29/v29_m3.cpp', 'w') as f:
    f.write(m3)

print("Built v29_m1.cpp, v29_m2.cpp, v29_m3.cpp successfully")

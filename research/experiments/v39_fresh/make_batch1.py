src = open('research/sources/former_names/solver_v38_original.cpp').read()

# --- Arm 1: e1_fast_chain (pure behavior-preserving speedups) ---
e1 = src
old_reb = ''' void rebuild(int a,int c){
  for(int k=a;k<=c;k++){
   pos[p[k]]=k;
   PO[k+1]=PO[k]+O[p[k]];
   PP[k+1]=PP[k]+PIN[p[k]];
  }
 }'''
new_reb = ''' void rebuild(int a,int c){
  ll o=PO[a],r=PP[a];
  for(int k=a;k<=c;k++){
   int v=p[k];pos[v]=k;
   PO[k+1]=o+=O[v];
   PP[k+1]=r+=PIN[v];
  }
 }'''
assert old_reb in e1
e1 = e1.replace(old_reb, new_reb, 1)

old_cs = '''   // Concavity bounds the log gain from above. Screen before the
   // more expensive window, budget and precedence checks.
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;
   double val=room+deltaF(s,h,1,price);
   double gain=val-pressure*p;
   if(gain<=bound)continue;
   // Equal triples can be distinct routes. Pruning here is heuristic.
   array<ll,3> key{s.cost+h.dC,s.Gi+h.dGi,s.Ei+h.dEi};
   int ix=depth;while(ix<=prevDepth&&oldKey[ix]!=key)ix++;
   if(ix<=prevDepth)continue;'''

new_cs = '''   if(s.cost+h.dC>B&&h.dC>0)continue;
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   array<ll,3> key{s.cost+h.dC,s.Gi+h.dGi,s.Ei+h.dEi};
   int ix=depth;while(ix<=prevDepth&&oldKey[ix]!=key)ix++;
   if(ix<=prevDepth)continue;
   auto rej=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rej);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;
   double val=room+deltaF(s,h,1,price);
   double gain=val-pressure*p;
   if(gain<=bound)continue;'''

assert old_cs in e1
e1 = e1.replace(old_cs, new_cs, 1)
open('research/experiments/v39_fresh/e1_fast_chain.cpp', 'w').write(e1)

# --- Arm 2: e2_refresh_dual (dynamic dual & candidate refresh) ---
e2 = src
old_ep = ' if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));'
new_ep = ''' double pricedQG=max(1.0,Qsum+s.G),nextRefFrac=0.08;
 int refCnt=0;
 if(heat>.5&&N>=50)edgePrices(1.0/pricedQG);'''
assert old_ep in e2
e2 = e2.replace(old_ep, new_ep, 1)

old_hook = '   if(mainPass&&shortlist)net.save(s,frac);'
new_hook = '''   if(mainPass&&shortlist)net.save(s,frac);
   if(mainPass&&shortlist&&refCnt<4&&frac>=nextRefFrac&&frac<.85){
    double curQG=max(1.0,Qsum+s.G);
    if(abs(curQG-pricedQG)>0.03*pricedQG){
     pricedQG=curQG;nextRefFrac=frac+0.15;refCnt++;
     edgePrices(1.0/curQG);
     makeCandidates();
     if(invK)prepareIncoming();
     double qq=1.0/curQG;edgeScale=29000/(qq*100+.002);
     for(int ii=0;ii<N;++ii)for(int jj=0;jj<N;++jj)merit[ii][jj]=int(edgeScale*(qq*sv(ii,jj)-.002*rv(ii,jj)));
     edgeScale*=INV_B;
     for(int ii=0;ii<N;++ii){rerank(s,ii);pairCuts(s,ii);fillQ(ii,shortlist);}
     for(int aa=0;aa<N;++aa){
      BESTV[aa]=-1e9;
      for(int cc:preferred[aa])BESTV[aa]=max(BESTV[aa],sv(aa,cc)*s.invQG-0.002*rv(aa,cc)-gammaX*bid[cc]);
     }
    }
   }'''
assert old_hook in e2
e2 = e2.replace(old_hook, new_hook, 1)

old_band = '    static Band w;\n    w.apply(cur,rng,TL*.98);'
new_band = '    edgePrices(cur.invQG);makeCandidates();\n    static Band w;\n    w.apply(cur,rng,TL*.98);'
assert old_band in e2
e2 = e2.replace(old_band, new_band, 1)
open('research/experiments/v39_fresh/e2_refresh_dual.cpp', 'w').write(e2)

# --- Arm 3: e3_hb_swap (global heat-bath swap) ---
e3 = src
hb_swap_fn = '''
static bool heatBathSwap(const State&s,const WindowPenalty&w,RNG&r,Move&m,double invT,double price,double pressure,double&carry){
 int p1=(BADN&&r.range(4)==0)?s.pos[BADA[r.range(BADN)]]:r.range(N);
 int x=s.p[p1];
 int fs=N,lp=-1;
 for(int z:succ[x])fs=min(fs,s.pos[z]);
 for(int z:pred[x])lp=max(lp,s.pos[z]);
 int lo2=max(0,max(lp+1,w.freeAll?0:lo[x]-8));
 int hi2=min(N-1,min(fs-1,w.freeAll?N-1:hi[x]+8));
 if(lo2>=hi2)return false;
 unsigned mask=r.next()&65535;
 double T=therm/invT,slope=s.invQG*.001;
 double best=T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8),ss=0;
 Move bestM;bestM.type=-1;
 int baseW=w.freeAll?0:w.D[p1];
 int multX=w.freeAll?0:w.multiplier[x];
 for(int p2=lo2;p2<=hi2;++p2){
  if(abs(p2-p1)<=1)continue;
  int y=s.p[p2];
  int dx=0,dy=0;
  if(!w.freeAll){
   dx=WindowPenalty::distance(x,p2);
   dy=WindowPenalty::distance(y,p1);
   if(max(dx,dy)>8)continue;
  }
  Move tm;tm.type=1;tm.a=min(p1,p2);tm.c=max(p1,p2);tm.b=-1;
  deltaSwap(s,tm);
  if(s.cost+tm.dC>B&&tm.dC>0)continue;
  int wdiff=w.freeAll?0:(multX*dx+w.multiplier[y]*dy-baseW-w.D[p2]);
  double z=tm.dGi*slope-tm.dEi*2e-6-price*double(tm.dC)*INV_B-pressure*wdiff;
  double nx=shock[(mask+p2)&65535]*T;
  if(z+nx>best&&precedenceSwap(s,tm)){
   best=z+nx;bestM=tm;ss=nx;
  }
 }
 if(bestM.type<0)return false;
 m=bestM;carry=max(0.,ss);return true;
}
'''
e3 = e3.replace('static bool heatBath(', hb_swap_fn + '\nstatic bool heatBath(', 1)
old_hb_call = '''  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }'''
new_hb_call = '''  if(shortlist&&iters%GRate==0){
   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;
  }else if(shortlist&&soft&&(iters&(GRate-1))==(GRate>>1)){
   if(!heatBathSwap(s,win,rng,m,invT,price,pressure,carry))continue;
  }'''
assert old_hb_call in e3
e3 = e3.replace(old_hb_call, new_hb_call, 1)
open('research/experiments/v39_fresh/e3_hb_swap.cpp', 'w').write(e3)

# --- Arm 4: e4_trellis_plus (better Trellis + cutoff 0.87 + post-Band Trellis) ---
e4 = src
e4 = e4.replace('static constexpr int M=3841,H=8192,K=12288,J=4096;', 'static constexpr int M=4609,H=8192,K=12288,J=4096;', 1)
e4 = e4.replace('int size=3840;\n double start=0.283,next=start;', 'int size=4480;\n double start=0.20,next=start;', 1)
e4 = e4.replace('double nextMerge=.625;', 'double nextMerge=.50;', 1)
e4 = e4.replace('nextMerge+=.085;', 'nextMerge+=.07;', 1)
e4 = e4.replace('net.solve(b,deadline,max(0,net.n-960));', 'net.solve(b,deadline,max(0,net.n-1920));', 1)
e4 = e4.replace('double cutoff=.82;', 'double cutoff=.87;', 1)
old_band4 = '    static Band w;\n    w.apply(cur,rng,TL*.98);'
new_band4 = '''    static Band w;
    double fPreB=BEST_F;
    w.apply(cur,rng,TL*.975);
    if(BEST_F>fPreB+1e-12&&net.n&&elapsed()<TL*.988){
     cur=BEST;
     net.solve(cur,TL*.988);
    }'''
assert old_band4 in e4
e4 = e4.replace(old_band4, new_band4, 1)
open('research/experiments/v39_fresh/e4_trellis_plus.cpp', 'w').write(e4)

# --- Arm 5: e5_pivot_plus (stronger Pivot) ---
e5 = src
e5 = e5.replace('int mode=1,extent=12,outer=5;\n int every=2048,bias=5;\n double heat=.35,start=.28;',
                'int mode=1,extent=16,outer=6;\n int every=1024,bias=5;\n double heat=.35,start=.16;', 1)
open('research/experiments/v39_fresh/e5_pivot_plus.cpp', 'w').write(e5)
print("Generated all 5 Batch 1 arms successfully.")

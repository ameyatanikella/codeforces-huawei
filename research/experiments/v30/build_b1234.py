from pathlib import Path

# Start from v30_a2 (which already has v27b base + CSR succ/pred + flat OA/PINA + early budget skip + M_ARCS==0)
a2 = Path('research/experiments/v30/v30_a2.cpp').read_text()

# Add A1 (dynamic rerankIn) onto A2 -> B1
old_prep = '''static int invK,invQ[505][12],nr[505];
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
}'''
new_prep = '''static int invK,invQ[505][12],nr[505],invCand[505][24],nInvC[505];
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
  nInvC[v]=n;
  nr[v]=min(12,n);
  for(int k=0;k<nr[v];k++)invQ[v][k]=invCand[v][k];
 }
}
static void rerankIn(const State&s,int v){
 int j=s.pos[v],cnt=nInvC[v],m=0;
 if(!cnt)return;
 double key[12],scale=0.002+100.0*s.invQG;
 int*row=invQ[v];
 for(int t=0;t<cnt;t++){
  int u=invCand[v][t],i=s.pos[u],nx=s.at(i+1);
  uint32_t ej=junction[u][v];
  double join=(ej&524287)*.001*s.invQG-(ej>>19)*2e-6;
  double lost=0;
  if(nx>=0){
   uint32_t el=junction[u][nx];
   lost=(el&524287)*.001*s.invQG-(el>>19)*2e-6;
  }
  int dv=WindowPenalty::distance(v,i+(i<j)),du=WindowPenalty::distance(u,j-(i<j));
  ll dCv,dCu;
  if(i<j){
   ll om=s.PO[j]-s.PO[i+1],pm=s.PP[j]-s.PP[i+1];
   dCv=OA[v]*pm-PINA[v]*om;
   dCu=om*PINA[u]-pm*OA[u];
  }else{
   ll om1=s.PO[i+1]-s.PO[j+1],pm1=s.PP[i+1]-s.PP[j+1],om2=s.PO[i]-s.PO[j],pm2=s.PP[i]-s.PP[j];
   dCv=om1*PINA[v]-pm1*OA[v];
   dCu=OA[u]*pm2-PINA[u]*om2;
  }
  double penV=scale*min(0.5,0.06*dv)+clamp(0.65*double(dCv)*INV_B,-0.5*scale,2.0*scale);
  double penU=scale*min(0.5,0.06*du)+clamp(0.65*double(dCu)*INV_B,-0.5*scale,2.0*scale);
  double forgone=nx<0?0:lost-bid[nx];
  double value=join-rent*tax[u][v]-gammaX*forgone-(1-gammaX)*res[u]*alpha-min(penV,penU)-scale*(0.25*abs(i-j)/N);
  if(nx>=0)value-=prior*scale*(trust[u]/16.0);
  if(t==0)value+=.35*scale;
  if(m==12&&value<=key[11])continue;
  int k=min(m,11);
  while(k&&key[k-1]<value){key[k]=key[k-1];row[k]=row[k-1];--k;}
  key[k]=value;row[k]=u;if(m<12)m++;
 }
 nr[v]=m;
}'''
assert old_prep in a2
b1 = a2.replace(old_prep, new_prep, 1)
old_rr = '     rerank(s,u);\n     rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);'
new_rr = '     rerank(s,u);\n     rerank(s,(u+1)%N);if(invK){rerankIn(s,u);rerankIn(s,(u+1)%N);}pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);'
assert old_rr in b1
b1 = b1.replace(old_rr, new_rr, 1)
# Also use CSR in fourPrec
old_fp = '''static inline bool fourPrec(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 for(int k=a;k<b;k++)for(int v:succ[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<d)return false;
 for(int k=c;k<d;k++)for(int v:pred[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<c)return false;
 return true;
}'''
new_fp = '''static inline bool fourPrec(const State&s,const Move&m){
 if(!M_ARCS)return true;
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 const int*__restrict pp=s.p.data(),*__restrict ps=s.pos.data();
 const int*__restrict sa=sAdj.data(),*__restrict pa=pAdj.data();
 for(int k=a;k<b;k++){int u=pp[k];for(int e=sOff[u];e<sOff[u+1];e++){int q=ps[sa[e]];if(q>=b&&q<d)return false;}}
 for(int k=c;k<d;k++){int u=pp[k];for(int e=pOff[u];e<pOff[u+1];e++){int q=ps[pa[e]];if(q>=b&&q<c)return false;}}
 return true;
}'''
assert old_fp in b1
b1 = b1.replace(old_fp, new_fp, 1)
Path('research/experiments/v30/v30_b1.cpp').write_text(b1)

# --- B2: B1 + symmetric incoming sampling in quick() (25% of quick proposals pick v -> u from dynamic invQ[v]) ---
b2 = b1
old_q = ''' int x=s.pos[u],e=tableQ[u][(r>>35)&31];
 int v=e&65535;
 if(((r>>48)&3)==0&&recent.count>=4){
  v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;
  e=v;
 }'''
new_q = ''' int x,v,e;
 if(((r>>46)&3)==0&&invK&&nr[u]){
  v=u;
  int h=slotsQ[min(12,nr[v])][(r>>35)&31];
  u=invQ[v][h];
  x=s.pos[u];e=v;
 }else{
  x=s.pos[u];e=tableQ[u][(r>>35)&31];
  v=e&65535;
  if(((r>>48)&3)==0&&recent.count>=4){
   v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;
   e=v;
  }
 }'''
assert old_q in b2
b2 = b2.replace(old_q, new_q, 1)
# Need invK, invQ, nr forward-declared before quick()
b2 = b2.replace('static inline bool quick(', 'static int invK,invQ[505][12],nr[505],invCand[505][24],nInvC[505];\nstatic inline bool quick(', 1)
b2 = b2.replace('static int invK,invQ[505][12],nr[505],invCand[505][24],nInvC[505];\nstatic void prepareIncoming(){', 'static void prepareIncoming(){', 1)
Path('research/experiments/v30/v30_b2.cpp').write_text(b2)

# --- B3: B1 + mid-SA splice feedback (once at frac>=0.72) + full-stash end splice + focused MAOM ---
b3 = b1
# Forward declare splice before anneal
b3 = b3.replace('static State stash[64];', 'static int splice(State&s,const State&D,double stop,int limit,double mul);\nstatic State stash[64];', 1)
b3 = b3.replace(' long accepted=0,iters=0;', ' long accepted=0,iters=0;\n bool midSpliced=false;', 1)
old_hook = '   if(N>=20&&(iters&16383)==0){'
new_hook = '''   if(mainPass&&shortlist&&!midSpliced&&frac>=0.72&&ns>=4&&!BEST.p.empty()){
    midSpliced=true;
    double spStop=min(deadline,elapsed()+0.018);
    State cand=BEST;
    double b0=BEST_F;
    for(int j=0;j<min(ns,16)&&elapsed()<spStop;j++)
     splice(cand,stash[(ns-1-j)%64],spStop,153,1.);
    if(BEST_F>b0+1e-12){
     s=BEST;
     if(soft){win.init(s);win.total=0;fill_n(win.prefix,N+1,0);}
    }
   }
   if(N>=20&&(iters&16383)==0){'''
assert old_hook in b3
b3 = b3.replace(old_hook, new_hook, 1)
old_sp = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.949;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }'''
new_sp = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.952;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j++)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }'''
assert old_sp in b3
b3 = b3.replace(old_sp, new_sp, 1)
b3 = b3.replace('const int nOps=N>=30?5:4;', 'const int nOps=N>=30?2:1;', 1)
old_mb = '''    if(op==0)frontierSearch(cur,rng,7,1+rng.range(5),cw,maomStop);
    else if(op==1)mergeChains(cur,rng,0,N,cw);
    else if(op==2)assignFragments(cur,rng,1+rng.range(4),cw);
    else if(op==3){
     int K=(N<=250&&(it&8))?6:((it&4)?5:4);
     reinsertK(cur,rng,K,cw,maomStop);
    }

    else{
     int m=tightM?7+rng.range(7):10+rng.range(9);
     int n=min(N,m*(1+rng.range(tightM?3:6)));
     int l=rng.range(N-n+1);
     diagram(cur,rng,l,l+n,m,64,maomStop,cw);
    }'''
new_mb = '''    if(op==0){
     int K=(N<=250&&(it&2))?6:((it&1)?5:4);
     reinsertK(cur,rng,K,cw,maomStop);
    }else{
     int m=tightM?8+rng.range(7):11+rng.range(9);
     int n=min(N,m*(1+rng.range(tightM?3:6)));
     int l=rng.range(N-n+1);
     diagram(cur,rng,l,l+n,m,128,maomStop,cw);
    }'''
assert old_mb in b3
b3 = b3.replace(old_mb, new_mb, 1)
Path('research/experiments/v30/v30_b3.cpp').write_text(b3)

# --- B4: B3 + rough=1 in fan() (best-of-multiK) ---
b4 = b3.replace('multiK=4;rough=0;nShift=6;', 'multiK=4;rough=1;nShift=6;', 1)
Path('research/experiments/v30/v30_b4.cpp').write_text(b4)

print("Built v30_b1, b2, b3, b4")

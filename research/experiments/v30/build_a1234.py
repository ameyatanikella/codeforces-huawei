from pathlib import Path

base = Path('research/sources/former_names/solver_v27.cpp').read_text()

# Apply the 4 clean v27b core speedups onto v27.cpp to form our clean v30_base (equal footing with v27b)
def make_v27b_base(s):
    s = s.replace(
        '''static inline void applyBlock(State&s,const Move&m){
 rotate(s.p.begin()+m.a,s.p.begin()+m.b,s.p.begin()+m.c+1);
 s.rebuild(m.a,m.c);
}''',
        '''static inline void applyBlock(State&s,const Move&m){
 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];
 if(x<y){
  memcpy(t,p,sizeof(int)*x);memmove(p,p+x,sizeof(int)*y);memcpy(p+y,t,sizeof(int)*x);
 }else{
  memcpy(t,p+x,sizeof(int)*y);memmove(p+y,p,sizeof(int)*x);memcpy(p,t,sizeof(int)*y);
 }
 s.rebuild(m.a,m.c);
}''', 1)
    s = s.replace('static constexpr int forbidden=1000000;\n int total=0',
                  'static constexpr int forbidden=1000000;\n bool freeAll=false;\n int total=0', 1)
    s = s.replace('template<class Reject>int delta(const State&s,const Move&m,int old,Reject reject)const{\n  const int a=m.a',
                  'template<class Reject>int delta(const State&s,const Move&m,int old,Reject reject)const{\n  if(freeAll)return 0;\n  const int a=m.a', 1)
    s = s.replace('void update(const State&s,const Move&m,int diff){\n  const int was=total;',
                  'void update(const State&s,const Move&m,int diff){\n  if(freeAll)return;\n  const int was=total;', 1)
    s = s.replace('  if(total)for(int k=was?a:0;k<N;++k)prefix[k+1]=prefix[k]+D[k];',
                  '''  if(total){
   for(int k=was?a:0;k<=(was?c:N-1);++k)prefix[k+1]=prefix[k]+D[k];
   if(was&&diff)for(int k=c+2;k<=N;k++)prefix[k]+=diff;
  }''', 1)
    s = s.replace('  win.init(s);\n }',
                  '  win.init(s);\n  win.freeAll=true;\n  for(int u=0;u<N;u++)if(lo[u]||hi[u]!=N-1)win.freeAll=false;\n }', 1)
    s = s.replace('if((iters&65535)==0)win.adjust(s);',
                  'if(!win.freeAll&&(iters&65535)==0)win.adjust(s);', 1)
    s = s.replace('double z=sv(x,y)*s.invQG-.002*rv(x,y);',
                  'uint32_t e=junction[x][y];\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);', 1)
    s = s.replace('return q-sv(x,y)*s.invQG+.002*rv(x,y);',
                  'uint32_t e=junction[x][y];\n     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);', 1)
    return s

vbase = make_v27b_base(base)

# --- A1: Dynamic cost/window/displacement-aware rerankIn(s, v) for invQ[v] ---
a1 = vbase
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
  if(t==0)value+=.35*scale;
  if(m==12&&value<=key[11])continue;
  int k=min(m,11);
  while(k&&key[k-1]<value){key[k]=key[k-1];row[k]=row[k-1];--k;}
  key[k]=value;row[k]=u;if(m<12)m++;
 }
 nr[v]=m;
}'''
assert old_prep in a1
a1 = a1.replace(old_prep, new_prep, 1)
old_rr = '     rerank(s,u);\n     rerank(s,(u+1)%N);pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);'
new_rr = '     rerank(s,u);\n     rerank(s,(u+1)%N);if(invK){rerankIn(s,u);rerankIn(s,(u+1)%N);}pairCuts(s,u);pairCuts(s,(u+1)%N);fillQ(u,shortlist);fillQ((u+1)%N,shortlist);'
assert old_rr in a1
a1 = a1.replace(old_rr, new_rr, 1)
Path('research/experiments/v30/v30_a1.cpp').write_text(a1)

# --- A2: Fast engine (CSR succ/pred + flat O/PIN + early budget skip in chainStep + M_ARCS==0 fast path) ---
a2 = vbase
a2 = a2.replace('static int N;', 'static int N,M_ARCS=0;\nstatic int sOff[505],pOff[505];\nstatic vector<int>sAdj,pAdj;\nstatic ll OA[505],PINA[505];', 1)
a2 = a2.replace('int M=(int)readInt();', 'int M=(int)readInt();M_ARCS=M;', 1)
old_after_read = ' U=Qsum+100.0*(N-1);'
new_after_read = ''' for(int i=0;i<N;i++){OA[i]=O[i];PINA[i]=PIN[i];}
 sOff[0]=pOff[0]=0;
 for(int i=0;i<N;i++){
  sOff[i+1]=sOff[i]+(int)succ[i].size();
  for(int v:succ[i])sAdj.push_back(v);
  pOff[i+1]=pOff[i]+(int)pred[i].size();
  for(int u:pred[i])pAdj.push_back(u);
 }
 U=Qsum+100.0*(N-1);'''
assert old_after_read in a2
a2 = a2.replace(old_after_read, new_after_read, 1)

# Faster rebuild using flat OA/PINA
old_reb = ''' void rebuild(int a,int c){
  for(int k=a;k<=c;k++){
   pos[p[k]]=k;
   PO[k+1]=PO[k]+O[p[k]];
   PP[k+1]=PP[k]+PIN[p[k]];
  }
 }'''
new_reb = ''' void rebuild(int a,int c){
  int*__restrict pp=p.data(),*__restrict ps=pos.data();
  ll*__restrict po=PO.data(),*__restrict pi=PP.data();
  ll co=po[a],cp=pi[a];
  for(int k=a;k<=c;k++){
   int v=pp[k];
   ps[v]=k;
   co+=OA[v];cp+=PINA[v];
   po[k+1]=co;pi[k+1]=cp;
  }
 }'''
assert old_reb in a2
a2 = a2.replace(old_reb, new_reb, 1)

# Faster precedenceBlock using CSR + M_ARCS==0
old_pb = '''static inline bool precedenceBlock(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 if(lenA<=lenB){
  for(int k=a;k<b;k++)for(int y:succ[s.p[k]]){
   int q=s.pos[y];
   if(q>=b&&q<=c)return false;
  }
 }
 else{
  for(int k=b;k<=c;k++)for(int x:pred[s.p[k]]){
   int q=s.pos[x];
   if(q>=a&&q<b)return false;
  }
 }
 return true;
}'''
new_pb = '''static inline bool precedenceBlock(const State&s,const Move&m){
 if(!M_ARCS)return true;
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 const int*__restrict pp=s.p.data(),*__restrict ps=s.pos.data();
 if(lenA<=lenB){
  const int*__restrict adj=sAdj.data();
  for(int k=a;k<b;k++){
   int u=pp[k],e0=sOff[u],e1=sOff[u+1];
   for(int e=e0;e<e1;e++){
    int q=ps[adj[e]];
    if(q>=b&&q<=c)return false;
   }
  }
 }
 else{
  const int*__restrict adj=pAdj.data();
  for(int k=b;k<=c;k++){
   int u=pp[k],e0=pOff[u],e1=pOff[u+1];
   for(int e=e0;e<e1;e++){
    int q=ps[adj[e]];
    if(q>=a&&q<b)return false;
   }
  }
 }
 return true;
}'''
assert old_pb in a2
a2 = a2.replace(old_pb, new_pb, 1)

# Early budget skip in chainStep before w.delta()
old_cs_dc = '   h.dC=(s.PO[D]-s.PO[C])*(s.PP[C]-s.PP[L])-(s.PP[D]-s.PP[C])*(s.PO[C]-s.PO[L]);'
new_cs_dc = '   h.dC=(s.PO[D]-s.PO[C])*(s.PP[C]-s.PP[L])-(s.PP[D]-s.PP[C])*(s.PO[C]-s.PO[L]);\n   if(s.cost+h.dC>B)continue;'
assert old_cs_dc in a2
a2 = a2.replace(old_cs_dc, new_cs_dc, 1)
Path('research/experiments/v30/v30_a2.cpp').write_text(a2)

# --- A3: Cost-aware pairCuts + mode=1 (give +6.25% more SA to quick/fan/chainStep) ---
a3 = vbase
old_pc = '  int g=crossVal(s,a,b)-int(term*28000*(double(d)/N+.16*min(9,min(A,B))));'
new_pc = '''  ll swapC=(O[y]-O[x])*(s.PP[b]-s.PP[a+1])-(PIN[y]-PIN[x])*(s.PO[b]-s.PO[a+1])+(O[y]*PIN[x]-O[x]*PIN[y]);
  if(a>b)swapC=-swapC;
  int g=crossVal(s,a,b)-int(swapC*edgeScale)-int(term*28000*(.16*min(9,min(A,B))));'''
assert old_pc in a3
a3 = a3.replace(old_pc, new_pc, 1)
a3 = a3.replace('const int mode=2,width=4,bias=6;', 'const int mode=1,width=4,bias=6;', 1)
Path('research/experiments/v30/v30_a3.cpp').write_text(a3)

# --- A4: Best-of-multiK in fan() (rough=1) + focused post-SA (full stash splice + diagram W=128 + reinsertK) ---
a4 = vbase
a4 = a4.replace('multiK=4;rough=0;nShift=6;', 'multiK=4;rough=1;nShift=6;', 1)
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
assert old_sp in a4
a4 = a4.replace(old_sp, new_sp, 1)
a4 = a4.replace('const int nOps=N>=30?5:4;', 'const int nOps=N>=30?2:1;', 1)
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
assert old_mb in a4
a4 = a4.replace(old_mb, new_mb, 1)
Path('research/experiments/v30/v30_a4.cpp').write_text(a4)

print("Built v30_a1, v30_a2, v30_a3, v30_a4")

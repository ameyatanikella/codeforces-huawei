from pathlib import Path

# Start from solver_v27.cpp + v27b's exact 4 speedups (identical behavior to bin/v27b!)
base = Path('research/sources/former_names/solver_v27.cpp').read_text()

def make_v27b(s):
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

v27b = make_v27b(base)

# --- H1: Progressive LK depth ramp (depth 0 -> 2 -> 4 -> 7 starting at frac=0.32, + keep chainStep active when freeAll) ---
h1 = v27b
old_depth = '     prevDepth=fraction>=origin?layers:0;'
new_depth = '     prevDepth=fraction>=origin?layers:(fraction>=0.48?4:(fraction>=0.32?2:0));'
assert old_depth in h1
h1 = h1.replace(old_depth, new_depth, 1)
# Also keep soft=true (so chainStep stays active until 1.0) when win.freeAll is true!
old_close = '    if(u>=1.0)closeWindows();'
new_close = '    if(u>=1.0&&!win.freeAll)closeWindows();'
assert old_close in h1
h1 = h1.replace(old_close, new_close, 1)
Path('research/experiments/v31/v31_h1.cpp').write_text(h1)

# --- H2: Root-only 2nd-best fallback branch in chainStep (only at depth==prevDepth && prevDepth>=2, recurses with min(depth-1, 3)) ---
h2 = v27b
old_more_decl = '  Move more;int arg1=N,arg2=N;'
new_more_decl = '  Move more,more2;int arg1=N,arg2=N,a2_1=N,a2_2=N;double best2=best,rem2=0;'
assert old_more_decl in h2
h2 = h2.replace(old_more_decl, new_more_decl, 1)

old_upd_best = '    best=gain;more=h;remain=val;arg1=x;arg2=y;bound=max(bound,best-ceiling);'
new_upd_best = '''    if(depth==prevDepth&&prevDepth>=2&&more.b){best2=best;more2=more;rem2=remain;a2_1=arg1;a2_2=arg2;}
    best=gain;more=h;remain=val;arg1=x;arg2=y;bound=max(bound,best-ceiling);'''
assert old_upd_best in h2
h2 = h2.replace(old_upd_best, new_upd_best, 1)

old_rec = '''  if(more.b){
   if(chainStep(s,w,more,remain,price,pressure,depth-1))return true;
   dead[arg1][arg2]=tick;
  }'''
new_rec = '''  if(more.b){
   if(chainStep(s,w,more,remain,price,pressure,depth-1))return true;
   dead[arg1][arg2]=tick;
   if(depth==prevDepth&&more2.b&&best2>best-0.35*scal){
    if(chainStep(s,w,more2,rem2,price,pressure,min(depth-1,3)))return true;
    dead[a2_1][a2_2]=tick;
   }
  }'''
assert old_rec in h2
h2 = h2.replace(old_rec, new_rec, 1)
Path('research/experiments/v31/v31_h2.cpp').write_text(h2)

# --- H3: GLS stagnation unlock (decay trust lock-in when BEST_F stalls + stronger BADA focus) ---
h3 = v27b
h3 = h3.replace('static double conf,prior;', 'static double conf,prior;\nstatic bool stalled=false;', 1)
h3 = h3.replace(' long accepted=0,iters=0;', ' long accepted=0,iters=0;\n double lastBF=BEST_F,lastImpF=0.0;', 1)
old_inv = '   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));'
new_inv = '''   if(BEST_F>lastBF+1e-12){lastBF=BEST_F;lastImpF=frac;stalled=false;}
   else if(frac>=0.40&&frac-lastImpF>=0.06){stalled=true;}
   prior=stalled?0.0:0.06;
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));'''
assert old_inv in h3
h3 = h3.replace(old_inv, new_inv, 1)
Path('research/experiments/v31/v31_h3.cpp').write_text(h3)

# --- H4: v27b + consensusDiagram + full-stash splice + focused MAOM (ZERO changes to SA!) ---
h4 = v27b
cd_fn = '''
static bool consensusDiagram(State&s,const State&D,RNG&rng,int maxM,int W,double stop,double costWeight=1.0){
 using U64=uint64_t;
 if(N<6||D.p.size()!=(size_t)N||elapsed()>=stop)return false;
 int nextD[505];
 for(int i=0;i<N;i++)nextD[D.p[i]]=(i+1<N)?D.p[i+1]:-1;
 int cuts[505],nc=0;
 cuts[nc++]=0;
 for(int i=1;i<N;i++)if(nextD[s.p[i-1]]!=s.p[i])cuts[nc++]=i;
 cuts[nc++]=N;
 int C=nc-1;
 if(C<3)return false;
 int m=min({C,maxM,24});
 int c0=rng.range(C-m+1);
 int L=cuts[c0],R=cuts[c0+m];
 const U64 all=(1ULL<<m)-1;
 auto edge=[&](int i,int j){return sv(s.at(i),s.at(j))*s.invQG-.002*rv(s.at(i),s.at(j));};
 int p[25],id[505];
 for(int i=0;i<=m;i++)p[i]=cuts[c0+i];
 struct Unit{int n,l,r;U64 need;ll o,w;};
 Unit a[24];
 double arc[25][24],leave[24],cross[24][24];
 const double cwB=costWeight*INV_B;
 for(int i=0;i<m;i++){
  int st=p[i],en=p[i+1];
  Unit&u=a[i];
  u={en-st,L,R-(en-st),0,s.PO[en]-s.PO[st],s.PP[en]-s.PP[st]};
  for(int k=st;k<en;k++){
   int x=s.p[k];id[k]=i;
   u.l=max(u.l,lo[x]-(k-st));u.r=min(u.r,hi[x]-(k-st));
   for(int y:pred[x]){int py=s.pos[y];if(py>=L&&py<st)u.need|=1ULL<<id[py];}
  }
  for(int j=0;j<=m;j++)arc[j][i]=edge(j==m?L-1:p[j+1]-1,st)-edge(st-1,st);
  leave[i]=edge(en-1,R)-edge(R-1,R);
  for(int j=0;j<i;j++)cross[i][j]=(double(u.o)*a[j].w-double(a[j].o)*u.w)*cwB;
 }
 struct Node{U64 mask;double score;int at,last,prev;};
 vector<Node>layer((m+1)*W),pool;pool.reserve(m*W);
 layer[0]={0,0,L,m,-1};
 int H=1;while(H<4*m*W)H*=2;
 vector<int>tab(H,-1);
 int count=1;
 for(int h=0;h<m;h++){
  if((h&3)==0&&elapsed()>=stop)return false;
  pool.clear();fill(tab.begin(),tab.end(),-1);
  for(int b=0;b<count;b++){
   auto f=layer[h*W+b];U64 rest=all^f.mask;
   for(U64 t=rest;t;t&=t-1){
    int i=__builtin_ctzll(t);auto&u=a[i];
    if((rest&u.need)||f.at<u.l||f.at>u.r)continue;
    double q=f.score+arc[f.last][i];
    for(U64 x=rest&((1ULL<<i)-1);x;x&=x-1)q-=cross[i][__builtin_ctzll(x)];
    if(h+1==m)q+=leave[i];
    Node z{f.mask|(1ULL<<i),q,f.at+u.n,i,b};
    U64 k=z.mask*11995408973635179863ULL+i*10150724397891781847ULL;
    int slot=(k^(k>>32))&(H-1);
    while(tab[slot]>=0){
     Node&old=pool[tab[slot]];
     if(old.mask==z.mask&&old.last==i){if(q>old.score)old=z;break;}
     slot=(slot+1)&(H-1);
    }
    if(tab[slot]<0){tab[slot]=int(pool.size());pool.push_back(z);}
   }
  }
  if(pool.empty())return false;
  count=min(W,int(pool.size()));
  auto cmp=[](const Node&x,const Node&y){return x.score>y.score;};
  if((int)pool.size()>W)nth_element(pool.begin(),pool.begin()+W,pool.end(),cmp);
  if(h+1==m)sort(pool.begin(),pool.begin()+count,cmp);
  copy_n(pool.begin(),count,layer.begin()+(h+1)*W);
 }
 for(int b=0;b<count&&layer[m*W+b].score>1e-12;b++){
  auto path=s.p;int k=b;
  for(int h=m;h;h--){auto&z=layer[h*W+k];int i=z.last;copy(s.p.begin()+p[i],s.p.begin()+p[i+1],path.begin()+z.at-a[i].n);k=z.prev;}
  double f=s.F();considerRoute(s,path);
  if(s.F()>f)return true;
 }
 return false;
}
'''
h4 = h4.replace('static void mergeChains(', cd_fn + 'static void mergeChains(', 1)
old_sp = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.949;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
   }'''
new_sp = '''   if(N>=50&&!BEST.p.empty()){
    const double f=.952;
    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j++)
     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);
    const double cdStop=TL*.964;
    for(int it=0;ns>0&&elapsed()<cdStop;it++){
     const State&D=stash[(ns-1-(it%min(ns,64)))%64];
     consensusDiagram(cur,D,rng,12+rng.range(7),128,cdStop,1.0);
    }
   }'''
assert old_sp in h4
h4 = h4.replace(old_sp, new_sp, 1)
h4 = h4.replace('const int nOps=N>=30?5:4;', 'const int nOps=N>=30?2:1;', 1)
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
assert old_mb in h4
h4 = h4.replace(old_mb, new_mb, 1)
Path('research/experiments/v31/v31_h4.cpp').write_text(h4)

print("Built v31_h1, h2, h3, h4")

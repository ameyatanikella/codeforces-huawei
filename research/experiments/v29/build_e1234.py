with open('research/sources/former_names/solver_v27.cpp') as f:
    base = f.read()

# --- E1: Clean fast-core (v27b's 4 speedups + M_ARCS==0 fast path in precedenceBlock) ---
e1 = base
# 1. Shorter-block scratch buffer in applyBlock
old_ab = '''static inline void applyBlock(State&s,const Move&m){
 rotate(s.p.begin()+m.a,s.p.begin()+m.b,s.p.begin()+m.c+1);
 s.rebuild(m.a,m.c);
}'''
new_ab = '''static inline void applyBlock(State&s,const Move&m){
 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];
 if(x<y){
  memcpy(t,p,sizeof(int)*x);memmove(p,p+x,sizeof(int)*y);memcpy(p+y,t,sizeof(int)*x);
 }else{
  memcpy(t,p+x,sizeof(int)*y);memmove(p+y,p,sizeof(int)*x);memcpy(p,t,sizeof(int)*y);
 }
 s.rebuild(m.a,m.c);
}'''
assert old_ab in e1
e1 = e1.replace(old_ab, new_ab, 1)

# 2. M_ARCS == 0 fast path in precedenceBlock
e1 = e1.replace('static int N;', 'static int N,M_ARCS=0;', 1)
e1 = e1.replace('int M=(int)readInt();', 'int M=(int)readInt();M_ARCS=M;', 1)
old_pb = '''static inline bool precedenceBlock(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;'''
new_pb = '''static inline bool precedenceBlock(const State&s,const Move&m){
 if(!M_ARCS)return true;
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;'''
assert old_pb in e1
e1 = e1.replace(old_pb, new_pb, 1)

# 3. WindowPenalty freeAll + O(moved) incremental prefix rebuild
e1 = e1.replace(
    'static constexpr int forbidden=1000000;\n int total=0',
    'static constexpr int forbidden=1000000;\n bool freeAll=false;\n int total=0',
    1
)
e1 = e1.replace(
    'template<class Reject>int delta(const State&s,const Move&m,int old,Reject reject)const{\n  const int a=m.a',
    'template<class Reject>int delta(const State&s,const Move&m,int old,Reject reject)const{\n  if(freeAll)return 0;\n  const int a=m.a',
    1
)
e1 = e1.replace(
    'void update(const State&s,const Move&m,int diff){\n  const int was=total;',
    'void update(const State&s,const Move&m,int diff){\n  if(freeAll)return;\n  const int was=total;',
    1
)
old_wp_upd = '  if(total)for(int k=was?a:0;k<N;++k)prefix[k+1]=prefix[k]+D[k];'
new_wp_upd = '''  if(total){
   for(int k=was?a:0;k<=(was?c:N-1);++k)prefix[k+1]=prefix[k]+D[k];
   if(was&&diff)for(int k=c+2;k<=N;k++)prefix[k]+=diff;
  }'''
assert old_wp_upd in e1
e1 = e1.replace(old_wp_upd, new_wp_upd, 1)

e1 = e1.replace(
    '  win.init(s);\n }',
    '  win.init(s);\n  win.freeAll=true;\n  for(int u=0;u<N;u++)if(lo[u]||hi[u]!=N-1)win.freeAll=false;\n }',
    1
)
e1 = e1.replace(
    'if((iters&65535)==0)win.adjust(s);',
    'if(!win.freeAll&&(iters&65535)==0)win.adjust(s);',
    1
)

# 4. Packed junction reads in chainStep
e1 = e1.replace(
    'double z=sv(x,y)*s.invQG-.002*rv(x,y);',
    'uint32_t e=junction[x][y];\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);',
    1
)
e1 = e1.replace(
    'return q-sv(x,y)*s.invQG+.002*rv(x,y);',
    'uint32_t e=junction[x][y];\n     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);',
    1
)

with open('research/experiments/v29/v29_e1.cpp', 'w') as f:
    f.write(e1)

# --- E2: E1 + Coalition-block chainStep (nextK=40, cLen capped at 8) ---
e2 = e1
old_cl = '    bool side=t&1;int len=1+t/(2*span);'
new_cl = '    bool side=t&1;int rnd=t/(2*span);int cLen=min(8,side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]]);int len=rnd==0?1:(cLen>1?cLen:2);'
assert old_cl in e2
e2 = e2.replace(old_cl, new_cl, 1)
e2 = e2.replace('nextK=30;stepK=5;', 'nextK=40;stepK=5;', 1)

with open('research/experiments/v29/v29_e2.cpp', 'w') as f:
    f.write(e2)

# --- E3: E2 + Closed-loop 2-link closing cuts in chainStep ---
e3 = e2
old_cs_gen = '''    bool side=t&1;int rnd=t/(2*span);int cLen=min(8,side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]]);int len=rnd==0?1:(cLen>1?cLen:2);
    int a=min(i,j),b=max(i,j),k;
    if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
    else k=side?min(N,b+len):max(0,a-len);
    if(k==a||k==b)continue;'''
new_cs_gen = '''    bool side=t&1;int rnd=t/(2*span);
    int a=min(i,j),b=max(i,j),k=-1;
    if(rnd<2){
     int cLen=min(8,side?coalFwd[s.p[j]]:coalBwd[s.p[i-1]]);
     int len=rnd==0?1:(cLen>1?cLen:2);
     if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
     else k=side?min(N,b+len):max(0,a-len);
    }else{
     // Closed-loop 2-link cut: connect y=p[j-1] to its #1 preferred succ, or x=p[i] to its #1 preferred pred
     if(side){
      int y=j?s.p[j-1]:-1;
      if(y>=0&&PREFN[y]>0)k=s.pos[PREF[y*24]&65535];
     }else{
      int x=i<N?s.p[i]:-1;
      if(x>=0&&nr[x]>0)k=s.pos[invQ[x][0]]+1;
     }
     if(k<0||k>N||!((i<j)?(k<i||k>j):(k>j&&k<i)))continue;
    }
    if(k==a||k==b)continue;'''
assert old_cs_gen in e3
e3 = e3.replace(old_cs_gen, new_cs_gen, 1)
e3 = e3.replace('nextK=40;stepK=5;', 'nextK=50;stepK=5;', 1)

with open('research/experiments/v29/v29_e3.cpp', 'w') as f:
    f.write(e3)

# --- E4: E2 + Focused Post-SA (full stash splice + MAOM focused on diagram W=128 & reinsertK, keeping cutoff=0.925) ---
e4 = e2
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
assert old_sp in e4
e4 = e4.replace(old_sp, new_sp, 1)

old_maom = '''   const int nOps=N>=30?5:4;'''
new_maom = '''   const int nOps=N>=30?2:1;'''
assert old_maom in e4
e4 = e4.replace(old_maom, new_maom, 1)

old_maom_body = '''    if(op==0)frontierSearch(cur,rng,7,1+rng.range(5),cw,maomStop);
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
new_maom_body = '''    if(op==0){
     int K=(N<=250&&(it&2))?6:((it&1)?5:4);
     reinsertK(cur,rng,K,cw,maomStop);
    }else{
     int m=tightM?8+rng.range(7):11+rng.range(9);
     int n=min(N,m*(1+rng.range(tightM?3:6)));
     int l=rng.range(N-n+1);
     diagram(cur,rng,l,l+n,m,128,maomStop,cw);
    }'''
assert old_maom_body in e4
e4 = e4.replace(old_maom_body, new_maom_body, 1)

with open('research/experiments/v29/v29_e4.cpp', 'w') as f:
    f.write(e4)

print("Built v29_e1, e2, e3, e4")

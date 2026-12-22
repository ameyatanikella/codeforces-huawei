import subprocess, time

src = open('research/sources/former_names/solver_v38_original.cpp').read()
fc = src

# 1. Add junctionT[505][505] and curJ[505]
fc = fc.replace('static uint32_t junction[505][505];',
                'static uint32_t junction[505][505],junctionT[505][505],curJ[505];', 1)
fc = fc.replace('for(int i=0;i<=N;i++)junction[i][N]=junction[N][i]=0;',
                'for(int i=0;i<=N;i++)junction[i][N]=junction[N][i]=junctionT[i][N]=junctionT[N][i]=0;', 1)
fc = fc.replace('for(int v=0;v<N;++v)junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);',
                'for(int v=0;v<N;++v){uint32_t jv=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);junction[u][v]=jv;junctionT[v][u]=jv;}', 1)

curJ_helper = '''
static inline void syncCurJ(const State&s){
 curJ[0]=0;
 for(int k=1;k<N;++k)curJ[k]=junction[s.p[k-1]][s.p[k]];
 curJ[N]=0;
}
static inline void fixCurJ(const State&s,int k){
 curJ[k]=(k>0&&k<N)?junction[s.p[k-1]][s.p[k]]:0u;
}
static inline void rotCurJ(const State&s,int a,int b,int c){
 // After rotating [a,b) and [b,c+1) -> [a, a+y) and [a+y, c+1):
 // internal edges of [a,b) are curJ[a+1..b-1] (len x-1) -> move to curJ[a+y+1..c]
 // internal edges of [b,c+1) are curJ[b+1..c] (len y-1) -> move to curJ[a+1..a+y-1]
 // Wait: simplest & fastest is just rotating curJ[a..c] by (b-a), then fixing the 3 boundary cuts a, a+c+1-b, c+1!
 // Verify: edge at k in [a+1..b-1] moved right by y; edge at k in [b+1..c] moved left by x.
 // Rotating curJ[a..c] with split b moves [a..b-1] right by y (so a+1..b-1 -> a+y+1..c!) and [b..c] left by x (so b+1..c -> a+1..a+y-1!).
 // Then curJ[a], curJ[a+y], curJ[c+1] are overwritten with the 3 new junctions! EXACT!
 uint32_t*q=curJ+a,t[505];
 int x=b-a,y=c+1-b;
 if(x<y){
  memcpy(t,q,sizeof(uint32_t)*x);memmove(q,q+x,sizeof(uint32_t)*y);memcpy(q+y,t,sizeof(uint32_t)*x);
 }else{
  memcpy(t,q+x,sizeof(uint32_t)*y);memmove(q+y,q,sizeof(uint32_t)*x);memcpy(q,t,sizeof(uint32_t)*y);
 }
 fixCurJ(s,a);fixCurJ(s,a+y);fixCurJ(s,c+1);
}
'''
fc = fc.replace('static int oldP=2,GAP=6,coalP=3;', curJ_helper + '\nstatic int oldP=2,GAP=6,coalP=3;', 1)

# Use curJ in quick()!
old_q = ''' int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],A=s.p[a],D=s.p[b],C=c==N?N:s.p[c];
 uint32_t g=junction[i][D]+junction[j][C]+junction[k][A],h=junction[i][A]+junction[j][D]+junction[k][C];'''
new_q = ''' int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],A=s.p[a],D=s.p[b],C=c==N?N:s.p[c];
 uint32_t g=junction[i][D]+junction[j][C]+junction[k][A],h=curJ[a]+curJ[b]+curJ[c];'''
assert old_q in fc
fc = fc.replace(old_q, new_q, 1)

# Use curJ and junctionT in fan()!
old_f1 = ' uint32_t l=junction[u][v],h=junction[u][x]+junction[y][v];'
new_f1 = ' uint32_t l=junction[u][v],h=curJ[i]+curJ[j];\n const uint32_t *jRowY=junction[y],*jColX=junctionT[x];'
assert old_f1 in fc
fc = fc.replace(old_f1, new_f1, 1)
old_f2 = '  uint32_t ge=l+junction[y][d]+junction[o][x],old=h+junction[o][d];'
new_f2 = '  uint32_t ge=l+jRowY[d]+jColX[o],old=h+curJ[w];'
assert old_f2 in fc
fc = fc.replace(old_f2, new_f2, 1)

# Use curJ and junctionT in chainStep()!
old_cs1 = ''' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};
 int g=-1;double low=1e5;
 for(int k:cuts)if(k&&k<N){
  int x=s.p[k-1],y=s.p[k];
  uint32_t e=junction[x][y];
  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);
  if(z<low)g=k,low=z;
 }'''
new_cs1 = ''' int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};
 int g=-1;double low=1e5;
 double invQGs=s.invQG*.001;
 for(int k:cuts)if(k&&k<N){
  uint32_t e=curJ[k];
  double z=(e&524287)*invQGs-.000002*(e>>19);
  if(z<low)g=k,low=z;
 }'''
assert old_cs1 in fc
fc = fc.replace(old_cs1, new_cs1, 1)

old_cs2 = '  int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];'
new_cs2 = '  int a0=s.p[g-1],b0=s.p[g];uint32_t old=curJ[g];double cScale=price*INV_B;'
assert old_cs2 in fc
fc = fc.replace(old_cs2, new_cs2, 1)

old_cs3 = '   uint32_t one=junction[xi][yj],two=old+(i==g?junction[xj][yj]:junction[xi][yi]);'
new_cs3 = '   uint32_t one=junction[xi][yj],two=old+(i==g?curJ[j]:curJ[i]);\n   const uint32_t *jRowXj=junction[xj],*jColYi=junctionT[yi];'
assert old_cs3 in fc
fc = fc.replace(old_cs3, new_cs3, 1)

old_cs4 = '    uint32_t A=one+junction[xj][yk]+junction[xk][yi],Z=two+junction[xk][yk];'
new_cs4 = '    uint32_t A=one+jRowXj[yk]+jColYi[xk],Z=two+curJ[k];'
assert old_cs4 in fc
fc = fc.replace(old_cs4, new_cs4, 1)

old_cs5 = '''   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
new_cs5 = '''   if(s.cost+h.dC>B&&h.dC>0)continue;
   double rem=room+h.dGi*invQGs-.000002*h.dEi-h.dC*cScale;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   auto rej=[&](int x){return rem<=pressure*x+bound;};
   int p=w.delta(s,h,d,rej);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
assert old_cs5 in fc
fc = fc.replace(old_cs5, new_cs5, 1)

# 2. WindowPenalty shorter-block-first + 1-elem + zero-total specialization
old_wd = '''  int diff=-old;
  if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  return diff;'''
new_wd = '''  int diff=-old;
  if(b-a<=c-b+1){
   if(!run(a,b-1,c-b+1,diff,reject)||!run(b,c,a-b,diff,reject))return forbidden;
  }else{
   if(!run(b,c,a-b,diff,reject)||!run(a,b-1,c-b+1,diff,reject))return forbidden;
  }
  return diff;'''
assert old_wd in fc
fc = fc.replace(old_wd, new_wd, 1)

old_run = ''' template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  for(int j0=from;j0<=to;j0+=16){
   int mx=0,sum=0;
   if(j0+15<=to){
    for(int j=j0;j<j0+16;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }else{
    for(int j=j0;j<=to;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }
   if(mx>8)return false;
   diff+=sum;
   if(reject(diff))return false;
  }
  return true;
 }'''
new_run = ''' template<class Reject>bool run(int from,int to,int sh,int&diff,Reject&reject)const{
  if(from==to){
   int w=max(0,max(LOK[from]-sh,HIK[from]+sh));
   if(w>8)return false;
   diff+=w*weight[from];
   return !reject(diff);
  }
  if(!total){
   const int16_t*arr=(sh>0)?HIK:LOK;
   const int s=sh>0?sh:-sh;
   for(int j0=from;j0<=to;j0+=16){
    int mx=0,sum=0;
    if(j0+15<=to){
     for(int j=j0;j<j0+16;j++){
      int w=max(0,arr[j]+s);mx=max(mx,w);sum+=w*weight[j];
     }
    }else{
     for(int j=j0;j<=to;j++){
      int w=max(0,arr[j]+s);mx=max(mx,w);sum+=w*weight[j];
     }
    }
    if(mx>8)return false;
    diff+=sum;
    if(reject(diff))return false;
   }
   return true;
  }
  for(int j0=from;j0<=to;j0+=16){
   int mx=0,sum=0;
   if(j0+15<=to){
    for(int j=j0;j<j0+16;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }else{
    for(int j=j0;j<=to;j++){
     int w=max(0,max(LOK[j]-sh,HIK[j]+sh));mx=max(mx,w);sum+=w*weight[j];
    }
   }
   if(mx>8)return false;
   diff+=sum;
   if(reject(diff))return false;
  }
  return true;
 }'''
assert old_run in fc
fc = fc.replace(old_run, new_run, 1)

# 3. Maintain curJ EXACTLY on every state change!
fc = fc.replace(' if(shortlist)initQ(shortlist);', ' if(shortlist){initQ(shortlist);syncCurJ(s);}', 1)
fc = fc.replace(' if(w.freeAll){applyMove(s,m);return;}',
                ' if(w.freeAll){applyMove(s,m);rotCurJ(s,m.a,m.b,m.c);return;}', 1)
fc = fc.replace(' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();\n}',
                ' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();\n rotCurJ(s,m.a,m.b,m.c);\n}', 1)
fc = fc.replace('if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}',
                'if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);if(m.type==1){fixCurJ(s,m.a);fixCurJ(s,m.a+1);fixCurJ(s,m.c);fixCurJ(s,m.c+1);}else{for(int k=m.a;k<=m.c+1;++k)fixCurJ(s,k);}}', 1)
fc = fc.replace('w.update(s,m,ans.diff);\n }',
                'w.update(s,m,ans.diff);\n  for(int k=m.a;k<=m.c+1;++k)fixCurJ(s,k);\n }', 1)
fc = fc.replace('w.update(s,m,delta);return true;', 'w.update(s,m,delta);for(int k=a;k<=c;++k)fixCurJ(s,k);return true;', 1)
fc = fc.replace('     s=BEST;\n     if(soft){', '     s=BEST;syncCurJ(s);\n     if(soft){', 1)
fc = fc.replace('  if(validOrder(p)&&fullCost(p)<=B)s.init(p);\n  else s=BEST;',
                '  if(validOrder(p)&&fullCost(p)<=B)s.init(p);\n  else s=BEST;\n  syncCurJ(s);', 1)
fc = fc.replace('   applyMove(s,m);\n  }\n\n  accepted++;', '   applyMove(s,m);if(shortlist)syncCurJ(s);\n  }\n\n  accepted++;', 1)

# 4. Packed data0 rebuild + curT hoisting
fc = fc.replace(''' void rebuild(int a,int c){
  for(int k=a;k<=c;k++){
   pos[p[k]]=k;
   PO[k+1]=PO[k]+O[p[k]];
   PP[k+1]=PP[k]+PIN[p[k]];
  }
 }''', ''' void rebuild(int a,int c){
  ll o=PO[a],r=PP[a];
  for(int k=a;k<=c;k++){
   int v=p[k];auto&z=data0[v];pos[v]=k;
   PO[k+1]=o+=z.o;
   PP[k+1]=r+=z.p;
  }
 }''', 1)
fc = fc.replace('static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){',
                'static inline bool fan(const State&s,RNG&r,Move&m,double th,double price,double slack,double&carry){', 1)
fc = fc.replace('double th=1/invT,best=0;', 'double best=0;', 1)
fc = fc.replace('double invT=1.0/T0,adj=0.0;', 'double curT=T0,invT=1.0/T0,adj=0.0;\n extension=recovery*curT;', 1)
fc = fc.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n  }\n  extension=recovery/invT;',
                '   curT=T0*pow(Tend/T0,frac)*exp(adj);invT=1.0/curT;\n   extension=recovery*curT;\n  }', 1)
fc = fc.replace('if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;',
                'if(!fan(s,rng,m,curT,price,pressure*min(10,win.total),carry))continue;', 1)
fc = fc.replace('double coin=carry>=0?carry:coins[rng.next()&4095]/invT;',
                'double coin=carry>=0?carry:coins[rng.next()&4095]*curT;', 1)
fc = fc.replace('if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]/invT)<=0)continue;',
                'if(d<0&&d+(carry>=0?carry:coins[rng.next()&4095]*curT)<=0)continue;', 1)

open('research/experiments/v39_fresh/fast_core2.cpp', 'w').write(fc)

def make_test(src_code, out_cpp, fixed=0):
    s = src_code
    if fixed:
        s = s.replace('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;',
                      f'   if(iters>={fixed})break;\n   double frac=min(1.0,double(iters)/{fixed}.0);fraction=frac;', 1)
    s = s.replace(' closeWindows();\n offerBest(s);\n BADN=0;',
                  ' fprintf(stderr, "IT=%ld ACC=%ld F=%.8f\\n", iters, accepted, BEST_F);\n closeWindows();\n offerBest(s);\n BADN=0;', 1)
    open(out_cpp, 'w').write(s)

make_test(src, 'research/experiments/v39_fresh/fc2_v38_fix.cpp', fixed=1000000)
make_test(fc,  'research/experiments/v39_fresh/fc2_new_fix.cpp', fixed=1000000)
make_test(src, 'research/experiments/v39_fresh/fc2_v38_tl.cpp', fixed=0)
make_test(fc,  'research/experiments/v39_fresh/fc2_new_tl.cpp', fixed=0)

for nm in ['fc2_v38_fix', 'fc2_new_fix', 'fc2_v38_tl', 'fc2_new_tl']:
    subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', f'research/experiments/v39_fresh/{nm}.cpp', '-o', f'research/experiments/v39_fresh/{nm}'], check=True)

for fn in ['p03_s00_N497', 'p10_s00_N497', 'p15_s00_N493', 'p23_s00_N497']:
    p = f'bin/cf_local/cases/v39_dev1/{fn}.in'
    print(f'=== {fn} ===')
    for mode in ['fix', 'tl']:
        for tag in ['v38', 'new']:
            t0 = time.time()
            r = subprocess.run([f'research/experiments/v39_fresh/fc2_{tag}_{mode}'], stdin=open(p,'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, env={'ROUTE_TL':'1.5'})
            print(f'  {mode} {tag}: {r.stderr.strip()} ({time.time()-t0:.3f}s)')

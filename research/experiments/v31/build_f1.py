from pathlib import Path

s = Path('research/sources/former_names/solver_v27.cpp').read_text()

# 1. Add flat static arrays & CSR globals
s = s.replace(
    'static int N;',
    'static int N,M_ARCS=0;\nstatic int sOff[505],pOff[505],LOA[505],HIA[505];\nstatic vector<int>sAdj,pAdj;\nstatic ll OA[505],PINA[505];',
    1
)
s = s.replace('int M=(int)readInt();', 'int M=(int)readInt();M_ARCS=M;', 1)

# Populate CSR & flat arrays right after propagateWindows()
old_pw = ' propagateWindows();'
new_pw = ''' propagateWindows();
 for(int i=0;i<N;i++){OA[i]=O[i];PINA[i]=PIN[i];LOA[i]=lo[i];HIA[i]=hi[i];}
 sOff[0]=pOff[0]=0;
 for(int i=0;i<N;i++){
  sOff[i+1]=sOff[i]+(int)succ[i].size();
  for(int v:succ[i])sAdj.push_back(v);
  pOff[i+1]=pOff[i]+(int)pred[i].size();
  for(int u:pred[i])pAdj.push_back(u);
 }'''
assert old_pw in s
s = s.replace(old_pw, new_pw, 1)

# 2. Faster State::rebuild using flat OA/PINA & restrict pointers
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
assert old_reb in s
s = s.replace(old_reb, new_reb, 1)

# 3. Shorter-block scratch buffer in applyBlock (v27b speedup)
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
assert old_ab in s
s = s.replace(old_ab, new_ab, 1)

# 4. CSR + M_ARCS==0 in precedenceBlock, precedenceSwap, fourPrec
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
   for(int e=e0;e<e1;e++){int q=ps[adj[e]];if(q>=b&&q<=c)return false;}
  }
 }else{
  const int*__restrict adj=pAdj.data();
  for(int k=b;k<=c;k++){
   int u=pp[k],e0=pOff[u],e1=pOff[u+1];
   for(int e=e0;e<e1;e++){int q=ps[adj[e]];if(q>=a&&q<b)return false;}
  }
 }
 return true;
}'''
assert old_pb in s
s = s.replace(old_pb, new_pb, 1)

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
assert old_fp in s
s = s.replace(old_fp, new_fp, 1)

# 5. WindowPenalty v27b speedups + flat LOA/HIA
s = s.replace('static constexpr int forbidden=1000000;\n int total=0',
              'static constexpr int forbidden=1000000;\n bool freeAll=false;\n int total=0', 1)
s = s.replace('return max({\n   0,lo[v]-k,k-hi[v]\n  }\n  );',
              'return max(0,max(LOA[v]-k,k-HIA[v]));', 1)
s = s.replace('LOK[k]=lo[v];\n  HIK[k]=hi[v];', 'LOK[k]=LOA[v];\n  HIK[k]=HIA[v];', 1)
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
              '  win.init(s);\n  win.freeAll=true;\n  for(int u=0;u<N;u++)if(LOA[u]||HIA[u]!=N-1)win.freeAll=false;\n }', 1)
s = s.replace('if((iters&65535)==0)win.adjust(s);',
              'if(!win.freeAll&&(iters&65535)==0)win.adjust(s);', 1)

# 6. Packed junction reads in chainStep + early budget skip before w.delta()
s = s.replace('double z=sv(x,y)*s.invQG-.002*rv(x,y);',
              'uint32_t e=junction[x][y];\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);', 1)
s = s.replace('return q-sv(x,y)*s.invQG+.002*rv(x,y);',
              'uint32_t e=junction[x][y];\n     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);', 1)
s = s.replace('   h.dC=(s.PO[D]-s.PO[C])*(s.PP[C]-s.PP[L])-(s.PP[D]-s.PP[C])*(s.PO[C]-s.PO[L]);',
              '   h.dC=(s.PO[D]-s.PO[C])*(s.PP[C]-s.PP[L])-(s.PP[D]-s.PP[C])*(s.PO[C]-s.PO[L]);\n   if(s.cost+h.dC>B)continue;', 1)

# 7. Use junction in heatBath (unify L2 working set)
s = s.replace('auto value=[&](int i,int j){uint32_t z=sr(i,j);return int(z&131071)*s.invQG*.001-int(z>>17)*2.e-6;};',
              'auto value=[&](int i,int j){if(i<0||j<0)return 0.0;uint32_t z=junction[i][j];return int(z&524287)*s.invQG*.001-int(z>>19)*2.e-6;};', 1)

Path('research/experiments/v31/v31_f1.cpp').write_text(s)
print("Built v31_f1.cpp")

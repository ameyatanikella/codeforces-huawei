from pathlib import Path

h4 = Path('research/experiments/v31/v31_h4.cpp').read_text()

# Upgrade reinsertK seed selection to use true opportunity regret (res[prev]+bid[x]-arc + res[x]+bid[next]-arc)
def upgrade_reinsert(s):
    old_rk = '''  double sc=arc(s.at(k-1),s.p[k])+arc(s.p[k],s.at(k+1));
  if(sc<worstScore)worstScore=sc,seedPos=k;'''
    new_rk = '''  int a0=s.at(k-1),a1=s.p[k],a2=s.at(k+1);
  double sc=arc(a0,a1)+arc(a1,a2)-(a0>=0?res[a0]+bid[a1]:0.0)-(a2>=0?res[a1]+bid[a2]:0.0);
  if(sc<worstScore)worstScore=sc,seedPos=k;'''
    assert old_rk in s
    return s.replace(old_rk, new_rk, 1)

# K3: pure h4_consD + regret-targeted reinsertK (ZERO changes to SA!)
k3 = upgrade_reinsert(h4)
Path('research/experiments/v31/v31_k3.cpp').write_text(k3)

# K1: h1_progD + h4_consD + regret-targeted reinsertK
k1 = k3
old_depth = '     prevDepth=fraction>=origin?layers:0;'
new_depth = '     prevDepth=fraction>=origin?layers:(fraction>=0.48?4:(fraction>=0.32?2:0));'
assert old_depth in k1
k1 = k1.replace(old_depth, new_depth, 1)
old_close = '    if(u>=1.0)closeWindows();'
new_close = '    if(u>=1.0&&!win.freeAll)closeWindows();'
assert old_close in k1
k1 = k1.replace(old_close, new_close, 1)
Path('research/experiments/v31/v31_k1.cpp').write_text(k1)

# K2: K1 + CSR succ/pred + flat OA/PINA + M_ARCS==0 + early budget skip in chainStep
k2 = k1
k2 = k2.replace(
    'static int N;',
    'static int N,M_ARCS=0;\nstatic int sOff[505],pOff[505],LOA[505],HIA[505];\nstatic vector<int>sAdj,pAdj;\nstatic ll OA[505],PINA[505];',
    1
)
k2 = k2.replace('int M=(int)readInt();', 'int M=(int)readInt();M_ARCS=M;', 1)
k2 = k2.replace(
    ' propagateWindows();',
    ''' propagateWindows();
 for(int i=0;i<N;i++){OA[i]=O[i];PINA[i]=PIN[i];LOA[i]=lo[i];HIA[i]=hi[i];}
 sOff[0]=pOff[0]=0;
 for(int i=0;i<N;i++){
  sOff[i+1]=sOff[i]+(int)succ[i].size();
  for(int v:succ[i])sAdj.push_back(v);
  pOff[i+1]=pOff[i]+(int)pred[i].size();
  for(int u:pred[i])pAdj.push_back(u);
 }''', 1
)
k2 = k2.replace(
    ''' void rebuild(int a,int c){
  for(int k=a;k<=c;k++){
   pos[p[k]]=k;
   PO[k+1]=PO[k]+O[p[k]];
   PP[k+1]=PP[k]+PIN[p[k]];
  }
 }''',
    ''' void rebuild(int a,int c){
  int*__restrict pp=p.data(),*__restrict ps=pos.data();
  ll*__restrict po=PO.data(),*__restrict pi=PP.data();
  ll co=po[a],cp=pi[a];
  for(int k=a;k<=c;k++){
   int v=pp[k];ps[v]=k;co+=OA[v];cp+=PINA[v];po[k+1]=co;pi[k+1]=cp;
  }
 }''', 1
)
k2 = k2.replace(
    '''static inline bool precedenceBlock(const State&s,const Move&m){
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
}''',
    '''static inline bool precedenceBlock(const State&s,const Move&m){
 if(!M_ARCS)return true;
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 const int*__restrict pp=s.p.data(),*__restrict ps=s.pos.data();
 if(lenA<=lenB){
  const int*__restrict adj=sAdj.data();
  for(int k=a;k<b;k++){int u=pp[k];for(int e=sOff[u];e<sOff[u+1];e++){int q=ps[adj[e]];if(q>=b&&q<=c)return false;}}
 }else{
  const int*__restrict adj=pAdj.data();
  for(int k=b;k<=c;k++){int u=pp[k];for(int e=pOff[u];e<pOff[u+1];e++){int q=ps[adj[e]];if(q>=a&&q<b)return false;}}
 }
 return true;
}''', 1
)
k2 = k2.replace(
    '   h.dC=(s.PO[D]-s.PO[C])*(s.PP[C]-s.PP[L])-(s.PP[D]-s.PP[C])*(s.PO[C]-s.PO[L]);',
    '   h.dC=(s.PO[D]-s.PO[C])*(s.PP[C]-s.PP[L])-(s.PP[D]-s.PP[C])*(s.PO[C]-s.PO[L]);\n   if(s.cost+h.dC>B)continue;', 1
)
Path('research/experiments/v31/v31_k2.cpp').write_text(k2)
print("Built v31_k1, k2, k3")

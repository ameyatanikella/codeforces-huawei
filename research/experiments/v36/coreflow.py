exec(open('reach.py').read())
rep('envs("PAST","-.74")','envs("PAST","2.7")')
def fuse():
 # One rebuild of all arrays for applied rotations, including inverse rotations.
 global s
 old=s.split('static inline void applyBlock(State&s,const Move&m){',1)[1].split(' s.rebuild(m.a,m.c);',1)[0]
 add('static long long cc=0,ci=0,hit=0;', '''static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){
 if(w.freeAll){applyMove(s,m);return;}
'''+old+'''
 int was=w.total;
 w.total+=diff;
 ll o=s.PO[m.a],r=s.PP[m.a];
 for(int k=m.a;k<=m.c;k++){
  int v=s.p[k];s.pos[v]=k;
  s.PO[k+1]=o+=O[v];
  s.PP[k+1]=r+=PIN[v];
  int l=w.LOK[k]=lo[v]-k,h=w.HIK[k]=k-hi[v],b=w.weight[k]=w.multiplier[v];
  w.D[k]=b*max(0,max(l,h));
 }
 if(w.total){
  if(!was)fill(w.prefix+1,w.prefix+m.a+1,0);
  int start=w.prefix[m.a];
  for(int k=m.a;k<=m.c;k++)w.prefix[k+1]=start+=w.D[k];
  if(!was)fill(w.prefix+m.c+2,w.prefix+N+1,start);
  else if(diff)for(int k=m.c+2;k<=N;k++)w.prefix[k]+=diff;
 }
 s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
}''')
 for k,v in [('m','v'),('inv','-v'),('h','p')]:
  rep(f'applyMove(s,{k});w.update(s,{k},{v});',f'turn(s,w,{k},{v});')
 rep('   applyMove(s,m);\n   win.update(s,m,diff);','   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}')
def info():
 add('static vector<int>topo;', '''struct Data{int o,p;int16_t e,l;};
static Data data0[505];''')
 rep(' propagateWindows();',''' propagateWindows();
 for(int i=0;i<N;i++)data0[i]={int(O[i]),int(PIN[i]),int16_t(lo[i]),int16_t(hi[i])};''')
 rep('  int v=s.p[k];s.pos[v]=k;', '  int v=s.p[k];auto&z=data0[v];s.pos[v]=k;')
 rep('  s.PO[k+1]=o+=O[v];','  s.PO[k+1]=o+=z.o;')
 rep('  s.PP[k+1]=r+=PIN[v];','  s.PP[k+1]=r+=z.p;')
 rep('  int l=w.LOK[k]=lo[v]-k,h=w.HIK[k]=k-hi[v],','  int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,')
def common():
 # Split the two placements to expose independent work to the compiler.
 rep('  int z0=0,len=1;', '''  int z0=0,len=1;
  int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];''')
 rep('   int xi=s.p[i-1],yi=i==N?N:s.p[i],xj=j?s.p[j-1]:N,yj=s.p[j];','''   int xi=i==g?a0:s.p[i-1],yi=i==g?b0:i==N?N:s.p[i],xj=j==g?a0:j?s.p[j-1]:N,yj=j==g?b0:s.p[j];''')
 rep('   uint32_t one=junction[xi][yj],two=junction[xi][yi]+junction[xj][yj];', '   uint32_t one=junction[xi][yj],two=old+(i==g?junction[xj][yj]:junction[xi][yi]);')
 rep('   for(int side=0;side<2;side++){','''   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);
   for(int side=0;side<2;side++){''')
 rep('    int k;\n    if(i>j)k=side?min(b-1,a+gap):max(a+1,b-gap);\n    else k=side?min(N,b+gap):max(0,a-gap);','    int k=side?k1:k0;')
def shortprec():
 global s
 # Small contiguous lists of endpoints instead of vector-of-vector headers on the hot path.
 add('static inline bool precedenceBlock', '''static int pr[505],su[505],prevJobs[125005],nextJobs[125005];''')
 rep(' propagateWindows();',''' propagateWindows();
 for(int i=0;i<N;i++){
  pr[i+1]=pr[i]+pred[i].size();su[i+1]=su[i]+succ[i].size();
  copy(pred[i].begin(),pred[i].end(),prevJobs+pr[i]);
  copy(succ[i].begin(),succ[i].end(),nextJobs+su[i]);
 }''')
 cut(' if(lenA<=lenB){\n  for(int k=a;k<b;k++)for(int y:succ[s.p[k]]){',' return true;\n}', ''' if(!su[N])return true;
 if(lenA<=lenB){
  for(int k=a;k<b;k++){int v=s.p[k];
   for(int i=su[v];i<su[v+1];i++)if(unsigned(s.pos[nextJobs[i]]-b)<unsigned(lenB))return false;
  }
 }else{
  for(int k=b;k<=c;k++){int v=s.p[k];
   for(int i=pr[v];i<pr[v+1];i++)if(unsigned(s.pos[prevJobs[i]]-a)<unsigned(lenA))return false;
  }
 }
''')
def eager():
 rep('   int d=w.before(h);','   if(rem+pressure*w.total<=bound)continue;\n   int d=w.before(h);')
 rep('   int p=w.delta(s,h,d,no);','   auto cut=[&](int diff){return rem<=bound+pressure*diff;};\n   int p=w.delta(s,h,d,cut);')

from common import *
def softarc(parent=None):
 z=base() if parent is None else parent
 def sub(a,b,ct=1):
  nonlocal z
  assert z.count(a)==ct,(a,z.count(a))
  z=z.replace(a,b)
 sub(' ll dC=0;\n}', ' ll dC=0;int inversion=0;\n}')
 sub('static inline bool feasibleBlock(',source('deferral')+'static inline bool feasibleBlock(')
 sub('static void offerBest(const State&s){\n if(s.cost>B)return;', 'static void offerBest(const State&s){\n if(s.cost>B)return;')
 sub(' if(f>BEST_F){\n  BEST_F=f;', ' if(f>BEST_F){\n  if(debt.live&&!validOrder(s.p))return;\n  BEST_F=f;')
 sub('static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){','static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){\n debt.record(m.inversion);')
 sub('turn(s,w,m,v);room-=v*pressure;','turn(s,w,m,v);room-=v*pressure;debt.audit(s);')
 sub('   if(gain>0){\n    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;', '''   if(debt.soft||debt.live){
    h.inversion=debt.change(s,h);
    if(h.inversion>100)continue;
    val-=h.inversion*debt.rate;
    gain-=h.inversion*debt.rate;
    if(gain<=bound)continue;
   }
   if(!depth&&(debt.plan&1024)&&debt.live+h.inversion)continue;
   if(gain>0&&(!(debt.plan&1024)||debt.live+h.inversion==0)){
    if(tide.avoid(s,h,gain)||(!(debt.soft||debt.live)&&!precedenceBlock(s,h)))continue;''')
 sub('    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;', '    if(gain<=(branch?second:best)||(!(debt.soft||debt.live)&&!precedenceBlock(s,h)))continue;')
 sub(' turn(s,w,inv,-v);cell=', ' inv.inversion=-m.inversion;turn(s,w,inv,-v);debt.audit(s);cell=')
 sub(' if(soft){\n  fill_n(win.multiplier,N,4);',' debt.setup(atoi(envs("STUDY","0")),arcs,scale);\n if(soft){\n  fill_n(win.multiplier,N,4);')
 sub('  if(!win.total)return;\n  auto p=repairToward(s.p);', '  debt.soft=false;\n  if(!win.total&&!debt.live)return;\n  auto p=repairToward(s.p);')
 sub('  else s=BEST;\n  win.total=0;','  else s=BEST;\n  debt.live=0;win.total=0;')
 sub('   if(soft&&frac>=archStart','''   debt.audit(s);
   if(debt.live)++debt.active;
   debt.update(frac,invT);
   if(!debt.live&&soft&&frac>=archStart''')
 sub('   if(soft&&dual.mode','   if(!debt.live&&soft&&dual.mode')
 sub('    if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total>', '    if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total+debt.live*debt.rate>')
 sub('     s=BEST;\n     if(soft)', '     s=BEST;debt.live=0;\n     if(soft)')
 sub('     if(iters&&!win.total)++feasibleSamples;', '     if(iters&&!win.total&&!debt.live)++feasibleSamples;')
 sub('bump,d+grant>bump,win,pressure)&&precedenceBlock(s,m)){','''bump,d+grant>bump,win,pressure)){
     m.inversion=debt.change(s,m);
     if(m.inversion>100||m.inversion*debt.rate>1.31*scal)return;''')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','     if(chainStep(s,win,m,d+coin-m.inversion*debt.rate,price,pressure,prevDepth)){')
 sub('   if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){','''   if(!m.type)m.inversion=debt.change(s,m);
   if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):m.inversion<=100&&(!(debt.plan&1024)||debt.live+m.inversion==0)&&d+coin>pressure*diff+m.inversion*debt.rate)){''')
 sub('    if(!m.type&&int(rng.s>>50&15)<liftR','    if(!debt.live&&!m.type&&int(rng.s>>50&15)<liftR')
 sub('   else{applyMove(s,m);win.update(s,m,diff);}', '   else{applyMove(s,m);win.update(s,m,diff);if(debt.live)debt.live=debt.full(s);}')
 sub('   tide.record(s);\n  }\n  else{','   debt.audit(s);tide.record(s);\n  }\n  else{')
 sub('purse.reset();closeWindows();',r'''debt.audit(s);
 fprintf(stderr,"deferrals %ld %ld %lld %lld %lld %lld %d %lld\n",iters,accepted,debt.calls,debt.entered,debt.fixed,debt.active,debt.peak,debt.checks);
 purse.reset();closeWindows();debt.audit(s);''')
 return z
def tally(tag,n):
 for x in sorted(next(iter(read([tag]).values()))):
  if not x.startswith(n+':'):continue
  a=[list(map(float,next(line for line in q.read_text().splitlines()if line.startswith('deferrals ')).split()[1:]))for q in (g/tag).glob('*_'+x+'.log')]
  v=list(map(st.mean,zip(*a)))
  print(x,'iters %.2fM dirty %.1f%% starts %d %d max %d checks %d'%(v[0]/1e6,25600*v[5]/v[0],v[3],v[4],max(s[6]for s in a),sum(s[-1]for s in a)),flush=True)
if __name__=='__main__':
 n='lkdeb'
 write(n,softarc());cc(n)
 for a in range(4):
  x=sp.run([g/n],input=(g/'three/p02_s01_N405.in').read_bytes(),env=dict(os.environ,STUDY='66560',ROUTE_TL='.82',ROUTE_RNG='12335'),stdout=sp.PIPE,check=True)
  print('rechecked terminal branch',a,flush=True)
 trial('lkdebproof','three',1,[n+':'+str(65536+v)for v in [1,8,9,68,272,1024]],.82,12335,[2,4,5,7,9,10,13,14,18,20,23,25])
 tally('lkdebproof',n)
 modes=[0,1,2,4,8,16,32,64,128,256,512,513,1024,1025,1040]
 trial('lkdefer_a','six',1,[n+':'+str(v)for v in modes]+['judge403035776','pathlk07'],2.66,232541, [v for v in range(1,26)if v%5!=1])
 tally('lkdefer_a',n);report(['lkdefer_a'])

from workshop import *
modes=[0,1,2,4,8,9,10,12,16,18,32,34,64,128,256,258,260,512,514,516,1024,1026,1028]
modes.remove(9) # bit 1 simply enables the default
audit={
 'DIAG':'''long long samples=0,open=0,owed=0,screen=0,checked=0,projected=0,healed=0,closed=0,changed=0;
 int most=0;''',
 'CHECK_GRADE':'''++screen;
  if((mode&32768)&&!(screen%431)){
   State trial=s;applyMove(trial,m);
   if(count(trial)!=bad+add||bad!=count(s)){fprintf(stderr,"Leash crossing %d %d %d\\n",bad,add,count(trial));abort();}
   ++checked;
  }''',
 'CLOSE':'++closed;',
 'SAMPLE':'''++samples;open+=bad>0;owed+=bad;most=max(most,bad);
  if((mode&32768)&&bad!=count(s)){fprintf(stderr,"Leash state %d %d\\n",bad,count(s));abort();}''',
 'HEAL':'++healed;',
 'CHECK_PROJECT':'''++projected;
  if(mode&32768){
   int p[505];for(int j=0;j<N;j++)p[dst[j]]=j;
   if(t!=N)abort();
   for(int i=0;i<N;i++)for(int v:succ[i])if(p[i]>=p[v])abort();
  }'''
}
def make(z,m=None):
 live=m is None
 def sub(a,t,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,t)
 body=(d/'leash.inc').read_text()
 body=body.replace('CONF','int mode=0;'if live else'static constexpr int mode='+str(m)+';')
 for a,v in audit.items():assert body.count(a)==1;body=body.replace(a,v if live else'')
 sub('int type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;\n ll dC=0;','int type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;\n ll dC=0;int dv=0;')
 sub('static void offerBest(const State&s){','static bool clearOrder(const State&s);\nstatic void offerBest(const State&s){')
 sub(' if(f>BEST_F){\n  BEST_F=f;', ' if(f>BEST_F&&clearOrder(s)){\n  BEST_F=f;')
 sub('static double rent;',body+'''
static bool clearOrder(const State&s){
 return (!leash.mode||((&s!=leash.walk||!leash.bad)&&validOrder(s.p)));
}
static double rent;''')
 sub('static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){','''static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){
 leash.bad+=m.dv;'''+('leash.changed+=m.dv!=0;'if live else''))
 sub('inv.dEi=-m.dEi;\n turn(s,w,inv,-v);','inv.dEi=-m.dEi;inv.dv=-m.dv;\n turn(s,w,inv,-v);')
 sub('   double gain=val-pressure*p;\n   if(gain<=bound)continue;','''   double gain=val-pressure*p;
   if(gain<=bound)continue;
   if(leash.active){
    if(!leash.grade(s,h))continue;
    val-=leash.price*h.dv;gain=val-pressure*p;
    if(gain<=bound)continue;
   }''')
 sub('||!precedenceBlock(s,h))continue;', '||(!leash.active&&!precedenceBlock(s,h)))continue;',2)
 sub('  copy_n(s.p.data(),N,p[n++]);','  leash.project(s,p[n++]);')
 sub('  w.update(s,m,ans.diff);','  w.update(s,m,ans.diff);leash.sync(s);')
 sub(' auto closeWindows=[&](){\n  soft=false;', ' auto closeWindows=[&](){\n  if(leash.active)leash.set(s,win,1.,scal);\n  soft=false;')
 sub('     s=BEST;\n     if(soft){','     s=BEST;leash.bad=0;\n     if(soft){')
 sub('   if(soft&&frac>=adjustAt){','''   if(soft&&!(iters&8191))leash.set(s,win,fraction,scal);
   if(soft&&frac>=adjustAt){''')
 sub('   if(shortlist&&iters%GRate==0){'.lstrip(),'if(shortlist&&iters%GRate==0){')
 sub('  if(shortlist&&iters%GRate==0){','''  bool heal=leash.bad&&((iters&((leash.mode&512)?15:(leash.mode&1024)?255:63))==3)&&leash.heal(s,m,rng);
  if(heal){}
  else if(shortlist&&iters%GRate==0){''')
 sub('   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', '''   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;
   bool graded=leash.active&&!m.type&&(heal||d+coin+pressure*old>0.);
   if(graded){
    if(!leash.grade(s,m))continue;
    d-=m.dv*leash.price;
   }''')
 sub('win,pressure)&&precedenceBlock(s,m)){','''win,pressure)&&(leash.active?(graded||leash.grade(s,m)):precedenceBlock(s,m))){''')
 sub('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth))','if(chainStep(s,win,m,d+coin-(graded?0.:m.dv*leash.price),price,pressure,prevDepth))')
 sub('m.type?precedenceSwap(s,m):precedenceBlock(s,m))){','m.type?precedenceSwap(s,m):(graded||precedenceBlock(s,m)))){')
 sub('     accepted++;if(!win.total)offerBest(s);','     leash.sync(s);accepted++;if(!win.total)offerBest(s);')
 sub('else{applyMove(s,m);win.update(s,m,diff);}', 'else{applyMove(s,m);win.update(s,m,diff);leash.sync(s);}')
 if live:
  sub(' T_START=chrono::steady_clock::now();',' T_START=chrono::steady_clock::now();leash.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''purse.reset();closeWindows();
 if(leash.bad||leash.active||((leash.mode&32768)&&leash.count(s)))abort();
 fprintf(stderr,"leash %lld %lld %lld %lld %lld %lld %lld %lld %lld %d %ld %ld\\n",
 leash.samples,leash.open,leash.owed,leash.screen,leash.checked,leash.projected,leash.healed,leash.closed,leash.changed,leash.most,iters,accepted);''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':save('leash',safe(make(dunlin())))

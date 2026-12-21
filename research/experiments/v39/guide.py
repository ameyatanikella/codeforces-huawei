"""Inject a separate iterated guided local search after v38's main anneal."""
def apply(rep,d,opt):
    dynamic='EXP' in opt
    def get(k,v):
        if dynamic:return ('atoi' if type(v)==int else 'atof')+'(envs("G_'+k.upper()+'","'+str(v)+'"))'
        return str(opt.get(k,v))
    param=''.join(('int' if type(v)==int else 'double')+' '+k+'='+get(k,v)+';\n ' for k,v in
        dict(period=32768,tax=300,span=64,count=8,focus=9,hot=.04,cold=.006,bar=.04,shake=.24).items())
    rep('static State BEST;', '''// Temporary extra risk on selected links, in thousandths.
struct Toll{
 int u,v,amount;
};
static vector<Toll> tolls;
static State BEST;''')
    rep(' double f=s.F();\n if(f>BEST_F){',''' // The incumbent is always stored with the real risk.
 ll refund=0;
 for(auto e:tolls)if(s.pos[e.v]==s.pos[e.u]+1)refund+=e.amount;
 double f=s.F()+refund*2.e-6;
 if(f>BEST_F){''')
    rep('  BEST=s;\n','''  BEST=s;
  BEST.Ei-=refund;
  BEST.syncGE();
''')
    rep('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',
    '''// All move generators see the same temporary objective. The largest
// packed sum contains three risks of at most 1000 + 1500 each.
struct Excursion{
 '''+param+'''
 long cycle=-1;
 int left=0,length=0;
 static void shift(State&s,Toll e,int sign){
  int u=e.u,v=e.v;
  unsigned h=unsigned(e.amount*sign);
  SR[u*N+v]+=h<<17;
  junction[u][v]+=h<<19;
  if(s.pos[v]==s.pos[u]+1)s.Ei+=sign*e.amount;
 }
 static void clear(State&s){
  for(auto e:tolls)shift(s,e,-1);
  tolls.clear();
  s.syncGE();
 }
 void tick(State&s,WindowPenalty&w,RNG&r,long it,double&invT,double&pressure){
  if(cycle<0||it-cycle>=period){
   clear(s);
   s=BEST;
   w.init(s);w.total=0;
   cycle=it;
   // Pick a random region. Raise the cost of a sample of its less
   // competitive links, allowing local rearrangements to become attractive.
   length=min(span,N-1);left=r.range(N-length);
   pair<double,int> a[505];
   for(int i=0;i<length;i++){
    int k=left+i,u=s.p[k],v=s.p[k+1];
    double loss=res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v);
    a[i]={loss+scal*.38*shock[r.next()&65535],k};
   }
   int n=min(count,length);
   partial_sort(a,a+n,a+length,greater<pair<double,int>>());
   for(int j=0;j<n;j++){
    int i=a[j].second;
    Toll e{s.p[i],s.p[i+1],tax};
    tolls.push_back(e);shift(s,e,1);
   }
   s.syncGE();
   refreshBad(s);
  }
  double f=double(it-cycle)/period;
  if(f>=shake&&!tolls.empty()){
   clear(s);
   if(!w.total)offerBest(s);
  }
  if(it==cycle||!(it&8191)){
   na=length+1;
   copy_n(s.p.begin()+left,na,active);
   activeP=focus;
  }
  invT=1./(scal*(cold+(hot-cold)*(1.-f)*(1.-f)));
  pressure=scal*bar*(.5+8*f*f);
 }
};
static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0,double limit=0){''')
    rep(' double nextMerge=.625;', ' Excursion ex;\n bool guide=false;\n double nextMerge=.625;')
    rep('   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;', '''   if(t>deadline){
    if(t>limit||!shortlist||BEST.p.empty())break;
    guide=soft=true;
   }
   double frac=(t-start)*invDur;fraction=frac;''')
    rep('   if(soft&&dual.mode', '''   if(guide){
    fraction=.96;price=1;
    if(!(iters&8191))updateCoalitions(s,rng);
    ex.tick(s,win,rng,iters,invT,pressure);
    int u=int((iters>>8)%N);
    rerank(s,u);pairCuts(s,u);fillQ(u,shortlist);
    if(!(iters&2047)&&dual.drive(s,win,pivotRng,invT,price,pressure))++accepted;
   }else{
   if(soft&&dual.mode''')
    rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n   }')
    rep(' closeWindows();\n offerBest(s);',' if(guide)ex.clear(s);\n closeWindows();\n offerBest(s);')
    # When no soft walk is possible at entry, its multipliers are uninitialized.
    rep(' bool guide=false;', ' bool guide=false;\n if(!soft)limit=0;')
    cut=get('cut',.82);end=get('end',.945)
    rep('   double cutoff=.82;', '   double cutoff='+cut+';')
    rep('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','   anneal(cur,rng,TL*(N<50?.962:cutoff),.7,0,TL*'+end+');')
    if 'fromorder' in opt:
        rep('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7,0,TL*'+end+');','''   if(getenv("ORDER")){
    FILE* fp=fopen(getenv("ORDER"),"r");
    if(!fp)return 2;
    vector<int> a(N);
    for(int&x:a){if(fscanf(fp,"%d",&x)!=1)return 3;--x;}
    fclose(fp);
    if(!validOrder(a)||fullCost(a)>B)return 4;
    cur.init(a);
    BEST=cur;BEST_F=cur.F();
    double stop=elapsed()+cutoff;
    if(N>=50){
     anneal(cur,rng,0.,.7,0,atoi(envs("G_BAND","0"))?0.:stop);
     cur=BEST;
     static Band b;
     b.apply(cur,rng,stop);
    }
   }else anneal(cur,rng,TL*(N<50?.962:cutoff),.7,0,TL*'''+end+');')
        rep('   if(N>=50&&!BEST.p.empty()){','   if(!getenv("ORDER")&&N>=50&&!BEST.p.empty()){')
        rep('  polish(s,TL*0.994);','  if(!getenv("ORDER"))polish(s,TL*0.994);')
        rep('  if(!BEST.p.empty()&&elapsed()<TL){','  if(!getenv("ORDER")&&!BEST.p.empty()&&elapsed()<TL){')


"""Standalone searches. Share input, immutable matrices and initial construction only."""
exec(open('v37base.py').read())
exec(open('observe37.py').read())
add('static void anneal(State&s,RNG&rng,double deadline','static bool usePivot=true;')
rep('if(soft&&dual.mode&&frac>=dual.start','if(soft&&usePivot&&dual.mode&&frac>=dual.start')
a=s.index('  {\n   double cutoff=0.788;')
b=s.index('\n }\n const vector<int>&out=',a)
part=s[a:b]
start=part.index('   anneal(')
body=part[start:]
body=body.replace('TL*(N<50?.962:cutoff)','end-(N<50?.038:1.-cutoff)*duration').replace('TL*.945','end-.055*duration').replace('TL*0.05','duration*.05').replace('TL*.98','end-duration*.02').replace('TL*0.994','end-duration*.006').replace('elapsed()<TL','elapsed()<end').replace('polish(s,TL);','polish(s,end);')
assert 'TL' not in body
head=r'''  const int count=atoi(envs("TRYCOUNT","2")),mode=atoi(envs("TRYMODE","1"));
  const double share=atof(envs("TRYSHARE","0"));
  const int g=N>=50&&!BEST.p.empty()?count:1;
  State starter=cur,bestRun=BEST;
  auto pref=PREF;
  double base=BEST_F,high=base,first=elapsed(),u[505],v[505];
  copy_n(res,N,u);copy_n(bid,N,v);
  long long sumit=0,sumok=0;
  double spent=0;
  for(int it=0;it<g;it++){
   double start=it?elapsed():first;
   if(it&&start>=TL)break;
   // The final pass gets all remaining time. Charge setup once.
   double end=it+1==g?TL:start+(TL-start)*((!it&&share>0)?share:1./(g-it));
   double duration=g==1?TL:end-start;
   if(it){
    cur=starter;BEST=starter;BEST_F=base;
    PREF=pref;copy_n(u,N,res);copy_n(v,N,bid);
    net.n=0;net.next=net.start;
    memory0=Survival{};flow=Flow{};
    memset(dead,0,sizeof dead);memset(trust,0,sizeof trust);
    GAP=6;BADN=na=0;
   }
   usePivot=mode==0||(mode==1&&!(it%2))||(mode==2&&it%2);
   {
   double cutoff=0.788;
'''
tail=r'''
   if(!BEST.p.empty()){
    double value=scoreF(BEST.p);
    if(!validOrder(BEST.p)||fullCost(BEST.p)>B||fabs(value-BEST_F)>1.e-8)abort();
    if(value>high)bestRun=BEST,high=value;
    string line;
    for(int x:BEST.p)line+=" "+to_string(x+1);
    fprintf(stderr,"ENTRY %d %d %.8f %.8f %.10f %lld%s\n",it,int(usePivot),start,elapsed(),100*exp(value)/U,cc,line.c_str());
   }
  }
  if(!bestRun.p.empty())BEST=bestRun,BEST_F=high;
  if(N>=50)fprintf(stderr,"LOOP %lld %lld %lld %lld %lld %.5f\n",sumit,sumok,ci,cc,hit,spent);'''
s=s[:a]+head+body+tail+s[b:]
add('static bool usePivot=true;', 'static long long tried0,ok0;static double work0;')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ' tried0=iters;ok0=accepted;work0=elapsed()-start;')
add('   if(!BEST.p.empty()){\n    double value=scoreF(BEST.p);','   sumit+=tried0;sumok+=ok0;spent+=work0;')

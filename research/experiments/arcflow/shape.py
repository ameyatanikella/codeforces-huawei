from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_timeflow.cpp').read_text()
s=s.replace('static State BEST;', '''static bool altered=false;
static vector<uint32_t> original;
static State BEST;''')
s=s.replace('static void offerBest(const State&s){\n if(s.cost>B)return;', 'static void offerBest(const State&s){\n if(s.cost>B||altered)return;')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 double fadeAt=atof(envs("LAST",".55")),mag=atof(envs("MAG",".28")),nextTick=.03;
 if(soft)original=SR;
 auto guidePrice=[&](double factor){
  if(!soft&&!altered)return;
  for(auto &e:model.edges){
   int j=e.a*N+e.b;
   unsigned raw=original[j];
   int risk=int(raw>>17),quality=int(raw&131071);
   int fee=int(factor*model.unit*priorLink[e.a][e.b]*500000.);
   int paid=clamp(risk-fee,0,1000);
   int gain=clamp(quality+int((paid-risk+fee)*.002/s.invQG),0,100000);
   SR[j]=gain+(paid<<17);junction[e.a][e.b]=gain+(paid<<19);
  }
  altered=factor!=0.;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
  if(!altered&&!win.total)offerBest(s);
 };''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&frac>=nextTick){
    guidePrice(mag*max(0.,1-frac/fadeAt));
    nextTick=frac>=fadeAt?2.:min(fadeAt,frac+.045);
   }
   if(soft&&dual.mode''')
s=s.replace('   if(mainPass&&shortlist&&frac>=nextMerge', '   if(!altered&&mainPass&&shortlist&&frac>=nextMerge')
s=s.replace('\n closeWindows();\n offerBest(s);','\n if(altered)guidePrice(0.);\n closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_flowprior.cpp').write_text(s)

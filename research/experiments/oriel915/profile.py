from build import *
z=read('kagu')
z=one(z,'static void anneal(','''struct ClockBucket{
 long long ns=0,calls=0; int accepted=0;
 void add(long long value,int win){ns+=value;++calls;accepted+=win;}
};
static ClockBucket counts[4][14];static int part; static long long direct,stepCount[4];static int category;
struct Trace{
 int slot,win;
 chrono::steady_clock::time_point t;
 Trace(int z,int w):slot(z),win(w),t(chrono::steady_clock::now()){}
 void flush(int q){auto now=chrono::steady_clock::now();counts[part][slot].add((now-t).count(),q);t=now;}
 void set(int q){flush(0);slot=q;}
 int *acc=nullptr;
 ~Trace(){flush(category);}
};
static void anneal(''')
z=one(z,' for(;;iters++){',''' for(;;iters++){
  category=0;
  Trace trace(0,accepted);
  stepCount[part]++;
''')
z=one(z,'   layers=frac<','   part=min(3,int(frac*4));layers=frac<')
for k,v in [('    purse.reset();mirror','    trace.set(1);purse.reset();mirror'),('    nextMerge+=','    trace.set(2);nextMerge+='),('  extension=recovery','  trace.set(3);extension=recovery'),('   if(!heatBath','   trace.set(4);if(!heatBath'),('   if(!((rng.s&7)','   trace.set(5);if(!((rng.s&7)'),('    if(!fan(','    trace.set(6);if(!fan('),('  double d=deltaF(s,m,1,price);\n  if(soft)', '  trace.set(7);double d=deltaF(s,m,1,price);\n  if(soft)'),('    if(m.type||fraction','    trace.set(8);if(m.type||fraction'),('     if(chainStep(s,win','     trace.set(9);if(chainStep(s,win'),('      tide.record(s);++accepted','      category=1;tide.record(s);++accepted'),('   int diff=win.delta','   trace.set(10);int diff=win.delta'),('   if(!m.type){turn','   trace.set(11);if(!m.type){turn'),('  accepted++;\n  if(!win.total','  category=1;accepted++;\n  if(!win.total')]:
 z=one(z,k,v)
z=one(z,'purse.reset();closeWindows();','''purse.reset();closeWindows();
 for(int i=0;i<4;i++){
  fprintf(stderr,"P %d %lld",i,stepCount[i]);
  for(int j=0;j<12;j++){auto &z=counts[i][j];fprintf(stderr," %lld %lld %d",z.calls,z.ns,z.accepted);}
  fprintf(stderr,"\\n");
 }
 fprintf(stderr,"anneal %.7f %.9f\\n",elapsed(),BEST_F);''')
z=one(z,'   anneal(cur,rng,TL*','   fprintf(stderr,"seed %.7f %.9f\\n",elapsed(),BEST_F);anneal(cur,rng,TL*')
z=one(z,'    buildNetEdges();','    fprintf(stderr,"net %.7f %.9f\\n",elapsed(),BEST_F);buildNetEdges();')
z=one(z,'  polish(s,TL*0.994);','  fprintf(stderr,"band %.7f %.9f\\n",elapsed(),BEST_F);polish(s,TL*0.994);')
z=one(z,' string buf;',' fprintf(stderr,"final %.7f %.9f\\n",elapsed(),BEST_F);string buf;')
build('profile',z)

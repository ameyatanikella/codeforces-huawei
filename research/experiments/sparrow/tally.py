from build import *
def tall(z):
 code='''
struct Probe{
 using C=chrono::steady_clock;
 static inline double dt[24],nn[24],ok[24];
 static inline ll counter[24];
 C::time_point t;int i;
 Probe(int k):i(k){if((counter[i]++&31)==0)t=C::now();else i=-1;}
 ~Probe(){if(i>=0){dt[i]+=chrono::duration<double>(C::now()-t).count();nn[i]++;}}
 static void emit(){
 for(int i=0;i<24;i++)if(counter[i])fprintf(stderr,"%d,%lld,%.4f,%.2f,%.0f\\n",i,counter[i],dt[i]*32.,dt[i]*1e9/max(1.,nn[i]),ok[i]);
 }
};
'''
 z=z.replace('struct RNG{',code+'struct RNG{')
 for k,func in enumerate(['quick','fan','propose','heatBath','chainStep','turn','arch','lift','mirror','rerank','pairCuts','updateCoalitions','prepareIncoming','edgePrices','makeCandidates','anneal','polish','exactWindowDP','precedenceBlock']):
  import re
  m=re.search('(?:static (?:inline )?)?(?:bool|void) '+func+r'\([^\n]*?\)\s*\{',z)
  assert m,func
  z=z[:m.end()]+' Probe _profile('+str(k)+');'+z[m.end():]
 z=z.replace('struct WindowPenalty{','struct WindowPenalty{')
 a=z.index('int delta(',z.index('struct WindowPenalty{'));i=z.index('{',a)
 z=z[:i+1]+' Probe _profile(19);'+z[i+1:]
 z=z.replace('  copy_n(s.p.data(),N,p[n]);','  Probe _profile(20);copy_n(s.p.data(),N,p[n]);')
 z=z.replace('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+grant>bump&&precedenceBlock(s,m)){
     Probe _profile(21);''')
 z=z.replace('   if((iters&511)==0){','   if((iters&511)==0){Probe _pair(22);')
 z=z.replace('  extension=recovery/invT;', '  Probe _it(23);extension=recovery/invT;')
 z=z.replace('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){Probe::ok[21]++;')
 z=z.replace('  accepted++;\n  if(!win.total','  accepted++;Probe::ok[23]++;\n  if(!win.total')
 z=z.replace(' fputs(buf.c_str(),stdout);',' Probe::emit();fputs(buf.c_str(),stdout);')
 return z
if __name__=='__main__':(b/'tally.cpp').write_text(tall(s))

from workshop import *
import re
def make(z):
 def sub(a,v):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,v)
 def watch(name,condition='gauge.visible'):
  return ' Gauge::Watch watch_'+name+'(gauge.cell(Gauge::'+name+'),'+condition+');'
 def func(name,field,c='gauge.visible'):
  idx,=[q for q in re.finditer(r'\b'+name+r'\([^();]*\)(?:const)?\{',z)if name!='select'or'raw'in q.group()]
  s=idx.group();sub(s,s+watch(field,c))
 sub('struct RNG{',(d/'hourglass.inc').read_text()+'\nstruct RNG{')
 sub(' propagateWindows();',' propagateWindows();gauge.mode=atoi(envs("MODE","1"));')
 for k,name in [('rotation','fan'),('swap','four'),('sparse','braid'),('regular','propose'),('gate','select'),('first','quick'),('write','turn')]:
  func(name,k)
 for k,name in [('projection','arch'),('prior','mirror'),('bath','heatBath'),('history','solve'),('second','lift'),('roll','rerank')]:
  if name=='solve':
   sub('    net.solve(b,deadline,max(0,net.n-960));','    {'+watch(k,'true')+' net.solve(b,deadline,max(0,net.n-960));}')
  else:func(name,k,'true')
 sub(' for(;;iters++){\n  if((iters&255)==0){',''' for(;;iters++){
  gauge.visible=(((unsigned(iters)*2654435761u)>>25)==1);
  if((iters&255)==0){
'''+watch('period','true'))
 sub('double frac=(t-start)*invDur;fraction=frac;', 'double frac=(t-start)*invDur;fraction=frac;gauge.phase=clamp(int(frac*8.),0,7);')
 sub('  extension=recovery/invT;',watch('whole')+'''
  if(gauge.visible){'''+watch('overhead','true')+'''}
  extension=recovery/invT;''')
 func('chainStep','depth','gauge.visible&&gauge.mode==2')
 sub(' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth)retried=false;gauge.mark(Gauge::depth,depth==prevDepth);')
 sub('    if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure)&&precedenceBlock(s,m)){','''    bool called=filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure);
    gauge.mark(Gauge::gate,called);
    if(called&&precedenceBlock(s,m)){''')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     bool hit;
     {'''+watch('attempt','gauge.visible||gauge.mode==3')+'''
      hit=chainStep(s,win,m,d+coin,price,pressure,prevDepth);
     }
     gauge.mark(Gauge::attempt,hit);
     if(hit){''')
 sub('   if(soft&&dual.mode&&frac>=dual.start', '   {'+watch('screen','true')+'\n   if(soft&&dual.mode&&frac>=dual.start')
 sub('   if(mainPass&&shortlist&&frac>=.08+memory0.seen', '   }\n   if(mainPass&&shortlist&&frac>=.08+memory0.seen')
 sub('   if(!(m.type==2?fourPrec(s,m):','   gauge.mark(Gauge::inspect,m.type==0);\n   if(!(m.type==2?fourPrec(s,m):')
 sub('purse.reset();closeWindows();','''fprintf(stderr,"runtime %ld %ld %.8f %.8f\\n",iters,accepted,elapsed()-start,start);
 gauge.print();purse.reset();closeWindows();''')
 return z
if __name__=='__main__':save('hourglass',safe(make(dunlin())))

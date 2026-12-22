from bridgecheck import attachSplit
from tempered import *
def wide():
 z=temper()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b)
 sub('   auto offer=[&](int y,bool last){','   if(must)c.prepareSplit(hole,part);\n   auto offer=[&](int y,bool last){')
 sub('     c.toggle(hole,y);\n     ++stats.closed;++stats.checks;\n     int ok=c.evaluate();','''     int ok=c.splice(y);
     ++stats.closed;++stats.checks;
     if(ok&&!(mode&16))return;
     c.toggle(hole,y);''')
 sub('   if(!proposed.empty()||pick<0||(must&&quality< -cut))break;','''   if(must&&(mode&8192)&&(!(mode&16384)||partCount==2&&n>=4))
    for(int k=0;k<=N;k++)offer(k,false);
   if(!proposed.empty()||pick<0||(must&&quality< -cut))break;''')
 return z
def widebody():
 z=tempBody()
 a=z.index(' e.mode=mode;');b=z.index(' e.walk(s,r,',a)
 z=z[:a]+''' double after=s.F();
 e.temperature=(mode&1)?.078:0.;
 e.mode=103+(mode&2?8192:0)+(mode&4?16384:0);
 e.schedule=6;e.repair=0;e.kick=.29;
 e.depth=mode&32?71:33;
 e.degree=mode&8?31:mode&16?6:12;
 e.margin=.46;
'''+z[b:]
 return z
if __name__=='__main__':
 n='lkwide';write(n,attachSplit(harness(wide()+widebody(),'checkExchange()')));cc(n)
 run(n,'wideA',[0,1,2,3,7,8,9,10,11,13,17,35],.45,(24,34),1)
 show('wideA')

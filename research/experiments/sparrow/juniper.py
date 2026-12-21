"""Learn from actual retry states. At this decision the first branch
has returned false. Its state, memo, rotation record and deadline are
those left after backtracking. Compare only genuine alternatives."""
from rowan_safe import *
def sample(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 sub('!journal0.testing;\n if(collect)', '!journal0.testing&&!retried;\n if(collect)')
 sub('!(rng.next()>>40&127);','!(rng.next()>>40&31);')
 sub('''    Rowan::Trace before;
    if(collect)before=rowan.probe(s,w,depth,more,backup,price,pressure);
    bool ok=chainStep(s,w,more,remain,price,pressure,depth-1);
    rowan.check(before,s,w,ok);
    if(ok){''','''    if(chainStep(s,w,more,remain,price,pressure,depth-1)){''')
 sub('    if(chainStep(s,w,backup,credit,price,pressure,depth-1)){', '''    Rowan::Trace retry;
    if(collect)retry=rowan.probe(s,w,depth,more,backup,price,pressure);
    bool ok=chainStep(s,w,backup,credit,price,pressure,depth-1);
    rowan.check(retry,s,w,ok);
    if(ok){''')
 sub('int size=len[depth];if(size<2)return result;', 'int size=len[depth];if(size<3)return result;\n  if(!retried||!backup.b)abort();')
 sub('''   p.group=group;p.choice=same(part.m,more)?2:same(part.m,backup)?1:0;
   p.first=u;''','''   if(u==top)continue;
   p.group=group;p.choice=same(part.m,backup)?2:0;
   p.first=u-(u>top);
   unsigned id=memo.mark(s,part.m);
   auto&cell=memo.saved[id>>16];
   p.x[13]=cell.when&&cell.key==id&&tide.at-cell.when<4800&&part.room<=cell.room+.024*scal;
   p.x[12]=tick-dead[s.p[part.m.a]][s.p[part.m.c]]<timeoutR;
   p.x[3]=best.p.x[36];''')
 sub('  fprintf(stderr,"rowan ', '  fprintf(stderr,"juniper ')
 return z
def trainer():
 z=(d/'rowan_fit.cpp').read_text()
 a=z.index(' void setup(int model)')
 e=z.index(' double predict',a)
 z=z[:a]+''' void setup(int model){
  if(model==0)cols={4,5,6,10,12,13,16,17,28,31,34};
  if(model==1)cols={0,4,5,6,8,10,12,13,16,17,28,31,34,37};
  if(model==2)cols={0,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,26,27,28,29,30,31,32,33,34,35,37};
  if(model==3)cols={0,4,8,13,16,28,36};
 }
'''+z[e:]
 z=z.replace('#include "rowan_second.inc"', '')
 a=z.index(' for(int q=0;q<6;q++){')
 e=z.index('\n}\nint main',a)
 z=z[:a]+z[e:]
 return z
if __name__=='__main__':
 z=sample(safe_run(diagnostic(dunlin())))
 assert z.count('{')==z.count('}')and z.count('rowan.check(')==1
 (b/'juniper.cpp').write_text(z)
 (b/'juniper_fit.cpp').write_text(trainer())

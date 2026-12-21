from reply import *
from osprey import osprey
from goshawk import goshawk
def memo(z,allsteps=True):
 code='''// A rejected continuation can recur when only distant edges have
// changed. Avoid searching it again for a smaller allowance.
// This table affects which changes to try, never their legality or score.
struct Memo{
 struct Cell{unsigned key;int when;float room;} saved[65536];
 unsigned mark(const State&s,const Move&m){
  unsigned x=s.p[m.a]*509+s.p[m.b],y=s.p[m.c]*509+s.p[m.b-1];
  unsigned z=(s.at(m.a-1)+1)*509+s.at(m.c+1)+1;
  return x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du;
 }
} memo;
'''
 z=z.replace('static bool retried;', code+'\nstatic bool retried;')
 z=z.replace(' if(depth==prevDepth)retried=false;', ''' if(depth==prevDepth)retried=false;
 unsigned index=memo.mark(s,m);
 auto&cell=memo.saved[index>>16];
 float budget=room;
 if(cell.key==index&&tide.at-cell.when<4800&&room<=cell.room)return false;''')
 z=z.replace(' turn(s,w,inv,-v);return false;', ' turn(s,w,inv,-v);cell={index,tide.at,budget};return false;')
 if not allsteps:
  z=z.replace(' if(cell.key==index', ' if(depth==prevDepth&&cell.key==index').replace('inv,-v);cell={','inv,-v);if(depth==prevDepth)cell={')
 assert 'tide.at-cell.when' in z and 'cell={index' in z
 return z
def reuse(z):
 z=reply(z)
 a=z.index('struct Reply{');e=z.index('} reply;',a)+len('} reply;')
 raw=z[a:e]
 k=raw.index(' struct Way{')
 c='''struct Reply{
 struct Way{short a,b;int when;};
 struct Ring{Way way[2];};
 Ring mem[505][505];
 struct Trial{short i,j,x,y;};
'''+raw[raw.index(' // Called before applying'):raw.index(' void show(')]+'} reply;'
 c=c.replace('  if(!(mode&256))return;','').replace('  if(!(mode&256))return tc;','').replace('mode&512?1:mode&1024?4:2','2').replace('||((mode&2048)&&tide.at-q.when>life)','')
 c=c[:c.index('   if(mode&4096){')]+c[c.index('\n  }\n  reuse+='):]
 c=c.replace('put++;','').replace('  ++nodes;','').replace('  reuse+=size<tc;extra+=tc-size;','').replace('  int size=tc;','')
 assert 'mode&' not in c
 z=z[:a]+c+z[e:]
 z=z.replace(' reply.init();','').replace(' reply.show(iters,accepted);','')
 z=z.replace(' if(!reply.permit(s,m,room,depth))return false;\n double initial=room;','').replace('reply.failed(s,m,initial,depth);','')
 z=z.replace('  int base=tc;','').replace('  if(reply.mode&8192)trials=max(10,trials-2*(tc-base));','')
 z=z.replace('    reply.finish++;reply.wins+=t< -base;','').replace('if(reply.mode&256)reply.write','reply.write')
 return memo(z)
def harrier():return reuse(kestrel())
if __name__=='__main__':ship('harrier',harrier(),521)

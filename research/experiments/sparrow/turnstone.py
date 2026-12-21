"""Three targeted changes from Dunlin.
Turnstone: eliminate immediately known failures before reserving a
backup. Godwit: choose which depth gets the single backup across the
whole chain. Teal: let two old links guide the same proposed rotation."""
from loon import *
def avoid(z):
 # Preserve the existing soft cutoff and exact key calculation. Moving
 # it one decision earlier lets a candidate that would return immediately
 # yield both its place at the front and its place as a backup.
 rule='cell.when&&cell.key==index&&tide.at-cell.when<4800&&room<=cell.room+.024*scal'
 assert z.count(rule)==1
 z=z.replace(rule,'memo.skip(cell,index,room)')
 key=' unsigned mark(const State&s,const Move&m){'
 assert z.count(key)==1
 z=z.replace(key,''' bool skip(const Cell&cell,unsigned index,double room)const{
  return '''+rule+''';
 }
'''+key)
 key='    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;'
 assert z.count(key)==1
 z=z.replace(key,key+'''
    unsigned trial=memo.mark(s,h);
    if(memo.skip(memo.saved[trial>>16],trial,val))continue;''')
 return z
def levels(z):
 key='static bool retried;'
 assert z.count(key)==1
 z=z.replace(key,key+'''
// Choose a single retry from the whole descent. No additional state
// copy or temporary credit is needed when unwinding to its starting point.
static double otherValue;
static int otherDepth;''')
 key=' if(depth==prevDepth)retried=false;'
 assert z.count(key)==1
 z=z.replace(key,' if(depth==prevDepth){retried=false;otherValue=-1.e22;otherDepth=-1;}')
 key='   Reply::Trial way=reply.record(s,more,g);'
 assert z.count(key)==1
 z=z.replace(key,'''   if(backup.b&&!retried){
    int x[3]={more.a,more.b,more.c+1},y[3]={backup.a,backup.b,backup.c+1};
    int common=0,arcs=0;
    for(int j=0;j<3;j++)for(int k=0;k<3;k++)if(x[j]==y[k]){
     ++common;arcs+=x[(j+1)%3]==y[(k+1)%3];
    }
    unsigned trial=memo.mark(s,backup);auto &slot=memo.saved[trial>>16];
    bool seen0=slot.when&&slot.key==trial&&tide.at-slot.when<4800&&credit<=slot.room+.024*scal;
    double score=(second-.68*best)/scal-.066*(arcs+.25*(common-1))-(seen0?1.8:0.);
    if(score>=otherValue)otherValue=score,otherDepth=depth;
   }
'''+key)
 key='   if(backup.b&&!retried){\n    retried=true;'
 assert z.count(key)==1
 return z.replace(key,'   if(backup.b&&!retried&&otherDepth==depth){\n    retried=true;')
def turnstone():return avoid(dunlin())
def godwit():return levels(dunlin())
def teal():
 # Use exactly the old Scoter implementation on Dunlin's gate.
 return scoter(dunlin())
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'testBit('not in z and 'gradientMask'not in z and 'getenv("MODE")'not in z
  assert '1.4348' in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)

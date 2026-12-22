"""Close both ends of the weak arc. Include the two asymmetric cases:
send one string to a fresh gap, and fill its vacancy with another string.
The score and precedence checks apply only to the simultaneous result."""
import duplex
from common import *
from balanced_clock import test
def compose(mode=None,parent=None):
 z=duplex.prototype(parent,mode)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 def chunk(a,b,r):
  nonlocal z
  pos=z.index(a)
  z=z[:pos]+r+z[z.index(b,pos):]
 sub('// Neither a single delivery nor a single pickup must be an admissible route.', '''// Either side can also move independently. One block then fills
// the gap left by the other, which is placed at its preferred new neighbor.''')
 chunk('   if(A==b){\n    leave(a-1,a);','   m.a=min({a,b,i,j});','''   leave(a-1,a);leave(B0-1,B0);
   if(A==b)leave(A-1,b),enter(a-1,B0);
   else{
    leave(A-1,A);leave(b-1,b);
    if(j!=A)enter(a-1,A);
    if(i!=b)enter(b-1,B0);
   }
   if(i==b)enter(b-1,a),enter(A-1,B0);
   else{
    leave(i-1,i);enter(i-1,a);
    if(i!=j)enter(A-1,i);
   }
   if(j==A)enter(a-1,b),enter(B0-1,A);
   else{
    if(j==i)enter(A-1,b);
    else leave(j-1,j),enter(j-1,b);
    enter(B0-1,j);
   }
''')
 chunk('  for(int turn=0;turn<2;turn++){\n   bool join=', '     for(int e=0;e<((plan&8||plan&256)?2:1);e++){','''  for(int turn=0;turn<(plan&4096?4:2);turn++){
   int pattern=turn^((plan&4)?1:0)^((plan&16384)?2:0);
   if(pattern==0&&!(plan&2))continue;
   if(pattern==1&&(plan&1024))continue;
   if(pattern<2&&(plan&8192))continue;
   if(turn&&top>0&&!(plan&2048))break;
   bool left=pattern==1||pattern==3,right=pattern==1||pattern==2;
   int bound=pattern>=2&&(plan&32768)?1:span;
   for(int ix=0;ix<min(width,bound);ix++){
    int I=s.pos[invQ[v][ix]]+1;
    for(int jx=0;jx<min(length,bound);jx++){
     int J=s.pos[PREF[u*24+jx]&65535];
     if(I==J||I==g||J==g)continue;
''')
 sub('min(6,join?coalFwd[s.p[J]]:coalBwd[u])','min(6,left?coalFwd[s.p[J]]:coalBwd[u])')
 sub('min(6,join?coalBwd[s.p[I-1]]:coalFwd[v])','min(6,right?coalBwd[s.p[I-1]]:coalFwd[v])')
 sub('int a=join?J:g-ka,b=join?I-kb:g,A=a+ka,D=b+kb,i=join?g:J,j=join?g:I;', 'int a=left?J:g-ka,b=right?I-kb:g,A=a+ka,D=b+kb,i=left?g:J,j=right?g:I;')
 sub('if(join&&A>=b&&D>=a)continue;', 'if(pattern&&A>=b&&D>=a)continue;')
 sub('if(inside(i)||inside(j))continue;', 'if((pattern!=3&&inside(i))||(pattern!=2&&inside(j)))continue;')
 if mode is None:
  sub('long long priced[2]={},admissible[2]={},accepted[2]={},checked=0;','long long priced[4]={},admissible[4]={},accepted[4]={},checked=0;')
  sub('bool gather=false;','int gather=0;')
  sub('gather=join;','gather=pattern;')
  z=z.replace('priced[join]','priced[pattern]').replace('admissible[join]','admissible[pattern]')
  chunk(' fprintf(stderr,"two %ld',' purse.reset();closeWindows();',r''' fprintf(stderr,"asym %ld",iters);
 for(int j=0;j<4;j++)fprintf(stderr," %lld %lld %lld",dx.priced[j],dx.admissible[j],dx.accepted[j]);
 fprintf(stderr," %lld\n",dx.checked);
''')
 assert z.count('{')==z.count('}')
 return z
n='lkconveyor'
def stats(tag):
 ns=read([tag]);count=0
 for q in sorted(next(iter(ns.values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,(g/tag/(c+'_'+q+'.log')).read_text().split()[1:]))for t,c in ns]
  count+=sum(x[-1]for x in rows)
  val=list(map(st.mean,zip(*rows)))
  print(q,'steps %.2f M'%(val[0]*1.e-6),'accepted',*[round(val[m])for m in [3,6,9,12]])
 print('checks',int(count))
def proof():
 write(n,compose());cc(n)
 tag='lkconveyorproof'
 trial(tag,'balance10',1,[n+':'+str(65536+4096+i)for i in [2,10,18,258,8192,8200,16390,16642,32778]],.71,335172,include={1,2,4,7,8,9,10,11,13,14,15,16,18,20,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lkconveyorproof']))==17
 modes=[0,2,4096,4098,4102,4106,4114,4130,4162,4226,4354,4610,6146,12288,12296,20482,20490,20738,36866]
 tag='lkconveyor_a'
 test(tag,'balance24',0,[n+':'+str(v)for v in modes]+['judge403035776','pathlk15','pathlk26','pathlk34','pathlk36','pathlk40','pathlk41','pathlk44']+[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()],3.6,425009)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 run('validate_cycle validate_shards')
 pilot()
 run('relink cyclefix')

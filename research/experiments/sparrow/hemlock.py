"""Separate use of the archive in the two proposal mechanisms, and
repeat high-value treatment directions around Kagu under complementary
assignments. The compact candidates contain fixed decisions only."""
from kagu import *
factorNames='quick_archive fan_archive fan_rate active coal rescue ramp movement fade allowance credit extension depth relief archive_time cuts'.split()
def design(z,choices=None):
 def sub(a,r):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,r)
 live=choices is None
 seen=set()
 def option(k,c,lo,hi):
  seen.add(k)
  if live:return f'hemlock.select({factorNames.index(k)},{c},{lo},{hi})'
  return (dict(low=lo,high=hi).get(choices.get(k,''))or choices.get(k,c))
 def change(a,k,c,lo,hi):
  assert c in a
  sub(a,a.replace(c,option(k,c,lo,hi)))
 # Overlap is deliberate. In either phase allow a further +/-1 relative
 # to the baseline archive probability on each independent source.
 sub('static int oldP=2,GAP=6,coalP=3;', 'static int oldP=2,oldFan=2,GAP=6,coalP=3;')
 sub('int(a>>46&7)<oldP','int(a>>46&7)<oldFan')
 time=option('archive_time','.45','.27','.63')
 aq=option('quick_archive','3','2','4')
 af=option('fan_archive','3','2','4')
 sub('   oldP=3+(frac<.45?-1:1)*1;',f'''   oldP={aq}+(frac<{time}? -1:1);
   oldFan={af}+(frac<{time}? -1:1);''')
 change('   chance=frac<.42?10:11;','fan_rate','frac<.42?10:11','(frac<.42?7:8)','(frac<.42?13:14)')
 change('activeP=4;', 'active','4','1','7')
 change('coalP=6;', 'coal','6','4','8')
 slope=option('ramp','1.0','.40','1.60')
 rate=option('rescue','.72','.50','.94')
 sub('.72*(.45+frac)',rate+'*(.95+'+slope+'*(frac-.5))')
 change('factor=1.82,','movement','1.82','1.46','2.18')
 change('fade=.058;','fade','.058','.038','.088526')
 change('limitR=.50;','allowance','.50','.32','.68')
 change('weightR=.82;', 'credit','.82','.66','.98')
 change('recovery=1.63;', 'extension','1.63','1.11','2.15')
 change('layers=frac<.44?12:12;','depth','frac<.44?12:12','8','16')
 change('strength=.855;','relief','.855','.745','.965')
 change('nextK=30;', 'cuts','30','22','38')
 assert seen==set(factorNames)
 if live:
  sub('static int N;','''struct Hemlock{
 int row=0;
 unsigned mask=0;
 template<class T>T select(int i,T middle,T low,T high)const{
  if(row==32)return middle;
  return mask>>i&1?high:low;
 }
 void start(uint64_t seed){
  row=atoi(envs("MODE","0"));
  RNG g{seed^0x4178aa5fc2e9b32dULL};
  int idx[16];iota(idx,idx+16,0);
  for(int j=16;j>1;j--)swap(idx[j-1],idx[g.range(j)]);
  mask=g.next()>>48;
  for(int i=0;i<16;i++)
   if(__builtin_parity((row>>1)&idx[i])^(row&1))mask^=1u<<i;
  fprintf(stderr,"hemlock %d %u\\n",row,mask);
 }
} hemlock;
static int N;''')
  sub(' propagateWindows();',' propagateWindows();hemlock.start(B+rng.s);')
  sub('purse.reset();closeWindows();','fprintf(stderr,"counts %ld %ld\\n",iters,accepted);purse.reset();closeWindows();')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for arg in [None,{},dict.fromkeys(factorNames,'low'),dict.fromkeys(factorNames,'high')]:
  z=design(kagu(),arg);print('design',len(z))
  if arg is None:
   assert z.index('struct RNG')<z.index('struct Hemlock')and z.index('static const char*envs(')<z.index('struct Hemlock')
   if 'inspect'not in os.environ:(b/'hemlock.cpp').write_text(z)
  else:assert 'hemlock'not in z

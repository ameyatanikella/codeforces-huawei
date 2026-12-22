"""Two simultaneous directed openings with an exact projection to a full tour."""
from firstdesign import *
from matched import compare
from sixpace import use_recent
from direct import local
from balanced_clock import test
n='lkopen'
def build(mode=None,parent=None):
 z=parent or moves(shuttle=False,sweep=False)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 obj=source('twoopen')
 if mode is not None:
  obj=cut(obj,' int mode=0;',' State work;',f' static constexpr int mode={mode};\n')
  obj=cut(obj,' void verify(const State&s,',' bool run(State&live,')
  for key in ['++calls;','++evaluated;','++walks;inverted+=count!=0;broken|=count!=0;', 'if(mode&65536)verify(s,w,count);','if(mode&65536){verify(live,win,0);if(live.cost>B)abort();}','++returned;chained+=bestDepth>1;crossed+=hit;deep+=bestDepth;',',hit=0','bool broken=false;', 'hit=broken;']:
   assert obj.count(key)==1,key
   obj=obj.replace(key,'')
 sub('static void anneal(State&s',obj+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',' RNG bothEnds(rng.s^0x7f014213abULL);\n static Pivot dual;RNG pivotRng')
 sub('   if(soft&&frac>=archStart', '''   if(soft&&twoOpen.mode&&frac>.065&&frac<.968&&!(iters&(twoOpen.mode&16384?2047:twoOpen.mode&32768?32767:8191))){
    double t0=elapsed();
    accepted+=twoOpen.run(s,win,bothEnds,invT,price,pressure);
    twoOpen.elapsedTotal+=elapsed()-t0;
   }
   if(soft&&frac>=archStart''')
 if mode is None:
  sub(' RNG bothEnds(', ' twoOpen.mode=atoi(envs("STUDY","0"));RNG bothEnds(')
  sub('purse.reset();closeWindows();',r'''auto& stats=twoOpen;
 fprintf(stderr,"open %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %.7f\n",iters,stats.calls,stats.evaluated,stats.walks,stats.checked,stats.inverted,stats.returned,stats.chained,stats.crossed,stats.deep,stats.elapsedTotal);
 purse.reset();closeWindows();''')
 else:
  sub('    double t0=elapsed();\n    accepted+=twoOpen.run','    accepted+=twoOpen.run')
  sub('    twoOpen.elapsedTotal+=elapsed()-t0;','')
  assert not any(q in z for q in ['STUDY','abort();','fprintf(stderr','++checked','twoOpen.elapsedTotal'])
 return z
def stats(tag):
 total=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  data=[list(map(float,row.read_text().split()[1:])) for row in (g/tag).glob('*_'+q+'.log')]
  a,b,c,d,e,h,i,j0,l,m,o=map(st.mean,zip(*data))
  total+=sum(x[4]for x in data)
  print(q,'%.2fM starts %d tested %.1fK chains %d inverted %d success %d multiple %d crossed %d avg depth %.1f ms %.2f'%(a/1e6,b,c/1.e3,d,h,i,j0,l,m/max(.01,i),o*1.e3))
 print('verified',int(total))
 return total
def proof():
 write(n,build());cc(n)
 tag='lkopenproof'
 trial(tag,'balance65',1,[n+':'+str(i|65536)for i in [1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16385,16393]],.88,95258743,include={1,3,4,6,7,8,9,10,11,13,14,15,16,17,18,19,21,22,24,25})
 assert stats(tag)>100
def pilot():
 use_recent()
 arms=[0,1,2,3,4,5,9,17,33,65,129,257,513,1025,2049,4097,8193,16384,16385,16388,16393,16449,32769,24585]
 tag='lkopen_a'
 group=[n+':'+str(i)for i in arms]+['judge403035776','pathlk47~','pathlk65~']+['pathlk'+str(v)for v in [36,47,65,78,80,84,85,87,88,89]if(g/('pathlk'+str(v))).exists()]
 test(tag,'balance65',0,group,3.6,5238021)
 stats(tag);compare(group,[tag]);local(group,[tag])
if __name__=='__main__':
 proof();pilot()
 from sequential import run
 run('aftertwo')

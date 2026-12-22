from matched import compare as show_paired
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkmosaic'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 block=source('mosaic')
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 if mode is not None:
  block=block.replace(' int plan=0;',f' static constexpr int plan={mode};')
  block=cut(block,' long calls=0,pieces=',' double edge(')
  block=cut(block,'  if(plan&65536){','  if(q.cost>B')
  for a in ['++calls;', '++pieces;', '++made;', 'int parts=0;','++parts;','double old=BEST_F;', 'records+=BEST_F>old+1.e-12;', '++kept;changed+=parts;']:
   assert a in block;block=block.replace(a,'')
 sub('static void anneal(State&s',block+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',' RNG tileRng(rng.s^0x2a71528d47ULL);\n static Pivot dual;RNG pivotRng')
 step='''   if(soft&&mosaic.plan&&frac>(mosaic.plan&512?.70:.31)&&frac<.967&&!(iters&(mosaic.plan&128?65535:mosaic.plan&256?524287:262143))){
    double now=elapsed();
    accepted+=mosaic.solve(s,win,tileRng,price,pressure,deadline);
    mosaic.spent+=elapsed()-now;
   }
'''
 if mode is not None:step=step.replace('    double now=elapsed();','').replace('    mosaic.spent+=elapsed()-now;','')
 sub('   if(soft&&frac>=archStart',step+'   if(soft&&frac>=archStart')
 if mode is None:
  sub(' RNG tileRng(rng.s',' mosaic.plan=atoi(envs("STUDY","0"));RNG tileRng(rng.s')
  sub('purse.reset();closeWindows();',r'''auto& cc=mosaic;
 fprintf(stderr,"mosaic %ld %ld %ld %ld %ld %ld %ld %ld %ld %.7f\n",iters,accepted,cc.calls,cc.pieces,cc.made,cc.kept,cc.records,cc.changed,cc.checked,cc.spent);
 purse.reset();closeWindows();''')
 else:assert all(x not in z for x in ['STUDY','abort();','fprintf(stderr'])
 return z
def stats(tag):
 checks=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  a=list(map(st.mean,zip(*rows)));checks+=sum(v[-2]for v in rows)
  print(q,'iters %.2fM calls %.0f intervals %.1fk kept %.1f records %.1f blocks %.1f time %.1fms'%(a[0]*1.e-6,a[2],a[3]*1.e-3,a[5],a[6],a[7]/max(a[5],.001),1000*a[-1]))
 print('checked',int(checks))
def proof():
 tag='lkmosaicproof';write(n,build());cc(n)
 trial(tag,'balance31',1,[n+':'+str(65536+i)for i in [1,2,4,8,16,32,64,128,256,512,160]],.92,600628,include={1,2,3,5,6,7,8,10,11,13,14,15,17,18,19,20,22,24})
 stats(tag)
def pilot():
 assert len(read(['lkmosaicproof']))==18
 tag='lkmosaic_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,129,136,160,544,641]
 from sixpace import use_recent
 use_recent()
 test(tag,'balance47',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [36,47,51,55,61,63,64,65,66]if(g/('pathlk'+str(v))).exists()],3.6,187139)
 stats(tag);report([tag])
if __name__=='__main__':pilot()

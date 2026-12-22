from matched import compare as show_paired
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkclosure2'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 sel=source('gate')
 sel=sel[sel.index(' bool select('):sel.index(' void assemble(')].replace('mode&128','mode&131072').replace('mode&256','mode&262144').replace('mode&512','mode&524288').replace('mode&1)','mode&1048576)').replace('mode&4)','mode&2097152)').replace('mode&2)','mode&4194304)').replace('mode&16?32:mode&32?N:mode&64?0:6','mode&8388608?16:6')
 block=source('closuremove').replace('SELECTION',sel)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 if mode is not None:
  block=block.replace(' int mode=0,L,H,',f' static constexpr int mode={mode};int L,H,')
  block=cut(block,' long calls=0,ready=',' bool select(')
  block=cut(block,'  struct CostArc','  const double inf=1.e6;','  auto add=[&](int a,int b,double cap){flow.add(a,b,cap);};\n')
  block=cut(block,'   if(mode&65536){\n    if(it)for','   if(!valid)break;')
  block=cut(block,'   if(mode&65536){\n    State ref','   double val=deltaF(s,d,1,price)+')
  for word in ['++calls;', '++ready;',',old=BEST_F','vector<char>prior;','++cuts;', '++legal;', '++won;for(int i=L;i<H;i++)edits+=s.p[i]!=p[i];','records+=BEST_F>old+1.e-12;']:
   assert word in block,word;block=block.replace(word,'')
 sub('static void anneal(State&s',block+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',' RNG sideRng(rng.s^0x965acd38725ULL);\n static Pivot dual;RNG pivotRng')
 step='''   if(soft&&cutMove.mode&&frac>.075&&frac<.953&&!(iters&(cutMove.mode&16384?1023:cutMove.mode&32768?16383:4095))){
    double now=elapsed();
    accepted+=cutMove.run(s,win,sideRng,invT,price,pressure);
    cutMove.spent+=elapsed()-now;
   }
'''
 if mode is not None:step=step.replace('    double now=elapsed();','').replace('    cutMove.spent+=elapsed()-now;','')
 sub('   if(soft&&frac>=archStart',step+'   if(soft&&frac>=archStart')
 if mode is None:
  sub(' RNG sideRng(rng.s',' cutMove.mode=atoi(envs("STUDY","0"));RNG sideRng(rng.s')
  sub('purse.reset();closeWindows();',r'''auto& cc=cutMove;
 fprintf(stderr,"closure %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %.7f\n",iters,cc.calls,cc.ready,cc.cuts,cc.legal,cc.edits,cc.won,cc.records,cc.audit,cc.bruted,cc.spent);
 purse.reset();closeWindows();''')
 else:assert all(x not in z for x in ['STUDY','abort();','fprintf(stderr'])
 return z
def stats(tag):
 checks=brute=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  a=list(map(st.mean,zip(*rows)));checks+=sum(v[-3]for v in rows);brute+=sum(v[-2]for v in rows)
  print(q,'iters %.2fM cuts %.1f viable %.1f wins %.2f records %.2f affected %.1f time %.1fms'%(a[0]*1.e-6,a[3],a[4],a[6],a[7],a[5]/max(a[6],.001),1000*a[-1]))
 print('checked',int(checks),'enumerated',int(brute))
def proof():
 tag='lkclosureproof2';write(n,build());cc(n)
 trial(tag,'balance32',1,[n+':'+str(65536+i)for i in [1,2,4,8,16,64,256,512,16384,131072,1048576]],.79,801330,include={1,2,3,5,6,7,8,9,10,12,13,15,16,19,21,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lkclosureproof2']))==18
 tag='lkclosure_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,131072,1048576]
 from sixpace import use_recent
 use_recent()
 test(tag,'balance49',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [36,47,51,55,61,64,65,66,67,68,69,70,71,72]if(g/('pathlk'+str(v))).exists()],3.6,481510)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 run('forkwalk')
 pilot()

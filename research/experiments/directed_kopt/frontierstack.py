from matched import compare as show_paired
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkactive'
def design(mode=None,parent=None):
 z=parent or deepMove(32)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('frontierstack')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng', ' RNG nearRng(rng.s^0xcd5718a391ULL);\n static Pivot dual;RNG pivotRng')
 sub('   if(soft&&frac>=archStart','''   if(soft&&activeSweep.mode&&frac>.12&&frac<.963&&!(iters&(activeSweep.mode&16384?1023:activeSweep.mode&32768?16383:4095))){
    double at=elapsed();
    accepted+=activeSweep.run(s,win,nearRng,invT,price,pressure);
    activeSweep.spent+=elapsed()-at;
   }
   if(soft&&frac>=archStart''')
 if mode is None:
  sub(' RNG nearRng(',' activeSweep.mode=atoi(envs("STUDY","0"));RNG nearRng(')
  sub('purse.reset();closeWindows();',r'''auto &ad=activeSweep;
 fprintf(stderr,"sweep %ld %ld %ld %ld %ld %ld %ld %ld %ld %.7f\n",iters,accepted,ad.runs,ad.tested,ad.rooted,ad.phases,ad.accepted,ad.records,ad.verified,ad.spent);
 purse.reset();closeWindows();''')
 else:
  sub(' int mode=0,seen[505]',f' static constexpr int mode={mode};int seen[505]')
  z=cut(z,' long runs=0,tested=0,rooted=',' void push(int u){',' int runs=0;\n')
  z=cut(z,'    if(mode&65536){\n     if(!precedenceBlock','    choice=m;')
  z=cut(z,'  if(mode&65536){\n   ll g,e;fullGEi','  ++accepted;tide.record(s);')
  for a in ['++tested;', '  double saved=BEST_F;', '++rooted;', '++phases;', '++accepted;tide.record(s);if(!w.total)offerBest(s);\n  records+=BEST_F>saved+1.e-12;', '    double at=elapsed();\n    accepted+=activeSweep.', '    activeSweep.spent+=elapsed()-at;']:sub(a, 'tide.record(s);if(!w.total)offerBest(s);'if 'tide.record'in a else '    accepted+=activeSweep.'if 'accepted+=activeSweep'in a else '')
  assert all(t not in z for t in ('STUDY','abort();','fprintf(stderr'))
 return z
def stats(tag):
 checks=0
 for m in sorted(next(iter(read([tag]).values()))):
  if not m.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+m+'.log')]
  a,b,c,d,e,h,o,q,v,t=map(st.mean,zip(*rows));checks+=sum(x[8]for x in rows)
  print(m,'iters %.2fM calls %.0f tried %.2fM repair %.0f/%.0f moved %.0f record %.1f ms %.1f'%(a/1.e6,c,d/1.e6,h,e,o,q,t*1000))
 print('verified',int(checks))
def proof():
 write(n,design());cc(n);tag='lkactiveproof'
 trial(tag,'balance41',1,[n+':'+str(x+65536)for x in [1,2,4,16,32,128,256,512,1024,2048,4096,8192,16384,24736]],.8,692889,include={1,2,3,5,6,7,8,9,10,12,13,14,15,17,18,19,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lkactiveproof']))==19
 tag='lkactive_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,131,16416,24736]
 test(tag,'balance41',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,36,47,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,517321)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 run('more_panels:next_batches screen_sixth corridorfill:fill_recovered circuit mosaic')
 from sixpace import use_recent
 use_recent()
 if not (f/'lkactiveproof.csv').exists():proof()
 pilot()

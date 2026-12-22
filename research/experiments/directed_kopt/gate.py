from matched import compare as show_paired
from extensions import *
from balanced_clock import test
n='lkgate'
def design(mode=None,parent=None):
 z=parent or extend(4)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('gate').replace('order[505],seq[505]', 'order[505]')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',''' RNG sweep(rng.s^0x7c4ab9145ULL);
 static Pivot dual;RNG pivotRng''')
 sub('   if(soft&&frac>=archStart', '''   if(soft&&gate.mode&&frac>=(gate.mode&131072?.44:.045)&&frac<(gate.mode&262144?.57:.963)&&!(iters&(gate.mode&32768?255:gate.mode&524288?4095:1023))){
    double markSweep=elapsed();
    accepted+=gate.run(s,win,sweep,invT,price,pressure);
    gate.spent+=elapsed()-markSweep;
   }
   if(soft&&frac>=archStart''')
 if mode is not None:
  z=cut(z,' int mode=0;\n long runs=0,open=',' int core[18]',f' static constexpr int mode={mode};\n')
  z=cut(z,' void verify(const State&s,const WindowPenalty&w,int m,const Move&d,',' bool run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){')
  z=cut(z,'  vector<int>q;assemble(s,at,q);\n  int z=0;', '  s.init(q);', '  vector<int>q;assemble(s,at,q);\n')
  for x in ['++runs;','++open;','++pivots;','if((mode&65536)&&((open%53)==1||checked<200))verify(s,w,m,d,paid,credit);','double record=BEST_F;','if(BEST_F>record+1.e-12)++records;','double markSweep=elapsed();','gate.spent+=elapsed()-markSweep;']:sub(x)
  assert all(t not in z for t in ['abort();','STUDY','fprintf(stderr'])
 else:
  sub(' RNG sweep(rng.s^0x7c4ab9145ULL);',' gate.mode=atoi(envs("STUDY","0"));RNG sweep(rng.s^0x7c4ab9145ULL);')
  sub('purse.reset();closeWindows();',r'''auto&ga=gate;
 fprintf(stderr,"gate %ld %.7f %ld %ld %ld %ld %ld %ld %ld %ld %ld\n",iters,ga.spent,ga.runs,ga.open,ga.pivots,ga.accepted,ga.changes,ga.peak,ga.checked,ga.records,ga.forced);
 purse.reset();closeWindows();''')
 return z
def stats(tag):
 checked=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  checked+=sum(y[8]for y in rows)
  x=list(map(st.mean,zip(*rows)))
  print(q,'steps %.2f M %.1f ms links %.0f open %.0f pivots %.1fk accepted %.1f changed %.1f peak %d records %.2f forced %.1f'%(x[0]*1.e-6,x[1]*1000,x[2],x[3],x[4]*.001,x[5],x[6]/max(1,x[5]),max(y[7]for y in rows),x[9],x[10]))
 print('checked',int(checked))
def proof():
 write(n,design());cc(n)
 tag='lkgateproof'
 trial(tag,'balance33',1,[n+':'+str(65536+i)for i in [1,2,4,8,10,16,32,64,130,256,512,2056,32771]],.73,682235,include={1,2,3,5,6,7,10,11,12,13,14,15,16,18,20,21,22,23,24,25})
 stats(tag)
def panel():
 assert len(read(['lkgateproof']))==20
 tag='lkgate_a'
 modes=[0,1,2,3,4,8,10,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,32769,32770,32776,32896,131072,262144,524288]
 test(tag,'balance33',0,[n+':'+str(m)for m in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,40,44,46,47,48,49,50,51,52,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,896716)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 from sequential import run
 run('fifth_bundle validate_fill crosspilot more_panels corridorfill pivotal frontierstack')
 use_recent();panel()

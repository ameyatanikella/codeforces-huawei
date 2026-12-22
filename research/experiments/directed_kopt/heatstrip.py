from matched import compare as show_paired
from extensions import *
from balanced_clock import test
n='lkheatstrip'
def design(parent=None,mode=None):
 z=parent or extend(4)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('strip')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',''' RNG thermal(rng.s^0x71ace3159ULL);
 strip.mode=atoi(envs("STUDY","0"));
 static Pivot dual;RNG pivotRng''')
 sub('   if(soft&&frac>=archStart','''   if(soft&&strip.mode&&!(iters&(strip.mode&131072?8191:strip.mode&262144?131071:32767))){
    double tBegin=elapsed();
    accepted+=strip.draw(s,win,thermal,invT,price,pressure,frac);
    strip.time+=elapsed()-tBegin;
   }
   if(soft&&frac>=archStart''')
 if mode is None:
  sub('purse.reset();closeWindows();',r'''auto&hb=strip;
 fprintf(stderr,"strip %ld %.7f %ld %ld %ld %ld %ld %ld %ld\n",iters,hb.time,hb.calls,hb.states,hb.checked,hb.edits,hb.promoted,hb.moved,hb.peak);
 purse.reset();closeWindows();''')
 else:
  z=cut(z,' int mode=0;\n long calls=0,states=0,checked=', ' short predCode',f' static constexpr int mode={mode};\n')
  z=cut(z,'  if(mode&65536){\n   if(at!=l', '  if(u.cost>B||(!(mode&32768)')
  z=cut(z,'  ++edits;moved+=changes;', '  return true;\n }\n} strip;')
  for t in ['++calls;','if((mode&65536)&&(last>=width||next[y][last]!=none))abort();','++states;','double prior=BEST_F;','strip.mode=atoi(envs("STUDY","0"));','double tBegin=elapsed();','strip.time+=elapsed()-tBegin;']:sub(t)
  assert not any(k in z for k in ('STUDY','abort();','fprintf(stderr'))
 return z
def stats(tag):
 total=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  total+=sum(x[4]for x in vals)
  z=list(map(st.mean,zip(*vals)))
  print(q,'steps %.2fM ms %.1f calls %.1f states %.1fk took %.1f records %.2f length %.2f peak %d'%(z[0]*1.e-6,z[1]*1000,z[2],z[3]/1.e3,z[5],z[6],z[7]/max(1,z[5]),max(x[8]for x in vals)))
 print('checked',int(total))
def proof():
 write(n,design());cc(n);tag='lkstripproof'
 trial(tag,'balance30',1,[n+':'+str(i+65536)for i in [1,2,4,8,16,33,66,128,4096,4100,8192,16386,32770,49153]],.72,578629,include={1,2,3,7,8,10,11,12,13,14,15,17,19,20,22,23,24,25})
 stats(tag)
def pilot():
 assert len(read(['lkstripproof']))==18
 tag='lkstrip_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4098,8194,16386,32770,32776,32832,40962,49154,131073,262148]
 test(tag,'balance30',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,40,44,46,47,48,49,50,51,52,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,2560001)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 from sequential import run
 run('lookahead torque')
 use_recent()
 pilot()

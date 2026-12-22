from matched import compare as show_paired
from extensions import *
from balanced_clock import test
def build(parent=None,mode=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;',source('cyclefix')+'static bool retried;')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;ringFix.phase=frac;')
 sub('  if(more.b){\n   Reply::Trial','''  auto cycle=[&](){return ringFix.search(s,w,g,room,price,pressure,depth);};
  if((ringFix.plan&1024)&&cycle())return true;
  if(more.b){
   Reply::Trial''')
 sub('  }\n }\n Move inv;inv.a=m.a;', '''  }
  if(!(ringFix.plan&1024)&&cycle())return true;
 }
 Move inv;inv.a=m.a;''')
 if mode is not None:
  z=cut(z,' int plan=0;\n double phase=0;\n long long examined=', ' struct Cycle{',f' static constexpr int plan={mode}; double phase=0;\n')
  z=cut(z,'  void verify(const State&s,const WindowPenalty&w,bool ok)const{',' };\n bool search(')
  z=cut(z,'   ++examined;\n   bool proof=', '   if(!ok||trial.benefit', '   bool ok=trial.quote(s,w,price,pressure,room,best,false);\n')
  sub('++screened;','');sub('++won[pick.n];','')
  assert all(k not in z for k in ('abort();','STUDY','fprintf(stderr'))
 else:
  sub(' static Pivot dual;RNG pivotRng', ''' ringFix.plan=atoi(envs("STUDY","0"));
 static Pivot dual;RNG pivotRng''')
  sub('purse.reset();closeWindows();',r'''auto&rf=ringFix;
 fprintf(stderr,"cyclic %ld %lld %lld %lld %lld %lld\n",iters,rf.examined,rf.screened,rf.won[3],rf.won[4],rf.checks);
 purse.reset();closeWindows();''')
 return z
n='lkcyclefix'
def stats(tag):
 checked=0
 for key in sorted(next(iter(read([tag]).values()))):
  if not key.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+key+'.log')]
  checked+=sum(z[-1]for z in rows)
  v=list(map(st.mean,zip(*rows)))
  print(key,'M-steps %.2f M-cycles %.2f improving %.0f 3-cycles %.1f 4-cycles %.1f'%(v[0]*1.e-6,v[1]*1.e-6,*v[2:5]))
 print('recomputed',int(checked))
def proof():
 write(n,build());cc(n);tag='lkcycleproof'
 trial(tag,'balance25',1,[n+':'+str(65536+x)for x in [1,2,8,32,64,76,1121,4152]],.71,703584,include={1,2,3,5,6,8,9,11,12,13,16,17,18,20,22,23,24})
 stats(tag)
def panel():
 assert len(read(['lkcycleproof']))==17
 tag='lkcycle_a'
 modes=[0,1,2,4,8,10,16,32,64,66,80,128,256,512,1024,1056,2048,4096,4098]
 test(tag,'balance26',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk37','pathlk40','pathlk41','pathlk44','pathlk45','pathlk46','pathlk47']+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,875729)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 panel()
 run('quench shards')

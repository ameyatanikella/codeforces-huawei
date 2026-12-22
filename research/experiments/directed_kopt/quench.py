from matched import compare as show_paired
from extensions import *
from balanced_clock import test
def design(parent=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('quench')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',''' quench.plan=atoi(envs("STUDY","0"));
 static Pivot dual;RNG pivotRng''')
 sub('   layers=frac<.44?12:12;', '''   if(!soft||!quench.probe(s,win,iters,accepted,frac,invT,price,pressure,scale)){
   layers=frac<.44?12:12;''')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);quench.build(frac,scale);}')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n   }')
 sub('purse.reset();closeWindows();',r'''auto&h=quench;
 fprintf(stderr,"freeze %ld %ld %d %d %d %d %ld\n",iters,h.trials,h.seen,h.took,h.promoted,h.hot,h.checked);
 purse.reset();closeWindows();''')
 return z
n='lkquench'
def stats(tag):
 checked=0
 for key in sorted(next(iter(read([tag]).values()))):
  if not key.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+key+'.log')]
  checked+=sum(z[-1]for z in rows)
  v=list(map(st.mean,zip(*rows)))
  print(key,'M-steps %.2f cold %.2f starts %.1f kept %.1f records %.1f legal %.1f'%(v[0]/1.e6,v[1]/1.e6,*v[2:6]))
 print('recomputed',int(checked))
def proof():
 write(n,design());cc(n)
 tag='lkquenchproof'
 trial(tag,'balance21',1,[n+':'+str(65536+x)for x in [1,6,8,16,52,127,1026]],.81,768150,include={1,2,3,5,7,8,10,13,14,15,17,19,21,23,25})
 stats(tag)
def panel():
 tag='lkquench_a'
 assert len(read(['lkquenchproof']))==15
 modes=[0,1,2,4,8,12,16,17,20,24,28,48,52,80,132,146,512,528,1028,1040]
 test(tag,'balance25',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk40','pathlk41','pathlk44']+[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()]+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,726521)
 stats(tag);report([tag])
if __name__=='__main__':
 if len(sys.argv)>1:proof()
 else:panel()

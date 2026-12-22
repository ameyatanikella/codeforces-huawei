from matched import compare as show_paired
from extensions import *
from balanced_clock import test
def dual(parent=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('replica')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng', ''' replica.plan=atoi(envs("STUDY","0"));RNG sharing(rng.s^0xc8738015ULL);
 static Pivot dual;RNG pivotRng''')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(replica.plan&&soft){
    if(!(iters&(replica.pace()-1))||(replica.active&&frac>=replica.last())){
     replica.step(s,win,hist,frac,sharing,invT,price,pressure);
    }
    invT*=replica.rate();
   }''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"exchange %ld %ld %ld %ld %ld\n",iters,replica.trials,replica.swaps,replica.taken,replica.audits);
 purse.reset();closeWindows();''')
 return z
n='lkreplica'
def stats(tag):
 count=0
 for mode in sorted(next(iter(read([tag]).values()))):
  if not mode.startswith(n+':'):continue
  rows=[list(map(int,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+mode+'.log')]
  count+=sum(r[4]for r in rows)
  v=list(map(st.mean,zip(*rows)))
  print(mode,'M-steps %.2f trials %.1f kept %.1f actually better %.1f'%(v[0]/1.e6,*v[1:4]))
 print('completed checks',count)
def proof():
 write(n,dual());cc(n)
 tag='lkreplicaproof'
 trial(tag,'balance17',1,[n+':'+str(65536+x)for x in [1,2,4,8,16,73,137,265,521]],.79,351771,include={1,2,3,4,6,8,10,11,12,13,14,16,18,20,21,23,25})
 stats(tag)
def panel():
 tag='lkreplica_a'
 assert (g/n).exists()
 assert len(read(['lkreplicaproof']))==17
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,9,10,40,73,137,265,521]
 test(tag,'balance16',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk37','pathlk42','pathlk44','pathlk40','pathlk41']+[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()]+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,432615)
 stats(tag);report([tag])
if __name__=='__main__':
 if len(sys.argv)>1:proof()
 else:
  from sequential import run
  panel()
  run("guided")

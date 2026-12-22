from common import *
from oncerelease import marginal
from itertools import combinations
dimensions={1:'keep_prices',2:'no_old_triples',4:'analytic_gate',8:'count_once',16:'anchor_uniform'}
def generate(plan=None):
 z=marginal(65)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 def change(what,x,y):sub(what,x+what+y)
 sub('static bool retried;',('static int mixmode=0;' if plan is None else f'static constexpr int mixmode={plan};')+'\nstatic bool retried;')
 sub('if(!net.n&&frac>=net.next){','if(!(mixmode&1)&&!net.n&&frac>=net.next){')
 sub('int tc=chronicle.moves(s,g,options,scene);','int tc=(mixmode&2)?0:chronicle.moves(s,g,options,scene);')
 sub('if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure)&&precedenceBlock(s,m)){','if(((mixmode&4)?d+grant>bump:filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure))&&precedenceBlock(s,m)){')
 sub('gain+=min(ceiling,add);','gain+=min(ceiling,(mixmode&8)?add:weightR*opt);')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  '''+('mixmode=atoi(envs("STUDY","0"));' if plan is None else '')+'''
  if(mixmode&16)activeP=0;
  recent.count=''')
 if plan is None:sub('purse.reset();closeWindows();',r'''fprintf(stderr,"mix %ld %ld %.7f\n",iters,accepted,100*exp(BEST_F)/U);
 purse.reset();closeWindows();''')
 return z
def audit(tags,dims=dimensions):
 d=read(tags)
 values={}
 n='lkmix'
 allmodes=list(range(1+sum(dims)))
 def sign(i,mask):return -1 if (mask.bit_count()-(i&mask).bit_count())%2 else 1
 for (t,c),u in d.items():
  x=lambda name:float(u[name]['points'])
  ref=st.mean(x(j)for j in ('dunlin','dunlin~','spoonbill','judge403035776'))
  v=[25*(x(n+':'+str(i))-ref)for i in allmodes]
  values[t,c]=v
 print('N',len(d),'change from controls, SE')
 X=[]
 for order in [1,2]:
  for axes in combinations(dims,order):
   m=sum(axes)
   changes=[2*st.mean(sign(i,m)*v[i]for i in allmodes)for k,v in values.items()]
   avg=st.mean(changes)
   err=st.stdev(changes)/math.sqrt(len(d))
   w=sum(v>0 for v in changes)
   print(' '.join(dims[a]for a in axes),'%+.3f %.3f %2d/%2d'%(avg,err,w,len(changes)-w))
   if order==1:X.append((avg,m))
 p=sum(m for x,m in X if x>0)
 print('linear pick',p)
 for i in sorted(allmodes,key=lambda t:-st.mean(a[t]for a in values.values()))[:5]+[0,p]:
  ys=[z[i]for z in values.values()]
  print(i,'mean %+.3f SE %.3f drop2 %+.3f'%(st.mean(ys),st.stdev(ys)/len(ys)**.5,st.mean(sorted(ys)[:-2])))
if __name__=='__main__':
 if not (j/'preround.log').exists():
  with (j/'preround.log').open('x')as out:
   print('rematch validation',sp.run([sys.executable,'-u',k/'preround.py'],stdout=out,stderr=sp.STDOUT).returncode)
 from balanced_clock import test as trial
 n='lkmix';write(n,generate());cc(n)
 trial('lkmix_a','balance9',1,[n+':'+str(i)for i in range(32)]+['judge403035776','pathlk15','pathlk26','pathlk32','pathlk33','pathlk34','pathlk35','pathlk36','pathlk37'],3.6,171021)
 audit(['lkmix_a'])

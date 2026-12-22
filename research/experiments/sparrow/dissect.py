"""Randomized balanced structure ablations. Pair interactions are orthogonal
to the main-effect columns, including the full and stripped solvers."""
from workshop import *
from both import csv,st,effect,defaultdict
def source():
 z=dunlin()
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('struct RNG{','static int omit=0;\nstruct RNG{')
 sub(' propagateWindows();',' propagateWindows();omit=atoi(envs("MODE","0"));')
 sub(' if(cell.when&&',' if(!(omit&1)&&cell.when&&')
 sub(' void write(Trial u){',' void write(Trial u){if(omit&2)return;')
 sub('  tc=reply.entries','  if(!(omit&2))tc=reply.entries')
 sub('chronicle.active=mobility','chronicle.active=!(omit&4)&&mobility')
 sub('  return at-full[index','  return !(omit&8)&&at-full[index')
 sub('if(frac>=.12&&frac<.959)relief.update','if(!(omit&16)&&frac>=.12&&frac<.959)relief.update')
 call='filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure)'
 sub(call,'((omit&32)?d+grant>bump:'+call+')')
 sub('if(!(iters&4095))purse.sample(s);','if(!(omit&64)&&!(iters&4095))purse.sample(s);')
 sub('double reflect=.385;','double reflect=omit&128?2.:.385;')
 sub('     ratio*=flow.response;','     if(!(omit&256))ratio*=flow.response;')
 sub('     if(frac>=startLag)ratio*=','     if(!(omit&256)&&frac>=startLag)ratio*=')
 sub('double nextMerge=.625;', 'double nextMerge=omit&512?2.:.625;')
 sub('if(net.n)net.solve(cur','if(!(omit&512)&&net.n)net.solve(cur')
 sub('if(net.n&&BEST_F>preBF','if(!(omit&512)&&net.n&&BEST_F>preBF')
 sub('int liftR=7;', 'int liftR=omit&1024?0:7;')
 sub('if(soft&&frac>=archStart','if(!(omit&2048)&&soft&&frac>=archStart')
 sub('if(soft&&dual.mode','if(!(omit&2048)&&soft&&dual.mode')
 sub('if(shortlist&&iters%GRate==0)', 'if(!(omit&4096)&&shortlist&&iters%GRate==0)')
 sub('if(shortlist && (rng.s>>60)<(unsigned)mode)', 'if(!(omit&4096)&&shortlist && (rng.s>>60)<(unsigned)mode)')
 sub('GAP=6;coalP=6;', 'GAP=6;coalP=omit&8192?0:6;')
 sub('oldP=3+(frac<','oldP=omit&16384?0:3+(frac<')
 sub('static void rerank(const State&s,int u){','static void rerank(const State&s,int u){if(omit&32768)return;')
 sub('purse.reset();closeWindows();',''' fprintf(stderr,"dissect %ld %ld %.10f\\n",iters,accepted,BEST_F);
 purse.reset();closeWindows();''')
 return safe(z)
keys='memo reply history tabu rebate filter purse reverse turnover prefix lift pivot rare coalition recall rerank'.split()
def masks():
 z=[sum((((i&(16+j)).bit_count()&1)<<j)for j in range(16))for i in range(32)]
 assert len(set(z))==len(z)and z[0]==0 and z[16]==65535
 return z
def report(tags):
 a=defaultdict(dict)
 for tag in tags:
  for row in csv.DictReader(open(d/(tag+'.csv'))):
   n=row['name'];c=row['case'];p=float(row['points']);assert p>0,row
   if not n.startswith('dissect:'):continue
   h=next(y for y in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('dissect ')).split()
   a[tag,c][int(n.split(':')[1])]=[p,int(h[1]),int(h[2])]
 a={k:v for k,v in a.items()if len(v)==32};print(len(a),'full matches')
 if len(a)<2:return
 print('Positive favors enabled, per 25, SE, wins / losses, proposal and acceptance differences over mean x100')
 def z(key,cond):
  def dif(g,j):
   return st.mean(u[j]for k,u in g.items()if cond(k)==1)-st.mean(u[j]for k,u in g.items()if cond(k)==-1)
  e=effect([dif(g,0)for g in a.values()])
  print('%10s %+.3f %.3f %2d/%2d'%(key,*e[:4]),*('%+.1f'%st.mean(100*dif(g,j)/st.mean(w[j]for w in g.values())for g in a.values())for j in [1,2]))
 for i,key in enumerate(keys):z(key,lambda m:-1 if m>>i&1 else 1)
 z('all',lambda m:1 if m==0 else -1 if m==65535 else 0)
if __name__=='__main__':
 if sys.argv[1]=='make':save('dissect',source())
 elif sys.argv[1]=='go':
  os.environ['PANEL']='1,2,3,4,5,6,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25'
  trial('dissectLarge','pampas',0,['dissect:'+str(i)for i in masks()],3.39,4405165)
  report(['dissectLarge'])
  summary(['dissectLarge'])
 else:report(sys.argv[1:])

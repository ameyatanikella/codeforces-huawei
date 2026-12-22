"""Estimate how far one evolving route can stand in for a set of independent routes.

Only synthetic inputs. Every input has a single sampled time. Solutions
from the bank are read for the labels only and do not enter the walk.
"""
from poolread import *
import likelihood,refitcalendar
def model(z=None):
 from extensions import extend
 z=z or extend(4)
 code=source('calendar')+source('likelihood').replace('COEFFICIENTS',','.join((k/'better_coef.txt').read_text().split()))
 code=code[:code.index(' double value(int u,int v)const')]+'} likely;\n'
 code=code[:code.index('   double p=mode&128')]+'   chance[i][j]=max(1.e-16,1./(1.+exp(-z)));\n  }\n }\n} likely;\n'
 code=code.replace(' int mode=0;\n','').replace(' double peak=0;\n','').replace('  if(!mode||N<50)return;\n  double t=elapsed();','  if(N<50)return;')
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void makeCandidates(){',code+'static void makeCandidates(){')
 sub('toll=.15;slotPrices();edgePrices(1.0/QG_EST);','toll=.15;slotPrices();edgePrices(1.0/QG_EST);\n likely.init();')
 sub('static void anneal(State&s',source('episodes')+'static void anneal(State&s')
 marker='   double frac=(t-start)*invDur;fraction=frac;'
 sub(marker,marker+'\n   if(soft&&frac>=(episodes.observations+1)*.0125)episodes.observe(s);')
 return z
def generate():
 z=model()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('episodebench')+'static void anneal(State&s')
 sub(' double maxRowS=0;',' episodeLabels.read();\n double maxRowS=0;')
 sub('episodes.observe(s);','episodes.observe(s);\n   if(soft&&frac>=episodeLabels.at)episodeLabels.write(s,frac);')
 return z
def trainer():
 a=refitcalendar.repaired().replace('w[17]=1.;','w[1]=1.;')
 i=a.index('    double v=method==0?')
 h=a.index('    key[i]=v;',i)
 # 0 is the running frequency, 1 gives the current incumbent preference,
 # 2 is the static prior, 3 is the fit, 4 combines the two naïvely.
 a=a[:i]+'''    double v=method==0?x[4]+.0001*x[2]:method==1?x[5]+.0001*x[2]:method==2?x[1]:method==3?t.dot(model):x[2]+.35*x[4];
'''+a[h:]
 return a.replace('method==2?x[18]:prob(v)','method==2?x[2]:prob(v)')
folder=j/'episodes'
def summary():
 xs=list(csv.DictReader((k/'episode_test.csv').open()))
 for start,end in [(0,1),(0,.36),(.36,.6),(.6,1)]:
  for model,name in enumerate(['seen','incumbent','calendar','fit','blend']):
   y=[r for r in xs if start<=float(r['frac'])<end and int(r['method'])==model]
   total=lambda c:sum(float(a[c]) for a in y)
   q=total('agents')
   print(start,end,len(y),name,round(q),*['%.3f'%(100*total(c)/q)for c in ('one','five','ten')],'%.5f'%(total('nll')/q) if model in [2,3] else '')
def fit():
 n='episodefit'
 write(n,trainer())
 if not(g/n).exists():cc(n)
 for phase,count in [('train',250),('test',100)]:
  meta={str(folder/a['file']):a for a in csv.DictReader((folder/(phase+'.csv')).open())}
  assert len(meta)==count
  payload='\n'.join(meta)
  if phase=='train':
   coeff=sp.check_output([g/n],input=payload,text=True)
   assert len(coeff.split())==24 and all(math.isfinite(float(x))for x in coeff.split())
   print('coefficients',coeff)
   where=k/'episode_coef.txt'
   if where.exists():assert where.read_text()==coeff
   else:where.write_text(coeff)
  else:
   result=sp.check_output([g/n,where],input=payload,text=True)
   assert len(result.splitlines())==500
   with (k/'episode_test.csv').open('w')as f0:
    f0.write('file,method,agents,one,five,ten,brier,nll,strong,true,frac\n')
    for line in result.splitlines():
     name=line.split(',',1)[0]
     f0.write(line+','+meta[name]['frac']+'\n')
 summary()
def generate_cases():
 name='lkepisodebench';write(name,generate())
 if not(g/name).exists():cc(name)
 verify();folder.mkdir(exist_ok=True)
 import random
 for train in [True,False]:
  r=random.Random(192193+int(train))
  def work(arg):
   x,when,seed=arg
   row,tag,names=x
   where=folder/(tag+'_'+row['id']+'.dat')
   env=dict(os.environ,FEATURE_PATH=str(where),TARGET_FRAC=str(when),ROUTE_TL='2.72',ROUTE_RNG=str(seed))
   if train:env['SLIM']='1'
   packet=pack(x)
   for i in range(3):
    c=sp.run([g/name],env=env,input=packet,capture_output=True)
    if c.returncode==0 and c.stdout.startswith(b'episodes '):break
    print('retry episode',where.name,c.returncode,c.stderr[:120],flush=True)
    env['ROUTE_TL']='4.04'
   assert c.returncode==0 and c.stdout.startswith(b'episodes '),(where,c.stdout[:90])
   _,at,count,marks,s,d,nobs=c.stdout.decode().split()
   assert where.stat().st_size==int(count)*112
   assert int(marks)==(row['n']-1)*len(names)
   return where.name,row['n'],int(count),int(marks),float(at),float(s),int(d),int(nobs)
  jobs=[(x,r.uniform(.15,.79),r.randint(41234,2**31-1))for x in pools(train)]
  with ThreadPoolExecutor(6)as t:rows=list(t.map(work,jobs))
  path=folder/('train.csv' if train else 'test.csv')
  with path.open('w') as fh:
   w=csv.writer(fh);w.writerow('file nodes examples positive frac time reverse observations'.split());w.writerows(rows)
  print(path,len(rows),sum(x[2]for x in rows),sum(x[3]for x in rows),'mean ms',1000*st.mean(x[5]for x in rows),'reversed',sum(x[6]for x in rows),flush=True)
if __name__=='__main__':
 from sequential import run
 generate_cases()
 fit()
 run('episodewalk')

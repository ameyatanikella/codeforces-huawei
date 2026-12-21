import csv,os,sys,random,subprocess,statistics as st,concurrent.futures as fu,math
from pathlib import Path
d=Path('bin/stride')
def read(tag):
 a={}
 with (d/tag/'scores.csv').open() as f:
  for r in csv.DictReader(f):a.setdefault(r['arm'],{})[r['case']]=float(r['points'])
 return a
def summary(a,base='summit',detail=False):
 for k,m in a.items():
  if k==base:continue
  common=set(m)&set(a[base]);delta={f:m[f]-a[base][f] for f in sorted(common)}
  if len(delta)<2:continue
  x=list(delta.values());mu=st.mean(x);se=st.stdev(x)/len(x)**.5
  print('%-12s n%3d   per 25  %+.4f  se %.4f   W/L %3d/%3d   med %+.4f range %+.4f..%+.4f'%(k,len(x),mu*25,se*25,sum(v>1e-7 for v in x),sum(v<-1e-7 for v in x),st.median(x),min(x),max(x)))
  if detail:print(' '.join('%02d:%+.3f'%(i,st.mean(vs)) for i in range(1,26) if (vs:=[v for f,v in delta.items() if int(f[1:3])==i])))
def run():
 tag,folder,count,tl,*spec=sys.argv[1:]
 dest=d/tag;dest.mkdir()
 arms={'summit':'summitp','repeat':'summitp','v38':'v38_original','v36d':'v36d'}
 for arg in spec:
  k,_,params=arg.partition(':');arms[k]=params or k
 cases=sorted(Path(folder if '/' in folder else 'bin/cf_local/cases/'+folder).glob('p*.in'))
 cases=[f for f in cases if int(f.name[5:7])<int(count)]
 if os.getenv('ONLY'):cases=[f for f in cases if int(f.name[1:3]) in map(int,os.getenv('ONLY').split(','))]
 assert cases
 def test(x):
  f,k=x
  exe,*cfg=arms[k].split(',')
  env=dict(os.environ,ROUTE_RNG=os.getenv("SEED","12345"),ROUTE_TL=tl)
  env.update(dict(a.split('=') for a in cfg))
  if tl=='release':env.pop('ROUTE_TL')
  path=dest/(f.stem+'_'+k+'.out')
  with f.open() as input,path.open('w') as out,path.with_suffix('.log').open('w') as log:
   subprocess.run([str(d/exe)],stdin=input,stdout=out,stderr=log,check=True,timeout=15,env=env)
  score=subprocess.check_output([str(d/'score'),f,path],text=True).splitlines()
  assert score[0]=='valid: yes'
  return f.stem,k,score[-1].split()[-1],score[1].split()[1],score[1].split()[-1],score[2].split()[1],score[3].split()[1]
 g=random.Random(2335)
 g.shuffle(cases)
 jobs=[(f,k) for f in cases for k in g.sample(list(arms),len(arms))]
 (dest/'cmd.txt').write_text(' '.join(sys.argv)+'\n')
 with (dest/'scores.csv').open('w') as out,fu.ThreadPoolExecutor(int(os.getenv('WORKERS',9))) as pool:
  w=csv.writer(out);w.writerow(['case','arm','points','cost','budget','gain','risk'])
  for i,r in enumerate(pool.map(test,jobs)):
   w.writerow(r);out.flush()
   if (i+1)%(25*len(arms))==0:print(i+1,len(jobs),flush=True)
 summary(read(tag))
if __name__=='__main__':
 if sys.argv[1]=='show':summary(read(sys.argv[2]),detail=True)
 else:run()

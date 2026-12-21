import os,sys,csv,random,statistics as st,subprocess as sp,concurrent.futures as cf
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/kestrel915')
def report(tag):
 a={}
 for r in csv.DictReader((d/(tag+'.csv')).open()):a.setdefault(r['solver'],{})[r['case']]=float(r['points'])
 for k in sorted(a):
  v=[25*(x-a['kagu_min'][p])for p,x in a[k].items()if p in a.get('kagu_min',{})]
  if len(v)>1:print(k,len(v),round(st.mean(v),4),round(st.stdev(v)/len(v)**.5,4),sum(x>1e-6 for x in v),sum(x<-1e-6 for x in v),flush=True)
if __name__=='__main__':
 tag=sys.argv[1]
 if len(sys.argv)==2:report(tag);quit()
 tl,seed,sets,*arms=sys.argv[2:]
 arms+=['kagu_min','kagu_min:r','v38_original','v38_original:r','v36d']
 cases=[]
 for name in sets.split(','):
  group,index=name.split(':')
  cases+=sorted((b/group if (b/group).is_dir() else Path('bin/sparrow',group)).glob('p*_s0'+index+'_*.in'))
 assert cases
 rng=random.Random(int(seed));rng.shuffle(cases)
 z=b/tag;z.mkdir()
 def run(job):
  p,k=job
  exe=k.split(':')[0]
  path=b/exe
  if not path.exists():path=Path('bin/sparrow',exe)
  out=z/(p.parent.name+p.stem+'_'+k+'.out')
  with p.open() as f,out.open('w')as o:
   sp.run([path],env=dict(os.environ,ROUTE_RNG=seed,ROUTE_TL=tl),stdin=f,stdout=o,check=True,timeout=10)
  w=sp.check_output(['bin/scorer',p,out],text=True).split()
  return [p.parent.name+p.stem,k,w[-1],w[3],w[5],w[7],w[9]]
 jobs=[(p,k)for p in cases for k in rng.sample(arms,len(arms))]
 with cf.ThreadPoolExecutor(min(9,int(os.getenv('JOBS','2')))) as pool,(d/(tag+'.csv')).open('x')as f:
  w=csv.writer(f);w.writerow('case solver points cost budget gain risk'.split())
  for i,row in enumerate(pool.map(run,jobs)):
   w.writerow(row);f.flush()
   if (i+1)%(25*len(arms))==0:report(tag)

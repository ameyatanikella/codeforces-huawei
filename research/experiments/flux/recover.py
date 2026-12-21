from pathlib import Path
import sys,csv,os,concurrent.futures as cf,subprocess as sp,statistics as st
name=sys.argv[1];d=Path('bin/flux');out=d/name;out.mkdir()
modes=sys.argv[2:]
def test(args):
 f,m=args
 cmd,*options=m.split(',')
 peers=['v38_original']if cmd not in ('1','2') else ['v38_original','repeat38','v36d']
 sols=[Path('bin/cf_local/runs/flux100')/(f.stem+'_'+q+'.out')for q in peers]
 p=out/(f.stem+'_'+str(modes.index(m))+'.out')
 par={'MODE':cmd,'LINK':'.62','WIDTH':'1','BASE':'.85','KEEP':'.2','PERIOD':'0','PACE':'.7','HOT':'.12','ROUTE_TL':os.getenv('TL','.6')}
 par.update(dict(j.split('=')for j in options))
 with p.open('w')as dest:
  a=sp.run([d/'recover',*sols],stdin=f.open(),stdout=dest,stderr=sp.PIPE,text=True,env=dict(os.environ,**par),check=True)
 b=sp.check_output(['bin/scorer',f,p],text=True);values=list(map(float,a.stderr.split()))
 assert b.startswith('valid: yes')and abs(float(b.split()[-1])-sum(values[:2]))<1.e-7
 return [m,f.stem,*values]
files=sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00*.in'))
with cf.ThreadPoolExecutor(8)as pool:
 data=list(pool.map(test,[(f,m)for f in files for m in modes]))
with (out/'scores.csv').open('w')as f:csv.writer(f).writerows(data)
for m in modes:
 tab=[x for x in data if x[0]==m]
 print(m,round(sum(x[2]for x in tab),6),round(sum(x[3]for x in tab),6),sum(x[3]>1.e-9 for x in tab),'wins',round(st.mean(x[4]for x in tab),1),'attempts',round(st.mean(x[5]for x in tab),1),'new',[(x[1][:3],round(x[3],4))for x in tab if x[3]>.005][:8])

import sys,csv,statistics as st,subprocess as sp,os,concurrent.futures as cf
from pathlib import Path
from collections import defaultdict
tag,arm,*configs=sys.argv[1:]; out=Path('bin/flux')/tag;out.mkdir()
def run(arg):
 f,k=arg
 par=dict(x.split('=')for x in k.split(','))
 a=sp.run(['bin/flux/'+arm],stdin=f.open(),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=os.getenv('TL','.18'),**par))
 if a.returncode:print(f.name,k,a.returncode,a.stderr[-120:]);return [k,f.stem,0,0,0]
 dest=out/(f.stem+'_'+str(configs.index(k))+'.out')
 dest.write_text(a.stdout)
 code=sp.check_output(['bin/scorer',f,dest],text=True)
 assert code.startswith('valid: yes')
 return [k,f.stem,float(code.strip().split()[-1]),a.stderr.strip()]
files=sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s0*.in'))
files=[f for f in files if f.name[:3] in ('p03','p10','p23')]
with cf.ThreadPoolExecutor(8)as pool:data=list(pool.map(run,[(f,c)for f in files for c in configs]))
with (out/'scores.csv').open('w')as z:csv.writer(z).writerows(data)
for c in configs:
 vals=[j[2]for j in data if j[0]==c];print(c,round(st.mean(vals),5),[round(st.mean(vals[i:i+4]),4)for i in range(0,12,4)])

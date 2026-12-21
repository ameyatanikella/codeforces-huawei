from pathlib import Path
import concurrent.futures as cf,csv,subprocess as sp,sys
d=Path('bin/cf_local/runs')/sys.argv[1]
def check(x):
 f=Path('bin/cf_local/cases/contrast100')/(x['file']+'.in')
 out=d/(x['file']+'_'+x['arm']+'.out')
 r=sp.check_output(['bin/scorer',f,out],text=True)
 assert r.startswith('valid: yes')and abs(float(r.split()[-1])-float(x['points']))<1.1e-9
 return 1
with cf.ThreadPoolExecutor(8)as pool:print(sum(pool.map(check,csv.DictReader((d/'scores.csv').open()))),'valid outputs with matching score')

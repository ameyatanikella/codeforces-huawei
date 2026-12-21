from pathlib import Path
import csv,subprocess,concurrent.futures as cf
xs=[]
for tag in ['mosaic100','market100','chronos100','choice100']:
 d=Path('bin/cf_local/runs')/tag
 for x in csv.DictReader((d/'scores.csv').open()):
  f=Path('bin/cf_local/cases/s1217a')/(x['file']+'.in')
  p=d/(x['file']+'_'+x['arm']+'.out')
  xs.append((f,p,float(x['points'])))
def check(args):
 f,p,z=args
 r=subprocess.check_output(['bin/scorer',f,p],text=True).splitlines()
 assert r[0]=='valid: yes' and abs(float(r[-1].split()[-1])-z)<1.1e-9,(f,p,z,r[-1])
 return 1
with cf.ThreadPoolExecutor(8)as pool:print(sum(pool.map(check,xs)),'individually verified outputs. Points match.')

from pathlib import Path
import csv,subprocess as sp,time
d=Path(__file__).parent
with (d/'quiet.csv').open('w') as h:
 w=csv.writer(h);w.writerow(['case','arm','seconds'])
 for r in csv.DictReader(open(d/'nominal.csv')):
  if float(r['seconds'])<=5:continue
  a=r['arm'];f=Path('bin/cf_local/cases/diversity7915')/(r['case']+'.in')
  exe=(d.parent/'915_stride2' if a=='base' else d)/(a+'release')
  data=f.read_bytes();t=time.monotonic()
  v=sp.run([exe],input=data,capture_output=True,check=True,timeout=12)
  elapsed=time.monotonic()-t
  out=d/('quiet'+r['case']+a+'.out');out.write_bytes(v.stdout)
  assert 'valid: yes' in sp.check_output(['bin/scorer',f,out],text=True)
  w.writerow([r['case'],a,elapsed]);h.flush()
  print(r['case'],a,elapsed,flush=True)

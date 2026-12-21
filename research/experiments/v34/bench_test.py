from pathlib import Path
import tempfile,shutil,csv,os,sys,json,subprocess as sp
from bench_candidate import prepare
with tempfile.TemporaryDirectory()as tmp:
 d=Path(tmp)
 source=d/'vExample.cpp';shutil.copyfile('compact.cpp',source)
 dest=d/'test';prepare(dest,source,451)
 assert 'vExample' in (dest/'stats.py').read_text()
 assert '*(6' not in (dest/'verify.py').read_text()
 assert 'seed=340393217+' not in (dest/'panels.py').read_text()
 assert (dest/'vExample.cpp').read_bytes()==source.read_bytes()
 for tag in ['trial','normal']:
  rows=[x for x in csv.DictReader(open(tag+'_fair.csv')) if x['arm']not in ('v33b','v33c')]
  with (dest/(tag+'_fair.csv')).open('w')as f:
   w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader()
   for r in rows:
    if r['arm']=='v34':r['arm']='vExample'
    w.writerow(r)
 sp.run([sys.executable,'stats.py','trial_fair','normal_fair'],check=True,cwd=dest,stdout=sp.DEVNULL)
 def extract(root,arm):
  return [tuple(v for k,v in x.items()if k!='arm')for x in csv.DictReader(open(root/'comparison.csv'))if x['arm']==arm]
 assert len(extract(dest,'vExample'))==10
 assert extract(dest,'vExample')==extract(Path('.'),'v34')
 print('Fresh-stream preparation and candidate-name comparison passed')

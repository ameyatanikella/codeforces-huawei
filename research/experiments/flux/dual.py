import hashlib,subprocess as sp,csv,concurrent.futures as cf,statistics as st
from pathlib import Path
from collections import defaultdict
arm=defaultdict(list)
for x in sorted(Path('bin/cf_local/runs').glob('*/scores.csv')):
 for r in csv.DictReader(x.open()):
  if r.get('arm') not in ('v38_original','repeat38','v38_rep')or r['status']!='OK':continue
  a=x.parent/(r['file']+'_'+r['arm']+'.out')
  if a.is_file():arm[r['input_sha']].append(a)
def run(f):
 paths=arm[hashlib.sha256(f.read_bytes()).hexdigest()]
 a=sp.run(['bin/flux/dual',*paths],stdin=f.open(),capture_output=True,text=True,check=True)
 out=Path('bin/flux')/(f.stem+'.out');out.write_text(a.stdout)
 assert 'valid: yes' in sp.check_output(['bin/scorer',f,out],text=True)
 return [[f.stem,len(paths)]+list(map(float,l.split())) for l in a.stderr.splitlines()]
with cf.ThreadPoolExecutor(9) as t:r=sum(t.map(run,sorted(Path('bin/cf_local/cases/s1217a').glob('p*.in'))),[])
with open('bin/flux/cross.csv','w') as f:csv.writer(f).writerows(r)
for k in (2,4,8,16,32):
 a=[x for x in r if x[2]==k]
 print(k,min(x[1]for x in a),'selector, arcs extra, both extra',*[round(25*st.mean(x[z] for x in a),6)for z in [3,5,8]],'trials, feasible',*[int(sum(x[j]for x in a))for j in (6,7,9,10)],flush=True)

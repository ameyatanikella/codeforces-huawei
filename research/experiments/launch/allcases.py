from pathlib import Path
from collections import defaultdict
from hashlib import sha256
import csv,statistics as st
cases=defaultdict(dict)
for tag in ('hullstart100','hullhold100'):
 for x in csv.DictReader((Path('bin/cf_local/runs')/tag/'scores.csv').open()):
  cases[x['input_sha']][x['arm']]=float(x['points'])
files=Path('research/experiments/research_v20/bench_shadow_holdout')
digest={f.stem+'_12345':sha256(f.read_bytes()).hexdigest() for f in files.glob('shh_*.in')}
assert len(digest)==25 and not set(digest.values()).intersection(cases)
for x in csv.DictReader(Path('bin/launch/fullclock/scores.csv').open()):
 k={'v38':'v38_original','repeat':'repeat38'}.get(x['arm'],x['arm'])
 cases[digest[x['file']]][k]=float(x['points'])
assert len(cases)==225
print(len(cases),'unique inputs, mixed time targets (200 screen, 25 default), per 25')
for k in ['sundial','meridian','v36d']:
 a=[v[k]-(v['v38_original']+v['repeat38'])/2 for v in cases.values()]
 print(k,'delta %+.5f SE %.5f'%(25*st.mean(a),25*st.stdev(a)/len(a)**.5),'wins/losses/ties',sum(x>1.e-9 for x in a),sum(x< -1.e-9 for x in a),sum(abs(x)<=1.e-9 for x in a))

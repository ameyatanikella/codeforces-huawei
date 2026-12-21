"""Recheck each saved permutation with the supplied scorer and compare recorded fields."""
import csv,hashlib,statistics as st,sys,subprocess,os
from decimal import Decimal
from pathlib import Path
from collections import defaultdict
arms=['v27b','v28','v28b','v28c'];root=Path(os.environ['BINDIR'])/'final0'
b=Path(os.environ['BINDIR']);orders=b/'orders_final' if len(sys.argv)<2 else Path(sys.argv[1])
r=list(csv.DictReader(open('holdout.csv')));assert len(r)==100
d=defaultdict(dict)
for x in r:
 f,a=x['file'],x['arm']
 assert a in arms and a not in d[f] and x['valid']=='1' and x['exit']=='0' and x['log']==''
 o=orders/(Path(f).stem+'_'+a+'.out')
 assert hashlib.sha256(o.read_bytes()).hexdigest()==x['sha256_order']
 t=subprocess.check_output([b/'score',root/f,o],text=True)
 v=dict(y.split(': ',1)for y in t.splitlines()if ': ' in y)
 assert v['valid']=='yes' and v['points']==x['points'] and v['cost']==x['cost']+' / '+x['B']
 assert v['risk']==x['E'] and v['gain']==x['G']
 assert (float(x['time'])<5)==(int(x['under_5s'])==1)
 d[f][a]=x
assert len(d)==25 and set(d)=={p.name for p in root.glob('*.in')}

print('100 holdout orders checked')
from counts import show
for arm in arms:
 x=[float(q[arm]['points'])for q in d.values()]
 v=[float(q['v27b']['points'])for q in d.values()]
 show(arm,x,v)
 print('max wall',max(float(q[arm]['time'])for q in d.values()),'max cpu',max(float(q[arm]['cpu_s'])for q in d.values()),'max RSS',max(float(q[arm]['peak_mib'])for q in d.values()))

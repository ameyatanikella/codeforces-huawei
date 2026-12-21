from pathlib import Path
import csv,hashlib,os,sys,statistics as st,subprocess,collections
b=Path(os.environ['BINDIR'])
p=Path(sys.argv[1])if len(sys.argv)>1 else b/'external'
z=list(csv.DictReader(open('external.csv')))
assert len(z)==150
d=collections.defaultdict(dict)
for r in z:
 src=b/r['family']/r['file'];a=r['arm']
 o=p/(src.stem+'_'+a+'.out')
 assert hashlib.sha256(o.read_bytes()).hexdigest()==r['sha256_order']
 q=dict(l.split(': ',1)for l in subprocess.check_output([b/'score',src,o],text=True).splitlines()if ': 'in l)
 assert q['valid']=='yes'and q['points']==r['points']and q['gain']==r['G']and q['risk']==r['E']and q['cost']==r['cost']+' / '+r['B']
 assert r['valid']=='1'and not r['log']and r['exit']=='0'
 assert a not in d[r['file']]
 d[r['file']][a]=float(r['points'])
assert len(d)==50 and all(set(v)=={'v27b','v33b','v33c'}for v in d.values())
print('150 independently verified external outputs')
for arm in ['v27b','v33b','v33c']:
 r=[x for x in z if x['arm']==arm]
 print(arm,'max wall',max(float(x['time'])for x in r),'max CPU',max(float(x['cpu_s'])for x in r),'max MiB',max(float(x['peak_mib'])for x in r),'exceeded',sum(float(x['time'])>=5 for x in r))
 for fam in ['proxy4','proxy5']:
  print(fam,round(sum(x[arm]for f,x in d.items()if f.startswith(fam)),6),round(sum(x[arm]-x['v27b']for f,x in d.items()if f.startswith(fam)),6))

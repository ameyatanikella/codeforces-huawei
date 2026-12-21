import csv,sys,statistics as st,collections,os
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
def check(tag,full=False):
 if not (d/(tag+'.csv')).exists():return
 rows=list(csv.DictReader(open(d/(tag+'.csv'))))
 bad=[t for t in rows if float(t['points'])<=0 or int(t['cost'])>int(t['budget'])]
 if not rows:return
 ts=[float(t['time'])for t in rows]
 med=st.median(ts)
 risky=[(j,r)for j,r in enumerate(rows)if float(r['time'])<.94*med or float(r['time'])>1.085*med]
 groups=collections.Counter(r['name']for r in rows)
 print(f'{tag:<12}{len(rows):5d} rows {len(groups):2d} versions {len(bad)} invalid {min(ts):5.3f}..{max(ts):5.3f} median {med:5.3f} alerts {len(risky)}')
 if full:
  for j,r in risky[:20]:print(j,r['case'],r['name'],r['time'])
  for r in bad[:10]:print(r['case'],r['name'])
def logs(tag):
 if not (b/tag).is_dir():return
 groups=collections.defaultdict(list)
 for p in (b/tag).glob('*.log'):
  name=p.stem.split('_')[-1]
  for line in p.read_text().splitlines():
   q=line.split()
   if not q or q[0] not in ('crux','ember','plover','sextant','freeport','incline','zone','facet','toll','zipper','beacon','fence','ladder','aim','escrow','triangle','shore','hop','wincheck','shoal','spark','current','estuary','island','weft','cairn','perch','grit','eddy','veil','graft','loom','bridge','joint','twin','reply','dart','cirrus','wicket','flare','sieve','bend','tunnel','seen'):continue
   try:groups[name].append([float(v)for v in q[1:]])
   except:pass
 for k,v in sorted(groups.items()):
  print(k,len(v),*['%.6g'%st.mean(a)for a in zip(*v)])
if __name__=='__main__':
 for tag in sys.argv[1:]:
  check(tag,os.getenv('ALL'))
  if os.getenv('LOG'):logs(tag)

from pathlib import Path
import sys,csv,subprocess,os,statistics as st,concurrent.futures as cf
base=Path(os.environ.get('BINDIR','/tmp/ic22'))
rows=list(csv.DictReader(open(sys.argv[1] if len(sys.argv)>1 else 'final.csv')))
def run(r):
 with (base/r['family']/r['file']).open() as fi:
  u=float(subprocess.check_output([base/'upper',r['G']],stdin=fi,text=True))
 return [r['family'],r['file'],u,float(r['points']),u-float(r['points'])]
with cf.ThreadPoolExecutor(max_workers=min(7,int(os.environ.get('WORKERS',7)))) as e:
 tests=list(e.map(run,[r for r in rows if r['arm']=='v22']))
with open('replay-upper.csv' if len(sys.argv)>1 else 'upper.csv','w') as f:
 w=csv.writer(f);w.writerow(['family','file','upper','points','gap']);w.writerows(tests)
assert all(p[4]>=-1e-7 for p in tests)
for k in ['proxy','other','shift']:
 z=[p[4]for p in tests if p[0].startswith(k)]
 print(k,len(z),round(min(z),4), round(st.median(z),5),round(25*st.mean(z),4),round(max(z),4),sum(x<.01 for x in z))

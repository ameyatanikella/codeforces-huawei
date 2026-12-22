# fast3a's reference: the same search as Crowd with 1.37 times the steps
import csv,glob,os,subprocess as sp,re,sys
from concurrent.futures import ThreadPoolExecutor
from btune import H,SC
f=H+'fast3ref.csv';done={r[0] for r in csv.reader(open(f))} if os.path.exists(f) else set()
cases=[c for x in sys.argv[1].split(',') for c in sorted(glob.glob('/Users/ameya/Downloads/files/bin/cf_local/cases/'+x)) if os.path.basename(c) not in done]
def run(c):
    o=SC+'fr_'+os.path.basename(c);p=sp.run([H+'g_crowd'],stdin=open(c),capture_output=True,env=dict(os.environ,ROUTE_TL='1.726'));open(o,'wb').write(p.stdout)
    v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;os.unlink(o);m=re.search(r'points: (\S+)',v);return os.path.basename(c),'fast3a',0,float(m[1]) if 'valid: yes' in v else -1
with ThreadPoolExecutor(int(sys.argv[2])) as ex,open(f,'a') as h:
    w=csv.writer(h)
    for r in ex.map(run,cases):w.writerow(r);h.flush()
print(len(cases),'new')

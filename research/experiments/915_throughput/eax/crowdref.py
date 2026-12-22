import csv,glob,os,subprocess as sp,re,sys
from concurrent.futures import ThreadPoolExecutor
from btune import ref,H,SC
g=sys.argv[1];cases=[c for x in g.split(',') for c in sorted(glob.glob('/Users/ameya/Downloads/files/bin/cf_local/cases/'+x)) if os.path.basename(c) not in ref]
def run(c):
    o=SC+'cr_'+os.path.basename(c);p=sp.run([H+'g_crowd'],stdin=open(c),capture_output=True,env=dict(os.environ,ROUTE_TL='1.26'));open(o,'wb').write(p.stdout)
    v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;os.unlink(o);m=re.search(r'points: (\S+)',v);return os.path.basename(c),'crowd',1,float(m[1]) if 'valid: yes' in v else -1
with ThreadPoolExecutor(14) as ex,open(H+'crowdref.csv','a') as h:
    w=csv.writer(h)
    for r in ex.map(run,cases):w.writerow(r);h.flush()
print(len(cases))

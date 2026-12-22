#!/usr/bin/env python3
"""wtest.py OUT WORKERS CASEGLOB SEEDDIR "name|BIN|K=V .." ... : arms started from saved beam routes (INIT), compared with Crowd's reference"""
import sys,os,glob,re,csv,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
from btune import table,E,SC
out,W,g,sd,*arms=sys.argv[1:];arms=[(a+'||').split('|')[:3] for a in arms];f=E+out+'.csv'
done={(r[1],r[0]) for r in csv.reader(open(f))} if os.path.exists(f) else set()
cases=[c for x in g.split(',') for c in sorted(glob.glob('/Users/ameya/Downloads/files/bin/cf_local/cases/'+x))]
def run(j):
    c,(n,b,k)=j;e=dict(os.environ,**dict(x.split('=') for x in k.split()));s=E+sd+'/'+os.path.basename(c)[:-3]+'.r'
    if 'F0' in e:e['INIT']=s
    o=f'{SC}{out}_{n}_{os.path.basename(c)}';p=sp.run([E+b],stdin=open(c),capture_output=True,env=e);open(o,'wb').write(p.stdout);v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;os.unlink(o)
    m=re.search(r'points: (\S+)',v);return os.path.basename(c),n,float(m[1]) if m and 'valid: yes' in v else -1.,0
with ThreadPoolExecutor(int(W)) as ex,open(f,'a') as h:
    w=csv.writer(h)
    for r in ex.map(run,[(c,a) for c in cases for a in arms if (a[0],os.path.basename(c)) not in done]):w.writerow(r);h.flush()
table(out,[a[0] for a in arms])

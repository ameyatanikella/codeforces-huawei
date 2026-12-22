# longref.py OUT WORKERS CASEGLOB "name|BIN|K=V .." : long runs for best known values, routes kept in long/
import sys,os,glob,re,csv,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
out,W,g,*arms=sys.argv[1:];arms=[a.split('|') for a in arms];E='/Users/ameya/Downloads/files/research/experiments/915_throughput/eax/';f=E+out+'.csv';os.makedirs(E+'long',exist_ok=True)
done={(r[1],r[0]) for r in csv.reader(open(f))} if os.path.exists(f) else set()
cases=[c for x in g.split(',') for c in sorted(glob.glob('/Users/ameya/Downloads/files/bin/cf_local/cases/'+x))]
def run(j):
    c,(n,b,k)=j;e=dict(os.environ,**dict(x.split('=') for x in k.split()));o=f'{E}long/{os.path.basename(c)[:-3]}.{n}'
    p=sp.run([E+b],stdin=open(c),capture_output=True,env=e);open(o,'wb').write(p.stdout);v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout
    m=re.search(r'points: (\S+)',v);return os.path.basename(c),n,float(m[1]) if m and 'valid: yes' in v else -1.,0
with ThreadPoolExecutor(int(W)) as ex,open(f,'a') as h:
    w=csv.writer(h)
    for r in ex.map(run,[(c,a) for c in cases for a in arms if (a[0],os.path.basename(c)) not in done]):w.writerow(r);h.flush()
print('done')

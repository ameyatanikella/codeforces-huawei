# utest.py DIR WORKERS BIN "name|K=V .." ... : merge the routes of DIR/case.all, compare with the best of them
import sys,os,glob,re,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
d,W,b,*arms=sys.argv[1:];arms=[a.split('|') for a in arms];C='/Users/ameya/Downloads/files/bin/cf_local/cases/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/bt/'
def score(c,o):
    v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;m=re.search(r'points: (\S+)',v);return float(m[1]) if 'valid: yes' in v else -1
def run(j):
    f,(n,k)=j;x=os.path.basename(f)[:-4];c=next(iter(glob.glob(C+'*/'+x+'.in')));o=f'{SC}u_{n}_{x}'
    e=dict(os.environ,UNION=f,**dict(q.split('=') for q in k.split()));MR=int(e.get('MR',99))
    p=sp.run([b,c,'/dev/null'],capture_output=True,env=e);open(o,'wb').write(p.stdout);y=score(c,o);t=p.stderr.decode()
    ls=open(f).read().strip().split('\n')[:MR];bb=-1
    for l in ls[:1]:open(o,'w').write(l);bb=max(bb,score(c,o))
    dg=re.search(r'agent (\S+)',t);ins=re.search(r'total (\S+)',t);return x,n,bb,y,dg[1] if dg else '?',ins[1] if ins else '?'
fs=sorted(glob.glob(d+'/*.all'));T={}
with ThreadPoolExecutor(int(W)) as ex:R=list(ex.map(run,[(f,a) for f in fs for a in arms]))
for x in sorted({r[0] for r in R}):
    q=[r for r in R if r[0]==x];print(x,f'best input {q[0][2]:.4f} |',' '.join(f'{r[1]} {r[3]-r[2]:+.4f} (links {r[4]}, {r[5]})' for r in q))
for a in arms:
    z=[r[3]-r[2] for r in R if r[1]==a[0] and r[3]>0];print(a[0],'mean change %+.4f per case, better on %d/%d, no route %d'%(sum(z)/max(1,len(z)),sum(v>1e-6 for v in z),len(z),sum(r[3]<=0 for r in R if r[1]==a[0])))

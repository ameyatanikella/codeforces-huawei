#!/usr/bin/env python3
"""btune.py OUT WORKERS CASEGLOB "name|BIN|K=V K=V" ... : beam settings on many cases; prints the mean difference to Crowd's full run (gd1.csv) and to the first arm"""
import sys,os,glob,re,csv,subprocess as sp,collections
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';E=H+'eax/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/bt/';os.makedirs(SC,exist_ok=True)
ref=collections.defaultdict(list)
for f in ('gd1.csv','crowdref.csv'):
    if os.path.exists(H+f):
        for c,a,s,y in csv.reader(open(H+f)):
            if a=='crowd' and float(y)>0:ref[c].append(float(y))
ref={c:sum(v)/len(v) for c,v in ref.items()}
def table(out,order):
    d=collections.defaultdict(dict);I=collections.defaultdict(list)
    for c,a,y,ins in csv.reader(open(E+out+'.csv')):d[a][c]=float(y);I[a].append(float(ins))
    def st(m):
        n=len(m);x=sum(m)/n;return x,(sum((z-x)**2 for z in m)/max(1,n-1)/n)**.5
    f=d[order[0]]
    for a in order:
        q=d[a];bad=sum(y<=0 for y in q.values());m=[q[c]-ref[c] for c in q if c in ref and q[c]>0];w=[q[c]-f[c] for c in q if c in f and q[c]>0 and f[c]>0]
        s=f'{a:16s}'
        if m:x,e=st(m);s+=f' vs Crowd {25*x:+6.2f}±{25*e:.2f} per 25 (better on {sum(z>0 for z in m)}/{len(m)})'
        x,e=st(w);s+=f' | vs first {25*x:+6.2f}±{25*e:.2f} | instr {sum(I[a])/len(I[a]):.2e}'+(f' INVALID {bad}' if bad else '')
        print(s)
if __name__=='__main__':
    out,W,g,*arms=sys.argv[1:];arms=[(a+'||').split('|')[:3] for a in arms];f=E+out+'.csv'
    done={(r[1],r[0]) for r in csv.reader(open(f))} if os.path.exists(f) else set()
    cases=[c for x in g.split(',') for c in sorted(glob.glob('/Users/ameya/Downloads/files/bin/cf_local/cases/'+x))]
    def run(j):
        c,(n,b,k)=j;e=dict(os.environ,**dict(x.split('=') for x in k.split()));o=f'{SC}{out}_{n}_{os.path.basename(c)}'
        p=sp.run([E+b,c,'/dev/null'],capture_output=True,env=e);open(o,'wb').write(p.stdout);v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;os.unlink(o)
        m=re.search(r'points: (\S+)',v);t=p.stderr.decode();i=sum(float(x) for x in re.findall(r'(?:guide|beam|total) (\d\S*e\S+)',t))
        return os.path.basename(c),n,float(m[1]) if m and 'valid: yes' in v else -1.,i
    with ThreadPoolExecutor(int(W)) as ex,open(f,'a') as h:
        w=csv.writer(h)
        for r in ex.map(run,[(c,a) for c in cases for a in arms if (a[0],os.path.basename(c)) not in done]):w.writerow(r);h.flush()
    table(out,[a[0] for a in arms])

#!/usr/bin/env python3
"""arms.py OUT FAMS PANELS SEEDS WORKERS "name|BIN|TUNE|TL" ...  paired A/B on the same cases and seeds; first arm = reference."""
import sys,os,glob,re,csv,subprocess as sp,threading,math,collections
from concurrent.futures import ThreadPoolExecutor
C='/Users/ameya/Downloads/files/bin/cf_local/cases/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/arms/';os.makedirs(SC,exist_ok=True)
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/'
def report(out):
    d=collections.defaultdict(dict);order=[]
    for r in csv.reader(open(out+'.csv')):
        if r[0]=='case':continue
        if r[1] not in order:order.append(r[1])
        d[r[1]][r[0],r[2]]=float(r[3])
    order.sort(key=lambda a:0 if a==open(out+'.ref').read() else 1);ref=order[0]
    fam=lambda k:k[0].split('/')[1][:3]
    fams=sorted({fam(k) for k in d[ref]});print('arm'.ljust(9),' '.join(f.rjust(13) for f in fams),'   sum±se')
    for a in order[1:]:
        o=[];T=V=0
        for f in fams:
            by=collections.defaultdict(list)
            for k,y in d[a].items():
                if fam(k)==f and k in d[ref]:by[k[0]].append(y-d[ref][k])
            m=[sum(v)/len(v) for v in by.values()];n=len(m)
            if n<2:o.append(' '*13);continue
            x=sum(m)/n;se=(sum((q-x)**2 for q in m)/(n-1)/n)**.5;T+=x;V+=se*se;o.append(f'{x:+.3f}±{se:.3f}')
        print(a.ljust(9),' '.join(z.rjust(13) for z in o),f'  {T:+.3f}±{V**.5:.3f}')
if __name__=='__main__':
    if len(sys.argv)==2: report(sys.argv[1]);sys.exit()
    out,fams,panels,seeds,W,*arms=sys.argv[1:]
    os.chdir(H);arms=[(a+'|||').split('|')[:4] for a in arms];open(out+'.ref','w').write(arms[0][0])
    allf=['p%02d'%i for i in range(1,26)] if fams=='all' else fams.split(',')
    cases=[c for f in allf for p in panels.split(',') for c in sorted(glob.glob(C+(p if ':' not in p else p.split(':')[0])+'/'+f+(('_s0['+p.split(':')[1]+']_*.in') if ':' in p else '_*.in')))]
    jobs=[(c,a,s) for s in range(int(seeds)) for c in cases for a in arms]
    def run(j):
        c,(n,b,t,tl),s=j;e=dict(os.environ,ROUTE_TL=tl or '1.25',ROUTE_RNG=str(7001+s*911),TUNE=t)
        p=sp.run([b or './g_tune5'],stdin=open(c),capture_output=True,env=e)
        o=f'{SC}{out}_{threading.get_ident()}.out';open(o,'wb').write(p.stdout)
        m=re.search(r'points: (\S+)',(q:=sp.run([H+'../../../bin/scorer',c,o],capture_output=True,text=True).stdout))
        return os.path.relpath(c,C),n,s,float(m[1]) if m and 'valid: yes' in q else -1.
    with open(out+'.csv','w') as h,ThreadPoolExecutor(int(W)) as ex:
        w=csv.writer(h);w.writerow(['case','arm','seed','points'])
        for r in ex.map(run,jobs):w.writerow(r);h.flush()
    report(out)

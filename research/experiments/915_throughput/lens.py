import subprocess as sp,os,re,glob,sys,csv
from concurrent.futures import ThreadPoolExecutor
S='/private/tmp/claude-501/s/648241982013/scratchpad/n_'
sib,out=sys.argv[1:3]
cs=sorted(glob.glob(f'/Users/ameya/Downloads/files/bin/cf_local/cases/riffle6915/p*_s0{sib}*.in'))
jobs=[(f,l,q) for f in cs for l in (.06,.12,.25,.5,1.0) for q in range(8 if l<1 else 4)]
def go(j):
    f,l,q=j;o=S+f'{os.path.basename(f)[:-3]}_{l}_{q}'
    p=sp.run(['./base_i'],stdin=open(f),capture_output=True,env=dict(os.environ,ROUTE_TL=str(l),ROUTE_RNG=str(500+q)));open(o,'wb').write(p.stdout)
    return os.path.basename(f)[:3],l,q,float(re.search(r'points: (\S+)',sp.run(['/Users/ameya/Downloads/files/bin/scorer',f,o],capture_output=True,text=True).stdout)[1])
with ThreadPoolExecutor(6) as P,open(out,'w') as h:
    w=csv.writer(h);w.writerow(['case','len','seed','points'])
    for r in P.map(go,jobs):w.writerow(r);h.flush()

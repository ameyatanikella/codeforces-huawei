# seeds.py OUTDIR TL SEEDS WORKERS CASEGLOB : independent Crowd runs, all routes of a case in one file (best first)
import sys,os,glob,re,subprocess as sp,collections
from concurrent.futures import ThreadPoolExecutor
d,tl,S,W,g=sys.argv[1:6];E='/Users/ameya/Downloads/files/research/experiments/915_throughput/eax/';os.makedirs(E+d,exist_ok=True)
cs=[c for x in g.split(',') for c in sorted(glob.glob('/Users/ameya/Downloads/files/bin/cf_local/cases/'+x))]
def run(j):
    c,s=j;b=os.path.basename(c)[:-3];o=f'{E}{d}/{b}.{s}'
    if not os.path.exists(o):open(o,'wb').write(sp.run([E+'g_crowd'],stdin=open(c),capture_output=True,env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=str(1000*s+7))).stdout)
    v=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout;m=re.search(r'points: (\S+)',v);return b,float(m[1]) if 'valid: yes' in v else -1,o
r=collections.defaultdict(list)
with ThreadPoolExecutor(int(W)) as ex:
    for b,p,o in ex.map(run,[(c,s) for c in cs for s in range(1,int(S)+1)]):r[b].append((p,o))
for b,v in r.items():
    v.sort(reverse=True);open(f'{E}{d}/{b}.all','w').write(''.join(' '.join(open(o).read().split())+'\n' for p,o in v if p>0))
    print(b,'best %.4f mean %.4f'%(v[0][0],sum(p for p,o in v)/len(v)),'distinct',len({round(p,6) for p,o in v}))

"""band.py CASE SEEDS WORKERS W1,W2,.. [TLSCALES]: rerun Crowd with every agent held within +-W of a finished route; scores on the original case"""
import sys,os,subprocess as sp,re,random
from concurrent.futures import ThreadPoolExecutor
T='/private/tmp/claude-501/s/648241982013/scratchpad/band/';os.makedirs(T,exist_ok=True);D='/Users/ameya/Downloads/files/research/experiments/915_throughput/sim/bin/'
def run(case,seed,scale=1.,v='memo915crowd'):
    return sp.run([D+v],stdin=open(case),capture_output=True,env=dict(os.environ,ROUTE_RNG=str(seed),SIMRATE=str(5.3e9*scale)),timeout=300).stdout
def score(case,out,tag):
    o=f'{T}{os.getpid()}_{tag}.out';open(o,'wb').write(out);s=sp.run(['/Users/ameya/Downloads/files/bin/scorer',case,o],capture_output=True,text=True).stdout
    m=re.search(r'points: (\S+)',s);return float(m[1]) if m and 'valid: yes' in s else -1.
def narrowed(case,route,w,name):
    t=open(case).read().split('\n');t=t if t[-1] else t[:-1];n=int(t[0].split()[0]);pos={u:i+1 for i,u in enumerate(route)};head=t[:-n];win=[tuple(map(int,x.split())) for x in t[-n:]]
    new=[f'{max(l,pos[i+1]-w)} {min(r,pos[i+1]+w)}' for i,(l,r) in enumerate(win)];p=f'{T}{name}_w{w}.in';open(p,'w').write('\n'.join(head+new)+'\n');return p
if __name__=='__main__':
    case=sys.argv[1];S=int(sys.argv[2]);W=int(sys.argv[3]);ws=[int(x) for x in sys.argv[4].split(',')];name=os.path.basename(case)[:-3]
    with ThreadPoolExecutor(W) as ex:
        R=list(ex.map(lambda s:run(case,100+s*17),range(S)));Y=[score(case,r,f'a{i}') for i,r in enumerate(R)]
        o=sorted(range(S),key=lambda i:Y[i]);print(name,'full runs',' '.join('%.3f'%Y[i] for i in o),'mean %.4f'%(sum(Y)/S),flush=True)
        for lab,i in(('worst',o[0]),('median',o[S//2]),('best',o[-1])):
            route=[int(x) for x in R[i].split()];out=[]
            for w in ws:
                p=narrowed(case,route,w,f'{name}_{lab}');q=list(ex.map(lambda s:run(p,900+s*13),range(max(3,S//2))));y=[score(case,r,f'{lab}{w}_{k}') for k,r in enumerate(q)]
                out.append(f'+-{w}: mean {sum(y)/len(y)-Y[i]:+.4f} max {max(y)-Y[i]:+.4f}')
            print(f'  from {lab} {Y[i]:.4f}  '+'  '.join(out),flush=True)

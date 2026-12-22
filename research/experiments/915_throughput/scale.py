"""scale.py OUT WORKERS CASEGLOB SEEDS "name|BIN|ENV"... : several seeds per case and arm; table per type of mean and best"""
import sys,os,glob,re,csv,subprocess as sp,threading,collections,statistics as st
from concurrent.futures import ThreadPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/scale/';os.makedirs(SC,exist_ok=True)
def table(out,ref=None):
    d=collections.defaultdict(lambda:collections.defaultdict(list));arms=[]
    for c,a,s,y in csv.reader(open(H+out+'.csv')):
        if a not in arms:arms.append(a)
        if float(y)>0:d[c][a].append(float(y))
    ref=ref or arms[0];T=collections.defaultdict(lambda:collections.defaultdict(list))
    for c,q in d.items():
        k=c[:3] if c[0] in 'ABCD' and c[1:3].isdigit() else c.split('_')[0] if c[0] in 'zy' else c[:1]
        for a in arms:
            if q[a] and len(q[ref])>1:T[k][a].append((st.mean(q[a])-st.mean(q[ref]),(st.variance(q[a])/len(q[a]) if len(q[a])>1 else 0)+st.variance(q[ref])/len(q[ref]),max(q[a])-st.mean(q[ref]),st.stdev(q[a]) if len(q[a])>1 else 0))
    print('type | '+' | '.join(f'{a}: mean diff ±se, best, run sd' for a in arms))
    for k in sorted(T):print(k,'|',' | '.join(f'{st.mean(x[0] for x in T[k][a]):+.4f}±{(sum(x[1] for x in T[k][a]))**.5/len(T[k][a]):.4f} best {st.mean(x[2] for x in T[k][a]):+.3f} sd {st.mean(x[3] for x in T[k][a]):.3f}' for a in arms if T[k][a]))
    for a in arms:
        v=[x for k in T for x in T[k][a]]
        if v:print(f'all {a}: {25*st.mean(x[0] for x in v):+.2f}±{25*(sum(x[1] for x in v))**.5/len(v):.2f} per 25 such cases ({len(v)} cases)')
if __name__=='__main__':
    if len(sys.argv)<4:table(*sys.argv[1:]);sys.exit()
    out,W,g,S,*arms=sys.argv[1:];arms=[a.split('|') for a in arms];cases=[c for x in g.split(',') for c in sorted(glob.glob(x))]
    f=H+out+'.csv';done={tuple(r[:3]) for r in csv.reader(open(f))} if os.path.exists(f) else set()
    jobs=[]
    for a in arms:
        n=int(a[3]) if len(a)>3 else int(S);jobs+=[(s,c,a) for s in range(n) for c in cases if (os.path.basename(c),a[0],str(s)) not in done]
    import random as _r;_o=cases[:];_r.Random(11).shuffle(_o);_q={c:i for i,c in enumerate(_o)};jobs.sort(key=lambda j:(j[0],_q[j[1]]));names=[os.path.basename(c) for c in cases];assert len(set(names))==len(names),'two cases share a name';lock=threading.Lock();h=open(f,'a');w=csv.writer(h)
    def run(j):
        s,c,a=j;e=dict(os.environ,ROUTE_RNG=str(9001+s*977),**dict(x.split('=',1) for x in a[2].split()))
        try:p=sp.run([H+a[1]],stdin=open(c),capture_output=True,env=e,timeout=400).stdout
        except sp.TimeoutExpired:p=b''
        o=f'{SC}{out}_{os.getpid()}_{threading.get_ident()}.out';open(o,'wb').write(p);m=re.search(r'points: (\S+)',(q:=sp.run(['/Users/ameya/Downloads/files/bin/scorer',c,o],capture_output=True,text=True).stdout))
        with lock:w.writerow([os.path.basename(c),a[0],s,float(m[1]) if m and 'valid: yes' in q else -1.]);h.flush()
    with ThreadPoolExecutor(int(W)) as ex:list(ex.map(run,jobs))
    table(out)

"""How much improvement can the next step find in an already polished answer?"""
from panel import *
tag,secs,index,*args=sys.argv[1:]
start=int(index)
arms=dict(a.split('=',1) for a in args)
folder=base/tag
folder.mkdir(exist_ok=True)
inputs=[f for f in sorted((base/'test1').glob('*.in')) if start<=int(re.search(r'_s(\d+)',f.name)[1])<start+2]
def run(job):
    f,seed,a=job
    starter=base/'trial'/f'{f.stem}.{seed}.out'
    out=folder/f'{f.stem}.{seed}.{a}.out'
    def score(out):
        s=subprocess.run([base/'scorer',f,out],capture_output=True,text=True,check=True)
        return float(dict(z.split(': ',1)for z in s.stdout.splitlines())['points'])
    orig=score(starter)
    env=dict(os.environ,ORDER=str(starter),G_CUT=secs,ROUTE_TL='.3')
    exe=os.getenv('EXE','explore')
    if exe=='meet':env['G_BAND']='1'
    env.update(dict(('G_'+k.upper(),v) for k,v in (t.split('=') for t in arms[a].split(',') if t)))
    with open(f) as inp,open(out,'w') as p:
        r=subprocess.run([base/exe],env=env,stdin=inp,stdout=p,capture_output=False,stderr=subprocess.PIPE,check=True,timeout=3)
    out.with_suffix(".log").write_bytes(r.stderr)
    res=score(out)
    assert res>=orig-1e-9,(f,a,orig,res)
    return f.stem,['v38_original','v36d'][seed],a,orig,res,res-orig
q=[(f,s,a) for f in inputs for s in (0,1) for a in arms]
random.Random(390312).shuffle(q)
with open(data/(tag+'.csv'),'w') as fp, futures.ThreadPoolExecutor(8) as pool:
    w=csv.writer(fp)
    w.writerow(['name','start','arm','before','after','delta'])
    v=collections.defaultdict(list)
    while q:
        if competing():
            time.sleep(3)
            continue
        rows=list(pool.map(run,q[:64]))
        if competing():continue
        w.writerows(rows);fp.flush()
        q=q[64:]
        for r in rows:v[r[1],r[2]].append(r[-1])
        if not len(q)%256:print(len(q),'remaining',flush=True)
for a in arms:
    print(a,*(f'{k} +{25*st.mean(u):.4f} {sum(x>1e-9 for x in u)}/{len(u)}' for (k,t),u in sorted(v.items()) if t==a))


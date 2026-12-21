# usage: paired.py OUTDIR WORKERS TL casesdir armspec...   armspec = name=binary[:ENV=VAL,ENV=VAL]
import subprocess,glob,os,sys,random,re,json,concurrent.futures as cf,time
outdir,workers,tl,casedir=sys.argv[1],int(sys.argv[2]),sys.argv[3],sys.argv[4]
arms={}
for spec in sys.argv[5:]:
    name,rest=spec.split('=',1)
    binp,_,envs=rest.partition(':')
    env={}
    for kv in filter(None,envs.split(',')):
        k,v=kv.split('=');env[k]=v
    arms[name]=(binp,env)
cases=sorted(glob.glob(casedir+'/*.in'))
os.makedirs(outdir,exist_ok=True)
jobs=[(c,a) for c in cases for a in arms]
random.Random(7).shuffle(jobs)
SC='/Users/ameya/Downloads/files/bin/scorer'
def one(job):
    c,a=job;binp,env=arms[a]
    name=os.path.basename(c)[:-3]
    e=dict(os.environ,**env)
    if tl!='default': e['ROUTE_TL']=tl
    t0=time.time()
    with open(c) as fi:
        r=subprocess.run([binp],stdin=fi,capture_output=True,text=True,env=e)
    wall=time.time()-t0
    of=f'{outdir}/{name}.{a}.out'
    open(of,'w').write(r.stdout)
    open(f'{outdir}/{name}.{a}.err','w').write(r.stderr[-20000:])
    s=subprocess.run([SC,c,of],capture_output=True,text=True).stdout
    m=re.search(r'points: ([0-9.]+)',s)
    return name,a,(float(m.group(1)) if m else 0.0),wall
with cf.ThreadPoolExecutor(workers) as ex:
    res=list(ex.map(one,jobs))
json.dump(res,open(f'{outdir}/res.json','w'))

from pathlib import Path
import os,subprocess as sp,random,sys,csv,concurrent.futures as cf,tempfile,re,statistics as st
out,root,tl,num,ss,*arms=sys.argv[1:]
def solve(x):
    p,seed,arg=x
    exe,*par=arg.split(':')
    env=dict(os.environ, ROUTE_VERBOSE='1',ROUTE_RNG=str(seed))
    if tl!='full':env['ROUTE_TL']=tl
    env.update(dict(k.split('=') for k in par))
    with open(p,'rb') as f,tempfile.NamedTemporaryFile() as g:
        q=sp.run(['./'+exe],stdin=f,stdout=g,stderr=sp.PIPE,env=env,check=True,timeout=18)
        z=sp.check_output(['./score',p,g.name],text=True)
        assert 'valid: yes' in z
        a=re.findall(r'iters=(\d+) accepted=(\d+)',q.stderr.decode())
        return (p.parent.name,p.stem,seed,arg,float(z.split('points: ')[1]),*(a or [(0,0)])[0],z.split('cost: ')[1].split(' /')[0],z.split('gain: ')[1].split()[0],z.split('risk: ')[1].split()[0])
ps=[]
for d in sorted(Path(root).glob('*')):
    if d.is_dir():
        files=sorted(d.glob('*.in'))
        if files: ps+=files[::max(1,len(files)//int(num))][:int(num)]
jobs=[(p,s,a) for p in ps for s in ss.split(',') for a in arms]
random.Random(328).shuffle(jobs)
print(len(jobs),flush=True)
with open(out+'.csv','w') as f,cf.ThreadPoolExecutor(int(os.getenv('J','10'))) as pool:
    w=csv.writer(f);w.writerow('family instance seed arm points iters accepts cost gain risk'.split())
    for row in pool.map(solve,jobs):w.writerow(row);f.flush()
sp.run(['python3','stats.py',out+'.csv',arms[0]])

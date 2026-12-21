import os,subprocess as sp,concurrent.futures,random,csv
from pathlib import Path
def job(args):
    path,seed,tl=args
    out=Path('solutions')/(path.stem+'_'+str(seed))
    with path.open() as f,out.open('w') as g:
        sp.run(['./v14'],env=dict(os.environ,ROUTE_TL=str(tl),ROUTE_RNG=str(seed)),stdin=f,stdout=g,check=True)
    res=sp.check_output(['./score',path,out],text=True)
    assert 'valid: yes' in res
    return [path.stem,seed,tl,res.split()[-1]]
if __name__=='__main__':
    Path('solutions').mkdir(exist_ok=True)
    tasks=[(path,s,t) for path in sorted(Path('dev').glob('*/*.in')) for s,t in [(201,1),(202,1),(203,1),(204,1),(205,2)]]
    random.Random(155).shuffle(tasks)
    with open('parents.csv','w') as f,concurrent.futures.ThreadPoolExecutor(6) as pool:
        w=csv.writer(f); w.writerow(['instance','seed','seconds','points'])
        for row in pool.map(job,tasks): w.writerow(row);f.flush()

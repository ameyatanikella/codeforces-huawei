from mk import *
import subprocess as sp,csv,statistics as st,os,random,tempfile
from collections import defaultdict
def validate(x):
    path,b=x
    with path.open() as f,tempfile.NamedTemporaryFile() as out:
        r=sp.run(['./'+b],stdin=f,stdout=out,env=dict(os.environ,ROUTE_VERBOSE='1'),text=True,stderr=sp.PIPE,check=True,timeout=15)
        sc=sp.check_output(['./score',path,out.name],text=True)
        assert 'valid: yes' in sc
        return [path.parent.name,path.name,'12345',b,'default',sc.split()[-1],' | '.join(i for i in r.stderr.splitlines() if i.startswith(('arc ','anneal:','final ')))]
if __name__=='__main__':
    todo=[]
    for f in ['hard','fp']:
        for l in Path(f+'set.manifest').read_text().splitlines():
            if not l or l.startswith('#'):continue
            name,n,s,*k=l.split()
            todo.append((Path('final')/f/(name+'.in'),int(n),int(s)+31515409,k))
    with concurrent.futures.ProcessPoolExecutor(5) as ex: list(ex.map(generate,todo))
    tasks=[(q[0],b) for q in todo for b in ['v14','smoke']]
    random.Random(15119).shuffle(tasks)
    with open('confirm.csv','w') as f,concurrent.futures.ThreadPoolExecutor(5) as pool:
        w=csv.writer(f);w.writerow('suite file seed solver limit points detail'.split())
        for row in pool.map(validate,tasks):w.writerow(row);f.flush()

from pathlib import Path
import sys,concurrent.futures
import gen_param as gp
def generate(item):
    dest,n,seed,k=item
    dest.parent.mkdir(exist_ok=True,parents=True)
    dest.write_text(gp.make(n,str(seed),gp.parse(k)))
if __name__=='__main__':
    jobs=[]
    for root,offset in [('dev',16902101),('hold',23810703)]:
        for fam in ['hard','fp']:
            for l in Path(fam+'set.manifest').read_text().splitlines():
                if not l or l.startswith('#'):continue
                name,n,s,*k=l.split()
                jobs.append((Path(root)/fam/(name+'.in'),int(n),int(s)+offset,k))
    with concurrent.futures.ProcessPoolExecutor(6) as pool: list(pool.map(generate,jobs))

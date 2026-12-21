"""A strict score barrier that changing nine directed junctions can cross."""
from pathlib import Path
import itertools,collections,os,subprocess
def build():
 n=10;base=tuple(range(1,n+1));choices=[]
 for middle in itertools.permutations(range(2,n)):
    p=(1,*middle,n)
    heads={a:b-1 for a,b in itertools.pairwise(p)}
    tour=[];x=1
    while x not in tour:tour.append(x);x=heads[x]
    if len(tour)!=9 or min(abs(a-b)for a,b in itertools.pairwise(p))<2:continue
    # Prefer high-order interleaving with no two neighboring blocks lumped.
    ds=[]
    for i,v in enumerate(middle):ds.append(1+max([0]+[ds[j]for j in range(i)if middle[j]>v]))
    score=max(ds),sum(abs(a-b)for a,b in itertools.pairwise(p))
    choices.append((score,p,tour))
 key,order,cuts=max(choices)
 straight=set(itertools.pairwise(base));target=set(itertools.pairwise(order))
 assert not target&straight and len(target)==len(straight)==9
 assert (n-2)*64<(n-1)*60
 def weight(a,b):return 60 if (a,b)in straight else 64 if (a,b)in target else 0
 directory=Path('../v37/witness')
 text=['10 100 100000']+['50 10 2 3']*n
 for fn in [weight,lambda a,b:0]:text+=[' '.join(str(fn(a,b)) for b in base)for a in base]
 text+=['0','1 1']+['1 10']*(n-2)+['10 10']
 file=directory/'nine.in';file.write_text('\n'.join(text)+'\n')
 maximum=0;loser=None;count=0
 for items in itertools.permutations(range(2,10)):
    p=(1,*items,10)
    if p in (order,base):continue
    total=sum(weight(a,b)for a,b in itertools.pairwise(p))
    count+=1
    if total>maximum:maximum=total;loser=p
 print('Single cycles without adjacent-number steps',len(choices),'descending width',key[0],'cuts',cuts,'other legal paths',count,'highest competitor',maximum)
 assert maximum<540
 for name,q in [('start',base),('alternative',loser),('best',order)]:
    out=directory/('nine_'+name+'.out');out.write_text(' '.join(map(str,q))+'\n')
    p=subprocess.run([Path(os.environ['D'])/'score',file,out],check=True,capture_output=True,text=True)
    print(name,*q,p.stdout.strip().splitlines()[-1])
if __name__=='__main__':build()

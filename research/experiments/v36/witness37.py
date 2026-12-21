"""Find a strict barrier to the unbounded single rotations, two-sided moves and block exchanges."""
import itertools as it,sys
from pathlib import Path
def direct(p):
    n=len(p)
    for a,b,c in it.combinations(range(n+1),3):
        yield p[:a]+p[b:c]+p[a:b]+p[c:]
        for d in range(c+1,n+1):
            yield p[:a]+p[c:d]+p[b:c]+p[a:b]+p[d:]
            for e in range(d+1,n+1):
                yield p[:a]+p[b:c]+p[a:b]+p[d:e]+p[c:d]+p[e:]

def tilings(p,i):
    if i>=len(p):yield ()
    else:
        for q in tilings(p,i+1):yield p[i:i+1]+q
        for a in range(i+1,min(i+5,len(p))):
            for j in range(a+1,len(p)+1):
                for q in tilings(p,j):yield p[a:j]+p[i:a]+q

def find():
    for n in range(7,10):
        p=tuple(range(n));allmoves=set(direct(p))
        vals={};sz=0
        for b in range(1,4):
            for q in tilings(p[:-b],0):
                target=p[-b:]+q
                if b!=1:continue
                if sum(v!=u+1 for u,v in it.pairwise(target))<n-2:continue
                a=set(it.pairwise(p));z=set(it.pairwise(target))
                if a&z:continue
                def score(x):return sum(60 if e in a else 54 if e==target[:2] else 64 if e in z else 0 for e in it.pairwise(x))
                high=max(map(score,allmoves))
                if high>=score(p):continue
                print('n',n,'initial',p,'anchor',b,'proposed',target,'states',len(allmoves),'scores',score(p),high,score(target))
                allscores=list(map(score,it.permutations(p)))
                assert max(allscores)==score(target) and allscores.count(score(target))==1
                print('Unique optimum among',len(allscores))
                return n,p,target,score
    raise ValueError('no example')
def save():
    n,p,target,score=find()
    body=[f'{n} 100 100000','50 10 2 3\n'*n]
    for k in [score, lambda a:0]:
        body.extend(' '.join(map(str,(k([a,b]) for b in p)))for a in p)
    body+=['0',f'1 {n}\n'*n]
    out=Path('../v37/witness');out.mkdir(exist_ok=True)
    (out/'cross.in').write_text('\n'.join(t.rstrip()for t in body)+'\n')
    for name,a in [('start',p),('proposal',target),('direct',max(sorted(set(direct(p))),key=score))]:
        (out/(name+'.out')).write_text(' '.join(str(i+1)for i in a)+'\n')
if __name__=='__main__':save()

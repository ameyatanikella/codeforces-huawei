"""How much of a positive change can leave separated stretches in place?"""
from collections import defaultdict, Counter
import csv,os,itertools,statistics as st
from pathlib import Path

def support(p):
    lo=min(p)
    atoms=[list(a) for d,a in itertools.groupby(enumerate(p,lo),lambda iv:iv[1]-iv[0])]
    stable=[len(a)for a in atoms if a[0][0]==a[0][1]]
    moving=[len(a)for a in atoms if a[0][0]!=a[0][1]]
    primary=list(itertools.chain.from_iterable([i for i,v in a] for a in atoms if a[0][0]!=a[0][1]))
    assert sorted(p)==list(range(lo,lo+len(p)))
    walked=max(abs(i-v)for i,v in enumerate(p,lo))
    return dict(atoms=len(atoms),breaks=len(stable),moving=len(moving),span=len(p),fixed=sum(stable),
                jobs=sum(moving),longest=max(moving),ones=sum(x==1 for x in moving),largest=max(stable,default=0),
                first_gap=primary[0],last=primary[-1],travel=walked)
def records():
    D=Path(os.environ['D']);files=defaultdict(list)
    for r in csv.DictReader(open('mentor1.csv')):
        if r['arm']=='ordinary':files[r['file']].append(r)
    total=0
    for name,v in sorted(files.items()):
        candidates=[]
        for line in (D/'tutor'/(name+'.paths')).read_text().splitlines():
            freq,n,*p=map(int,line.split());a=support(p)
            assert len(p)==n
            candidates.append((freq,min(p),min(p)+n,a))
        for r in v:
            expected=tuple(int(float(r[k]))for k in ('freq','left','right','span'))
            while candidates:
                freq,left,right,a=candidates.pop(0)
                if (freq,left,right,a['travel'])==expected:break
            else:raise ValueError((name,expected))
            assert left==a['first_gap'] and right==a['last']+1
            assert a['atoms']==int(float(r['cuts']))+1-(left!=0)-(right!=int(float(r['n'])))
            total+=1
            yield dict(file=name,count=freq,gain=float(r['gain']),**a)
    assert total==646,total
if __name__=='__main__':
    rows=list(records())
    with open('cfstat/support120.csv','w',newline='') as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    print('set N weight span jobs fixed atoms moving largestGap cover(k=6/8/10/12/16) coverJobs10')
    for key,view in [('all',rows),('separated',[r for r in rows if r['breaks']]),('adjacent',[r for r in rows if not r['breaks']]),
                     ('big',[r for r in rows if r['span']>50]),('rare',[r for r in rows if r['count']<3])]:
        total=sum(r['gain']for r in view)
        mean=lambda fun:round(sum(fun(r)*r['gain']for r in view)/total,4)
        print(key,len(view),round(total/sum(q['gain']for q in rows),4),*[mean(lambda r:r[k])for k in ('span','jobs','fixed','atoms','moving','largest')],
              *[mean(lambda r:r['moving']<=m)for m in (6,8,10,12,16)],mean(lambda r:r['jobs']<=10))

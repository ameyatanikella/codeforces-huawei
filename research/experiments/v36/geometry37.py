"""Report the shape and joint gain of replayed profitable changes of ordering."""
from pathlib import Path
from collections import Counter,defaultdict
import statistics as st,csv,os
D=Path(os.environ['D']);E=Path('../v37')
def load():
    catalog=defaultdict(list)
    for t in csv.DictReader((E/'coverage.csv').open()):
        if [t[k] for k in ('tracks','style','exact')]==['5','2','0']:
            catalog[t['file']].append(t)
    for name,rows in catalog.items():
        data=[list(map(int,line.split()))for line in (D/'tutor'/(name+'.paths')).read_text().splitlines()]
        # A d.p. replay skips nonpositive edits. Match in both directions.
        # Equal forward and reverse indices imply the matching is unique.
        latest=[]
        i=len(data)-1
        for row in reversed(rows):
            while (data[i][0],min(data[i][2:]),data[i][1])!=tuple(int(row[k])for k in ('freq','left','span')):i-=1
            latest.append(i);i-=1
        i=0
        for row in rows:
            while any(int(row[k])!=v for k,v in [('freq',data[i][0]),('left',min(data[i][2:])),('span',data[i][1])]):i+=1
            assert latest.pop()==i
            x=data[i][2:];i+=1
            assert len(x)==len(set(x))==max(x)-min(x)+1
            a=min(x)
            x=[t-a for t in x];xr=[0]*len(x)
            for j,t in enumerate(x):xr[t]=j
            p=[j for j,t in enumerate(x)if not j or x[j-1]+1!=t]+[len(x)]
            sizes=[j-k for k,j in zip(p,p[1:])]
            perm=[x[j] for j in p[:-1]]
            assert len(perm)==int(row['pieces'])
            perm=[sorted(perm).index(v) for v in perm]
            yield name,i-1,float(row['gain']),x,perm,sizes
def diagnose(data):
    to=E/'geometry.csv'
    rows=[]
    for name,i,w,x,z,sz in data:
        lengths=sorted(sz,reverse=True)
        n=len(x)
        width=max(abs(t-i) for i,t in enumerate(x))
        cross=0;last=0;flight=0
        for j,t in enumerate(x):
            cross+=(t>j)-(x.index(j)<j)
            flight=max(flight,cross)
        f=[-1]*(len(z)+1)
        for a,b in zip([0]+[v+1 for v in z],z+[len(z)]):f[a]=b
        parts=[];marked=set()
        for a in range(len(f)):
            if a in marked:continue
            j=0
            while a not in marked:
                j+=1;marked.add(a);a=f[a]
            parts.append(j)
        parts.sort(reverse=True)
        degree=sum(a!=j for j,a in enumerate(x))
        rows.append(dict(case=name,index=i,weight=w,span=n,broken=len(z)+1,links=','.join(map(str,z)),sizes=','.join(map(str,sz)),width=width,flight=flight,moved=degree,top2=n-sum(lengths[:2]),top3=n-sum(lengths[:3]),single=lengths.count(1),circuits=len(parts),longsolo=parts[0],under4=sum(k<=4 for k in parts),middle=sum(abs(a-j)<=4 for j,a in enumerate(x))))
    with to.open('w',newline='')as f:
        d=csv.DictWriter(f,fieldnames=list(rows[0]));d.writeheader();d.writerows(rows)
    w=sum(r['weight'] for r in rows)
    for feat in ['span','broken','width','flight','top2','top3','single','circuits','longsolo','under4']:
        cum=0;ans=[]
        for v,y in sorted((r[feat],r['weight'])for r in rows):
            cum+=y
            while len(ans)<9 and 10*cum/w>=len(ans)+1:ans.append(v)
        print(feat,*ans)
    print('Largest intervals, by apparent gain',round(w,4),len(rows))
    for r in sorted(rows,key=lambda r:-r['weight'])[:7]:
        print(r['case'],r['index'],round(r['weight'],4),r['span'],r['broken'],r['flight'],r['circuits'],r['longsolo'],r['sizes'][:69])
if __name__=='__main__':diagnose(load())

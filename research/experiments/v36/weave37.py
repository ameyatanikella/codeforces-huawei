"""Find the minimum number of monotonically ordered queues that can cover a recorded move."""
from pathlib import Path
import csv,os,bisect,statistics as st,collections as co
D=Path(os.environ['D'])
def piles(q):
    ends=[];sizes=[]
    for u in q:
        i=bisect.bisect_left(ends,-u)
        if i==len(ends):ends.append(-u);sizes.append(0)
        else:ends[i]=-u
        sizes[i]+=1
    return sizes
def cost(q):
    back=[0]*len(q)
    for i,a in enumerate(q):back[a]=i
    m=1+sum(a>b for a,b in zip(back,back[1:]))
    n=1+sum(a>b for a,b in zip(q,q[1:]))
    import math
    return len(piles(q)),min(m,n),min(math.prod(z+1 for z in piles(v))for v in (q,back))
def geometry(t):
    n=len(t)//2
    ref={x:i for i,x in enumerate(t[:n])}
    r=[ref[x]for x in t[n:]]
    a=next(i for i,x in enumerate(r)if i!=x)
    b=max(i for i,x in enumerate(r)if i!=x)+1
    r=r[a:b]
    z=[v for i,v in enumerate(r) if not i or r[i-1]+1!=v]
    base={v:i for i,v in enumerate(sorted(z))}
    q=[base[v] for v in z]
    return len(r),len(q),*cost(q),cost([v-a for v in r])[-1]
def main():
    stats=co.defaultdict(list)
    with open('../v37/weave.csv','w',newline='')as dst:
        w=csv.writer(dst);w.writerow('file delta span runs min_tracks contiguous cells raw_cells'.split())
        for file in sorted((D/'traces').glob('*.log')):
            for line in file.read_text().splitlines():
                fields=line.split()
                if not fields or fields[0]!='WIN':continue
                params=[float(fields[5]),*geometry(list(map(int,fields[6:])))]
                w.writerow([file.stem,*params])
                stats[file.stem.split('_')[-1]].append(params)
    for name,items in stats.items():
        def weighted(i,t):return round(sum(x[0]for x in items if x[i]<=t)/sum(x[0]for x in items),3)
        print(name,len(items),'median',*[round(st.median(v),3) for v in zip(*items)])
        for k in [2,3,4,5,6]:
            print(k,'queue,contig,cell limit',weighted(3,k),weighted(4,k),weighted(5,4**(k+1)))
if __name__=='__main__':main()

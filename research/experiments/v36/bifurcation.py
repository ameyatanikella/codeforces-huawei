"""Can an adjacency absent now be recovered by one stable binary partition?"""
from support_length import D,inverse
import struct, bisect, csv, statistics as st, random
from collections import defaultdict

def count(p,ref):
    return sum(ref[a]+1==ref[b]for a,b in zip(p,p[1:]))

def measure(path,rng):
    z=path.name.split('_thermalpath')[0]
    n=int(z.split('_N')[1]);profile=int(z.split('_')[1])
    if n<200:return
    other=path.with_name(path.stem+':ROUTE_RNG=93871.bin')
    if profile%2:path,other=other,path
    answer=[int(v)-1 for v in other.with_suffix('.out').read_text().split()]
    target=inverse(answer)
    layout=struct.Struct('<'+str(n)+'h')
    ticks=[float(s.split()[2])for s in path.with_suffix('.err').open()if s.startswith('EPOCH ')]
    with path.open('rb')as f:
        for t in [.21,.44,.63,.83]:
            k=bisect.bisect_left(ticks,t)
            if k>=len(ticks)or k<8:continue
            past=[]
            for h in range(k,max(-1,k-129),-8):
                f.seek(h*layout.size)
                seq=layout.unpack(f.read(layout.size))
                if h==k:p=seq;now=inverse(p)
                else:past.append(inverse(seq))
            for u,v in zip(answer,answer[1:]):
                a=now[v];b=1+now[u]
                if b<=a+2:continue
                local=p[a:b]
                def split(order):
                    return [order[j]<=order[u]for j in local]
                def val(c):
                    q=[p[a-1]] if a else []
                    q+=[j for j,i in zip(local,c) if i]+[j for j,i in zip(local,c)if not i]
                    if b<n:q+=[p[b]]
                    return count(q,target)
                def runs(c):
                    return sum(j and not i for i,j in zip(c,c[1:]))
                hits=[q for q in past if q[u]+1==q[v]]
                c=split(target);s=runs(c)
                assert not c[0]and c[-1] and s
                original=count(p[max(a-1,0):b+1],target)
                truth=val(c)-original
                assert truth>=1
                row=dict(profile=profile,code=z,time=t,n=b-a,seen=int(bool(hits)),need=s,gain=truth,before=original)
                if hits:
                    h=rng.choice(hits);e=split(h)
                    row.update(guess=runs(e),known=val(e)-original,hit=(c==e),count=sum(c),
                               correct0=sum(c)==sum(e),correct1=abs(sum(c)-sum(e))<=1,
                               close0=a+sum(c)-1==h[u],close1=abs(a+sum(c)-1-h[u])<=1)
                yield row

def main():
    rng=random.Random(431881)
    records=[r for p in sorted((D/'drift1').glob('*_thermalpath.bin'))for r in measure(p,rng)]
    print('target groups  n length gain seen match_rank match_1 local_rank local_1 older_net exact_partition')
    groups=defaultdict(list)
    for r in records:
        groups[r['profile'],r['time'],min(4,r['need'])].append(r)
    def stat(x):
        sub=[r for r in x if r['seen']]
        return dict(events=len(x),size=st.fmean(r['n']for r in x),ideal=st.fmean(r['gain']for r in x),coverage=len(sub)/len(x),
          **{key:st.fmean(r[key]for r in sub)if sub else 0 for key in ['close0','close1','correct0','correct1','known','hit']})
    out=[dict(profile=g,time=t,need=j,**stat(rows))for (g,t,j),rows in sorted(groups.items())]
    with open('cfstat/bifurcation.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(out[0]));w.writeheader();w.writerows(out)
    for j in [1,2,3,4]:
        print(j,*[round(u,5)for u in stat([v for v in records if min(4,v['need'])==j]).values()])
    for t in [.21,.44,.63,.83]:
        part=[v for v in records if v['time']==t]
        print(t,len(part),*[round(st.fmean(r['need']==j for r in part),4)for j in (1,2,3)],*[round(sum(r['gain']for r in part if r['need']==j)/sum(r['gain']for r in part),4)for j in (1,2,3)])
if __name__=='__main__':main()

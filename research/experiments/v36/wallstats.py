"""Do the subjects of soft-window violations need persistent help?

Measure recurring violations from one trajectory, then inspect legal final positions
on both seeds. All windows in this diagnostic are the input bounds.
"""
from reachforecast import D,unpack
import bisect,math,csv,collections as co,statistics as st
from pathlib import Path

def windows(z,n):
    path=D/z.split('_')[0]/(z+'.in')
    with path.open('rb')as f:
        f.seek(-min(16000,path.stat().st_size),2)
        cuts=[tuple(map(int,line.split()))for line in f.read().splitlines()[-n:]]
    assert len(cuts)==n and all(1<=l<=h<=n for l,h in cuts)
    return cuts

def follow(row,wins):
    return {j:(i-l if i<l else i-h)for i,j in enumerate(row,1) for l,h in (wins[j],) if not l<=i<=h}

def endpoint(path):
    seq=[int(z)-1 for z in path.with_suffix('.out').read_text().split()]
    rank=[0]*len(seq)
    for i,j in enumerate(seq,1):rank[j]=i
    return rank,[len(seq)if i==len(seq) else seq[i] for i in rank]

def probe(pair,n,z):
    win=windows(z,n)
    ends=[endpoint(k)for k in pair]
    for seed,path in enumerate(pair):
        actual,a=ends[seed];other,b=ends[1-seed]
        times=[float(v.split()[2]) for v in path.with_suffix('.err').read_text().splitlines() if v.startswith('EPOCH ')]
        # Exactly the same iteration lag for every nearby observation.
        ix=[bisect.bisect_left(times,q/100)for q in range(6,97,3)]
        sample=set(k+h for k in ix for h in (-8,-1,0,1,8))
        seen=co.Counter()
        with path.open('rb')as raw:
            import struct
            pack=struct.Struct('<'+str(n)+'h')
            rows={}
            for j in sorted(sample):
                if 0<=j<len(times):
                    raw.seek(j*pack.size);rows[j]=follow(pack.unpack(raw.read(pack.size)),win)
        for k in ix:
            if k not in rows or k-8 not in rows or k+8 not in rows:continue
            q=min(4,int(times[k]*5))
            out=dict(file=z,profile=z.split('_')[1],seed=seed,epoch=q,part=times[k],count=len(rows[k]),n=n,both=sum(x!=y for x,y in zip(a,b)))
            for group in ('immediate','long','again','persist','adjacent','excess','previous','far','at_limit','other_limit','mobile','distinct'):out[group]=0
            for j,x in rows[k].items():
                prev=rows[k-1].get(j,0)
                same=rows[k+1].get(j,0)*x>0
                limit=win[j][x>0]
                out['immediate']+=int(same)
                out['long']+=int(rows[k+8].get(j,0)*x>0)
                out['again']+=int(seen[j]>0)
                out['persist']+=int(prev*x>0)
                out['adjacent']+=int(abs(x)==1)
                out['excess']+=abs(x)
                out['previous']+=int(rows[k-8].get(j,0)*x>0)
                out['far']+=int(abs(actual[j]-limit)>=4)
                out['at_limit']+=int(actual[j]==limit)
                out['other_limit']+=int(other[j]==limit)
                out['mobile']+=abs(actual[j]-other[j])
                out['distinct']+=int(a[j]!=b[j])
                seen[j]+=1
            yield out

def main():
    data=[]
    for f in sorted((D/'drift1').glob('*_thermalpath.bin')):
        z=f.name.split('_thermalpath')[0]
        n=int(z.split('_N')[-1])
        if n<200:continue
        data.extend(probe((f,f.with_name(f.stem+':ROUTE_RNG=93871.bin')),n,z))
    with open('cfstat/wallstats.csv','w',newline='')as h:
        w=csv.DictWriter(h,list(data[0]));w.writeheader();w.writerows(data)
    keys=list(data[0])[8:]
    print('epoch snapshots total mean prob_legal',*keys,'reference_distinct')
    for q in range(5):
        sub=[v for v in data if v['epoch']==q]
        s=sum(v['count'] for v in sub)
        print(q,len(sub),s,*[round(x,4)for x in (s/len(sub),st.fmean(v['count']==0 for v in sub),*[sum(v[k]for v in sub)/s for k in keys],sum(v['count']*v['both']/v['n']for v in sub)/s)])
if __name__=='__main__':main()

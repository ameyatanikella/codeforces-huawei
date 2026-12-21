"""Development opportunity by input features rather than preliminary test identifiers."""
import bisect
import collections as co
import csv
import json
import statistics as st
from pathlib import Path
import sys
from pairedc import read_panel
from cfbench import OUT, sha
from cfbench.effects import components

def order(tag,row):
    f=OUT/'runs'/tag/(row['file']+'_'+row['arm']+'.out')
    assert sha(f)==row['sha256']
    return [int(x)-1 for x in f.read_text().split()]

def separation(a,b):
    n=len(a)
    rank=[0]*n
    for j,x in enumerate(b):
        rank[x]=j
    mx=cnt=difference=0
    open_sets=[0]*(n+1)
    for j,v in enumerate(a):
        x=rank[v]
        if x>j:
            open_sets[j]+=1;open_sets[x]-=1
    total=0
    for j in range(n):
        cnt+=open_sets[j]
        mx=max(mx,cnt);total+=cnt
    delta=[abs(j-rank[v]) for j,v in enumerate(a)]
    cuts=[j for j in range(1,n) if rank[a[j]]!=rank[a[j-1]]+1]
    lis=[]
    for v in a:
        i=bisect.bisect_left(lis,rank[v])
        if i==len(lis):lis.append(rank[v])
        else:lis[i]=rank[v]
    big=sum(v>n/8 for v in delta)
    return dict(headroom=mx,meanopen=total/n,changes=len(cuts)/n,far=big/n,displaced=1-len(lis)/n)

def get_all():
    rows=[]
    models=json.load(open('../cf_local/families_first.json'))['profiles']
    for p in (1,2):
        tag='mix0'+str(p)
        plan,table=read_panel(tag)
        arms=co.defaultdict(dict)
        for r in table:
            arms[r['file']][r['arm']]=r
        for file,t in arms.items():
            a=t['v27b'];i=int(a['profile'])
            model=models[i-1];n=model['n']
            assert model['profile']==i
            pms=model['params']
            with (OUT/'cases'/('pool'+str(p))/(file+'.in')).open() as f:
                n,l0,budget=map(int,next(f).split())
                ot,pi=[],[]
                for _ in range(n):
                    q,o,ip,_=next(f).split()
                    ot.append(int(o));pi.append(int(ip))
            O,P=sum(ot),sum(pi)
            pressure=sum(abs(o*P-pp*O) for o,pp in zip(ot,pi))/budget
            effect=lambda u,v:float(t[u]['points'])-float(t[v]['points'])
            g=components(t['v17'],t['v17q'])
            z=components(t['v27b'],t['v26b'])
            row=dict(tag=tag,file=file,identifier=i,cluster=model['slot'],n=n,density=pms['edges'],chain=pms['chain'],width=pms['win'],plant=pms['plant'],pressure=pressure,cost=float(a['cost'])/budget,quality=float(a['G'])/n,risk=float(a['E'])/n,
                    time=g[0],gain_time=g[1],cost_time=g[2],risk_time=g[3],early=effect('v17','v4'),recent=z[0],gain_recent=z[1],cost_recent=z[2],risk_recent=z[3],
                    **separation(order(tag,a),order(tag,t['v26b'])))
            rows.append(row)
    return rows

def show(rows):
    with open('cfstat/character.csv','w',newline='') as f:
        w=csv.DictWriter(f,list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    eligible=[r for r in rows if r['n']>=200]
    keys='n density width pressure time gain_time cost_time risk_time recent headroom meanopen changes far displaced'.split()
    print('group count',*keys)
    for k in ['early','time','density','width','pressure','changes','meanopen']:
        t=sorted(eligible,key=lambda r:r[k])
        for j,g in enumerate([t[:len(t)//4],t[-len(t)//4:]]):
            print(k+str(j),len(g), *[round(st.fmean(r[x]for r in g),4)for x in keys])
    print('feature | prediction-time prediction-early prediction-recent')
    for k in ('n','width','quality','chain','pressure','density','headroom','meanopen','changes','far','displaced'):
        print(k,*[round(st.correlation([r[k]for r in eligible],[r[x]for r in eligible]),4) for x in ['time','early','recent']])

if __name__=='__main__':show(get_all())

"""Does the input predict off-diagonal route motion? Fit on physical development profiles only."""
import math,csv,statistics as st
from pathlib import Path
from contrasts import D, inverse, dot

def features(p):
    with p.open('rb') as f:
        n,l0,b=map(int,next(f).split())
        items=[list(map(float,next(f).split()))for _ in range(n)]
        # Only these rows are read for compatibility with the stand-alone predictor.
        early=[[float(x) for x in next(f).split()]for _ in range(min(n,4))]
        f.seek(-min(p.stat().st_size,400000),2)
        end=f.read().splitlines()
        i=len(end)-n-1
        while i>0 and len(end[i])<28 and len(end[i].split())==2:i-=1
        m=int(end[i]);assert m==len(end)-n-i-1,(p,m,len(end),i)
        slack=[int(y)-int(x)+1 for x,y in (line.split() for line in end[-n:])]
    q,o,p,_=map(list,zip(*items))
    O,P=sum(o),sum(p)
    budget=sum(abs(O*c-P*x) for c,x in zip(p,o))/b
    cash=(l0*P+.5*O*P)/b
    window=sum(slack)/n/n
    logspace=st.fmean(math.log(x/n) for x in slack)
    share=math.log(1+m/n)
    return dict(size=math.log(n/360),degree=share,openness=window,tight=logspace,
                charge=math.log(.10+budget),dispersion=budget/(.25+cash),cash=math.log(.05+cash),
                capability=sum(q)/n/100,
                level=st.fmean(st.fmean(row)for row in early)/100,
                affinity=st.fmean(sum(x>80 for x in row) for row in early)/n)

def physical():
    return list(csv.DictReader(open('cfstat/character.csv')))

def training():
    rows=[]
    for r in physical():
        if int(r['n'])<200:continue
        source=D.parent /'cf_local/cases'/('pool'+r['tag'][-1])/(r['file']+'.in')
        obs=features(source)
        assert abs(obs['charge']-math.log(.10+float(r['pressure'])))<.000001
        rows.append(dict(id=r['file'],cluster=int(r['cluster']),**obs,target=math.log(1+float(r['meanopen'])),early=float(r['early']),benefit=float(r['time'])))
    return rows
def fit(rows,keys,penalty=.025):
    vals=[[1.]+[r[k] for k in keys]for r in rows]
    coefs=list(zip(*vals))
    answer=[r['target'] for r in rows]
    M=[[dot(i,j)/len(rows) for j in coefs]for i in coefs]
    for i,v in enumerate(M):
        if i:v[i]+=penalty*max(.001,v[i]-M[i][0]**2)
    b=[dot(a,answer)/len(rows)for a in coefs]
    return [dot(r,b)for r in inverse(M)]
def predict(obs,beta,keys):
    return beta[0]+sum(v*obs[k]for v,k in zip(beta[1:],keys))
def crossfit(rows,keys):
    out=[]
    for group in sorted(set(r['cluster']for r in rows)):
        x=fit([r for r in rows if r['cluster']!=group],keys)
        for r in rows:
            if r['cluster']==group:out.append(dict(r,estimate=predict(r,x,keys)))
    print('features',','.join(keys))
    x=[r['estimate']for r in out]
    print('LOO by entire scenario',len(out),'corr(log1p crossings), corr(early change), corr(time change)',
          *[round(st.correlation(x,[r[k] for r in out]),4)for k in ('target','early','benefit')])
    ordered=sorted(out,key=lambda r:r['estimate'])
    for i in range(3):
        sub=ordered[i*len(out)//3:(i+1)*len(out)//3]
        print('third',i, *[round(st.fmean(f(r)for r in sub),4)for f in [lambda r:r['estimate'],lambda r:math.expm1(r['target']),lambda r:r['early'],lambda r:r['benefit']]])
    print('combined intercept and coefficients',*[round(b,5)for b in fit(rows,keys)])
    return out

CORE='size degree openness tight charge'.split()
FULL=CORE+'dispersion cash capability level affinity'.split()

def scatter():
    rows=training()
    crossfit(rows,['size'])
    crossfit(rows,CORE)
    out=crossfit(rows,FULL)
    with open('cfstat/landscape.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(out[0]))
        w.writeheader()
        w.writerows(out)

if __name__=='__main__':scatter()

"""Can an early displacement observation improve the input-based estimate of late reach?"""
import bisect,math,statistics as st,struct,csv
from pathlib import Path
from mechanisms import coef,D,features,predict,CORE
from landscape import fit

def opened(a,b):
    n=len(a);rank=[0]*n
    for i,j in enumerate(b):rank[j]=i
    return sum(abs(i-rank[v]) for i,v in enumerate(a))/(2*n)
def unpack(f,n):
    with f.open('rb')as w:
        b=w.read(2*n)
        while b:
            yield struct.unpack('<'+str(n)+'h',b)
            b=w.read(2*n)
def extract(f,g,prediction,n,z,times):
    data=list(unpack(f,n))
    obs=[q.split() for q in f.with_suffix('.err').open() if q.startswith('EPOCH ')]
    assert len(obs)==len(data) and all(int(r[1])==16384*(k+1)for k,r in enumerate(obs))
    f0=[int(x)-1 for x in f.with_suffix('.out').read_text().split()]
    f1=[int(x)-1 for x in g.with_suffix('.out').read_text().split()]
    y=math.log1p(opened(f0,f1))
    result=dict(code=z,seed=':'in f.name,cluster=int(z.split('_')[1]),size=math.log(n/360),prior=prediction,target=y)
    fracs=[float(o[2]) for o in obs]
    for t in times:
        terms=[]
        for i in range(7):
            k=min(len(data)-1,bisect.bisect_left(fracs,t-(6-i)*.01))
            if k>=8:terms.append((opened(data[k],data[k-8]),opened(data[k],data[k-1])))
        for j,k in enumerate(('lag','short')):
            result[k+str(t)]=math.log1p(st.fmean(q[j]for q in terms))
    return result
def evalu(x,features):
    groups=sorted(set(r['cluster'] for r in x))
    out=[]
    for g in groups:
        b=fit([r for r in x if r['cluster']!=g],features,.09)
        for r in x:
            if r['cluster']==g:
                out.append([predict(r,b,features),r['target']])
    print(' '.join(features),'n',len(x),'r',round(st.correlation(*zip(*out)),4),'MAE',round(st.fmean(abs(i-j)for i,j in out),4),
          'with all',*[round(t,4)for t in fit(x,features,.09)])
def run():
    data=[];times=[.16,.24,.36,.48,.64]
    for f in sorted((D/'drift1').glob('*_thermalpath.bin')):
        z=f.name.split('_thermalpath')[0]
        n=int(z.split('_N')[-1])
        if n<200:continue
        g=f.with_name(f.stem+':ROUTE_RNG=93871.bin')
        estimate=predict(features(D/z.split('_')[0]/(z+'.in')),coef,CORE)
        for a,b in ((f,g),(g,f)):
            data.append(extract(a,b,estimate,n,z,times))
    with open('cfstat/reachforecast.csv','w',newline='') as w:
        writer=csv.DictWriter(w,list(data[0]));writer.writeheader();writer.writerows(data)
    for x in [['prior'],['size']]+[['prior','lag'+str(t)]for t in times]+[['prior','short'+str(t)]for t in times]:
        evalu(data,x)
    print('fixed',round(st.correlation(*zip(*[(r['target'],r['prior'])for r in data])),4))
if __name__=='__main__':run()

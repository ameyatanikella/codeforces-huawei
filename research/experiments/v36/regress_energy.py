"""Within a trajectory, how much of a score fluctuation is retained?"""
from mechanisms import D,features
import csv,statistics as st,math,collections as co

def per_walk(path):
    name=path.name.split('_thermalpath')[0]
    n=int(name.split('_N')[-1])
    if n<200:return
    load=features(D/name.split('_')[0]/(name+'.in'))
    extra=min(4.,max(.45,.003*n/math.exp(load['charge'])))
    trace=[tuple(map(float,z.split()[1:])) for z in path.open() if z.startswith('EPOCH ')]
    frames=co.defaultdict(list)
    for i in range(16,len(trace)-8,2):
        _,t,temp,u,best,price,risk,p,viol,*_=trace[i]
        if not .10<=t<.95 or trace[i+8][1]>=.982:continue
        season=int(t*5)
        adj=.71*extra*max(0.,1.-t/.747)
        def e(z):return z[3]-adj*z[5]-p*z[8]
        prior=sum(e(z)for z in trace[i-8:i])/8
        normalize=temp*math.sqrt(n)
        old=sum(e(z)for z in trace[i-16:i-8])/8
        gains=[(e(trace[i+h])-prior)/normalize for h in (0,1,2,4,8)]
        follow=sum((e(trace[i+h])-prior)/normalize for h in (2,4,6,8))/4
        # count opportunities after the observation, without considering
        # the current score a predictor of its own improvement
        record=int(trace[i+8][4]>best+1e-7)
        test=follow+(prior-old)/normalize
        direct=(e(trace[i+1])-old)/normalize
        reverse=int(trace[i-1][4]>trace[i-9][4]+1e-7)
        frames[season].append((t,*gains,follow,record,int(viol==0),test,direct,reverse))
    for q,f in frames.items():
        if len(f)<10:continue
        tt,*x=zip(*f);t0=st.fmean(tt);tss=sum((u-t0)**2 for u in tt)
        def center(ys):
            m=st.fmean(ys);beta=sum((u-t0)*(y-m)for u,y in zip(tt,ys))/tss
            return [y-m-beta*(u-t0) for u,y in zip(tt,ys)]
        x0=center(x[0]);base=sum(u*u for u in x0)
        if base<1e-6:continue
        def slope(ys):return sum(u*v for u,v in zip(x0,center(ys)))/base
        high=[v for v,x in zip(x[6],x0)if x>0]
        low=[v for v,x in zip(x[6],x0)if x<0]
        yield dict(name=name,seed=int(':'in path.name),group=name.split('_')[1],phase=q,n=len(tt),
                   deviation=st.pstdev(x0),**{'slope'+str(i):slope(y)for i,y in zip((1,2,4,8),x[1:5])},
                   delayed=slope(x[5]),record=st.fmean(x[6]),record_diff=st.fmean(high)-st.fmean(low),
                   feasible_delta=slope(x[7]),overlap_free=slope(x[8]),direct=slope(x[9]),pretrend=slope(x[10]))

if __name__=='__main__':
    rows=[q for p in sorted((D/'drift1').glob('*_thermalpath*.err')) for q in per_walk(p)]
    with open('cfstat/retention.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    print('phase walks observations',*list(rows[0])[5:],'independentSE recordSE')
    for i in range(5):
        r=[q for q in rows if q['phase']==i];groups={q['group']for q in r}
        def by(k):return [st.fmean(q[k]for q in r if q['group']==g)for g in sorted(groups)]
        avg=[st.fmean(by(k)) for k in list(rows[0])[5:]]
        print(i,len(r),sum(q['n']for q in r),*[round(k,4)for k in (*avg,st.stdev(by('overlap_free'))/math.sqrt(len(groups)),st.stdev(by('record_diff'))/math.sqrt(len(groups)))])

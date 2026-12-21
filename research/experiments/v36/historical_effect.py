"""Is the older historical progress effect visible on simulated siblings?

The assigned family indices are used only here for diagnosis. Solver inputs
do not include this information. Average within family before any slopes.
"""
import csv,statistics as st,math,sys
from pathlib import Path
from pairedc import read_panel,measure
from heterogeneity import attributes,points,rank


def effect(x,y,n):
    ix=list(range(len(x)))
    def fit(j):
        a=[x[i]for i in j];b=[y[i]for i in j]
        return st.correlation(a,b),25*st.covariance(a,b)/st.stdev(a)
    corr,slope=fit(ix)
    loo=[fit(ix[:i]+ix[i+1:]) for i in ix]
    v=[p[1]for p in loo];order=sorted(ix,key=x.__getitem__)
    dim=st.correlation(x,n)
    return dict(corr=corr,slope25=slope,loo_lo=min(p[0]for p in loo),loo_hi=max(p[0]for p in loo),
         jack_se=math.sqrt((len(ix)-1)*st.pvariance(v)),rho=st.correlation(rank(x),rank(y)),
         corr_size=st.correlation(n,y),upper_seven=sum(y[i] for i in order[-7:]),
         lower_seven=sum(y[i] for i in order[:7]),residual_corr=(corr-dim*st.correlation(n,y))/
         math.sqrt((1-dim**2)*(1-st.correlation(n,y)**2)))

def report(tag):
    table=attributes();x=table['overall'];n=table['size']
    plan,rows=read_panel(tag)
    candidates=[j['name'] for j in plan['arms'] if j['name']!='v27b']
    data=[]
    for k in candidates:
        ref='v27b'
        z,_=measure([(tag,plan,rows)],k,ref)
        y=[z['profile_deltas'][str(i+1)] for i in range(25)]
        if st.stdev(y)<=1e-9:continue
        user={'blue2':'v36c','rotary':'v36d'}.get(k,k)
        loc=dict(tag=tag,arm=k,reported=user,delta=sum(y),**effect(x,y,n))
        if user in ('v36','v36b','v36c','v36d'):
            official=[a-b for a,b in zip(points(user),points(ref))]
            loc.update(official_slope=effect(x,official,n)['slope25'],response_r=st.correlation(y,official),
                       response_mae=st.fmean(abs(v-u)for u,v in zip(y,official)))
        data.append(loc)
    with Path('cfstat',tag+'_historic.csv').open('w',newline='')as stream:
        w=csv.DictWriter(stream,list(dict.fromkeys(k for row in data for k in row)));w.writeheader();w.writerows(data)
    fields='delta corr slope25 jack_se upper_seven residual_corr official_slope response_r response_mae'.split()
    print(tag,'arm',*fields)
    for r in data:print(r['arm'],*[round(r[k],4)if k in r else '-'for k in fields])

if __name__=='__main__':
    for tag in sys.argv[1:]:report(tag)

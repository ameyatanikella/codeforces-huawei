"""Where does the last unit of effort change solution features or energy most?"""
from pathlib import Path
from reachforecast import D
import csv, bisect,statistics as st, math,collections as co
fractions=[.0,.02,.04,.08,.12,.2,.3,.4,.5,.6,.7,.8,.9,.95,.98]
def energy():
    mains=co.defaultdict(list)
    groups={'low':0,'high':0}
    cases=list(csv.DictReader(open('cfstat/reachforecast.csv')))
    for q in cases:
        rev=q['seed']=='True';n=int(q['code'].split('_N')[1])
        stage='high'if float(q['prior'])>=1.27 else 'low'
        groups[stage]+=1
        path=D/'drift1'/(q['code']+'_thermalpath'+(':ROUTE_RNG=93871'if rev else '')+'.err')
        it=[list(map(float,row.split()[1:]))for row in path.read_text().splitlines() if row.startswith('EPOCH ')]
        ticks=[v[1] for v in it]; end=it[-1]
        for fr in fractions:
            k=min(len(it)-1,bisect.bisect_left(ticks,fr))
            z=it[k]
            i=max(0,k-3);b=it[i];elapsed=max(1,z[0]-b[0])
            tg=z[3]-end[3];c=end[5]-z[5];e=end[6]-z[6]
            mains[stage,fr].append(dict(temp=z[2],energy=tg,window=z[7]*z[8],quality=tg-c-e,cost=c,risk=e,record=z[4]-end[4],bestgap=z[3]-end[4],violation=z[8],valid=float(not z[8]),pen=z[7],accept=(z[-1]-b[-1])/elapsed,repair=(z[-3]-b[-3])/elapsed,closure=(z[-2]-b[-2])/elapsed,it=z[0]/end[0]))
    return mains

def observations():
    r=energy()
    print('scope t | legal avg_pen median_cost median_charge | best_gap mean med upper_decile max | netgap med')
    for (kind,t),v in sorted(r.items()):
        if t<.35:continue
        m=lambda k:st.fmean(q[k]for q in v);med=lambda k:st.median(q[k]for q in v)
        w=[q['bestgap']-q['window']for q in v]
        print(kind,t,*[round(a,4)for a in [m('valid'),m('pen'),med('violation'),med('window'),m('bestgap'),med('bestgap'),st.quantiles([q['bestgap']for q in v],n=10)[-1],max(q['bestgap'] for q in v),st.median(w)]])
if __name__=='__main__':observations()

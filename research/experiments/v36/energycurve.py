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
            mains[stage,fr].append(dict(temp=z[2],energy=tg,window=z[7]*z[8],quality=tg-c-e,cost=c,risk=e,record=z[4]-end[4],accept=(z[-1]-b[-1])/elapsed,repair=(z[-3]-b[-3])/elapsed,closure=(z[-2]-b[-2])/elapsed,it=z[0]/end[0]))
    print('number of histories',groups)
    for a in ('high','low'):
        keys=list(mains[a,0.][0]);print('level frac',*keys)
        for fr in fractions:
            t=mains[a,fr]
            print(a,fr,*[round(st.fmean(v[k]for v in t),4)for k in keys])
if __name__=='__main__':energy()

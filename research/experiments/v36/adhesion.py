"""How early can one distinguish the two eventual solutions on the same input?"""
from reachforecast import D,unpack,opened,bisect
from mechanisms import predict,features,coef,CORE
import collections as co,statistics as st,csv

def mapping(order):
    r=[len(order)]*len(order)
    for i,j in zip(order,order[1:]):r[i]=j
    return r

def main():
    rows=[]
    for f in sorted((D/'drift1').glob('*_thermalpath.bin')):
        z=f.name.split('_thermalpath')[0]
        n=int(z.split('_N')[-1])
        if n<200:continue
        g=f.with_name(f.stem+':ROUTE_RNG=93871.bin')
        estimate=predict(features(D/z.split('_')[0]/(z+'.in')),coef,CORE)
        for a,b in ((f,g),(g,f)):
            raw=list(unpack(a,n)); times=[float(q.split()[2])for q in a.with_suffix('.err').read_text().splitlines()if q.startswith('EPOCH ')]
            final,other=[[int(y)-1 for y in x.with_suffix('.out').read_text().split()]for x in (a,b)]
            cur,alt=mapping(final),mapping(other)
            total=opened(final,other)
            for t in [0,.01,.04,.1,.24,.4,.6,.8,.90,.98]:
                q=raw[min(len(raw)-1,bisect.bisect_left(times,t))]
                step=mapping(q)
                own=sum(i==j for i,j in zip(step,cur))/n
                opp=sum(i==j for i,j in zip(step,alt))/n
                distinct=sum(i!=j for i,j in zip(cur,alt))/n
                first=opened(q,final);second=opened(q,other)
                rows.append(dict(key=z,seed=int(':'in a.name),t=t,prior=estimate,final=total,changes=distinct,own=own,other=opp,net=own-opp,actual=first,counter=second,distance=second-first))
    with open('cfstat/adhesion.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    for typ in ('all','broad','narrow'):
        print(typ,'N t distinct own pair retained on difference / distance to own, other / difference over total')
        for t in sorted(set(r['t']for r in rows)):
            group=[r for r in rows if r['t']==t and (typ=='all'or (r['prior']>=1.27)==(typ=='broad'))]
            val=lambda k:st.fmean(q[k]for q in group)
            print(len(group),t,*[round(x,4)for x in [val('changes'),val('own'),val('other'),val('net')/val('changes'),val('actual'),val('counter'),val('distance')/val('final')]])
if __name__=='__main__':main()

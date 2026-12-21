"""Estimate dispersion and the lag of relaxation with local linear drift removed."""
from mechanisms import D,coef,features,predict,CORE
import math,statistics as st,csv,collections as co
from pathlib import Path

def read(path):
    name=path.name.split('_thermalpath')[0]; n=int(name.split('_N')[-1])
    if n<200:return
    pos=features(D/name.split('_')[0]/(name+'.in'))
    prior=predict(pos,coef,CORE)
    scale=min(4.,max(.45,.003*n/math.exp(pos['charge'])))
    raw=[list(map(float,row.split()[1:]))for row in path.read_text().splitlines()if row.startswith('EPOCH ')]
    bins=co.defaultdict(list)
    for k in range(8,len(raw)-1):
        j,t,temp,u,_,cost,risk,pen,total,root,calls,passed,accepted=raw[k]
        if not .03<t<.966:continue
        f=.71*scale*max(0.,1.-t/.747)
        def distance(lag):
            x,y=raw[k-lag],raw[k-2*lag]
            q=u-2*x[3]+y[3]
            r=f*(cost-2*x[5]+y[5])
            w=pen*(total-2*x[8]+y[8])
            return (q-r-w)**2/(6*temp*temp*n)
        z=raw[k-1];d=raw[k+1][1]-z[1]
        bins[min(9,int(t*10))].append((t,temp,pen,2/d if d>0 else math.nan,distance(1),distance(2),distance(4),
                            (accepted-z[-1])/16384,(calls-z[-3])/16384,(passed-z[-2])/16384,
                            (u-f*cost-pen*total)))
    for b,records in bins.items():
        if len(records)<6:continue
        def avg(i):
            vals=sorted(v[i]for v in records if math.isfinite(v[i]))
            if not vals:return 0.
            if len(vals)>16 and 4<=i<=6:
                hi=vals[int(.95*(len(vals)-1))]
                return st.fmean(min(x,hi)for x in vals)
            return st.fmean(vals)
        t,T,p,rate,a,c,h,A,C,U,E=[avg(i)for i in range(11)]
        ratio=math.sqrt((h+.01)/(a+.01))
        intensity=math.sqrt(h)*min(2.,max(.75,ratio))*math.sqrt(700/max(1,rate))
        yield dict(file=name,seed=int(':'in path.name),profile=int(name.split('_')[1]),n=n,prior=prior,part=b,frac=t,temp=T,press=p,calls=rate,short=math.sqrt(a),medium=math.sqrt(c),long=math.sqrt(h),ratio=ratio,heat=intensity,accept=A,chain=C,success=U,energy=E)
def run():
    rows=[r for f in sorted((D/'drift1').glob('*thermalpath*.err'))for r in read(f)]
    with open('cfstat/thermometry.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    print(len(rows),'regions')
    for name in (0,1):
        cols='temp press calls short medium long ratio heat accept chain success'.split()
        print('wide decile n',*cols)
        for i in range(10):
            take=[r for r in rows if r['part']==i and int(r['prior']>=1.27)==name]
            print(name,i,len(take),*[round(st.median(q[k]for q in take),4)for k in cols])
if __name__=='__main__':run()

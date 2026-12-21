"""Validation of crossover features on independent designed variations in the old solver mix."""
import collections as co, csv, math, statistics as st
from pathlib import Path
from contrasts import D,root,middle,names,reverse,vec,diff
from landscape import CORE,features,predict
from pairedc import signflips

# Fixed before processing the direction effects. Rounded values in landscape.log.
coef=[1.8,1.86,-.51,.72,.36,-.043]
def getinputs():
    paths={}
    for line in Path('growing.sh').read_text().splitlines():
        if not (line.startswith('group=') or line.startswith('stress=')):continue
        for d in line.split('=')[1].split(','):
            for p in (D/d).glob('*.in'):paths[p.stem]=p
    return paths

def frames():
    groups=co.defaultdict(dict);paths=getinputs()
    for q in csv.DictReader(open('dynamics1.csv')):groups[q['file']][q['arm']]=q
    out=[]
    for f,cases in groups.items():
        r=features(paths[f])
        if r['size']<math.log(200/360):continue
        keys=[k for k in cases if k.startswith(root) and k!=root+middle and k<reverse(k)]
        assert len(keys)==8
        series=[(vec(k),diff(cases[k],cases[reverse(k)]))for k in keys]
        y=co.defaultdict(list)
        for v,obs in series:
            for i,z in enumerate(v):
                if z:y[names[i]].append([z*t*.5 for t in obs])
        out.append((f,('_N'in f),f.split('_')[1 if '_N'in f else 0],predict(r,coef,CORE),r,y))
    return out

def summarize(data,clip=.8):
    intervals=co.defaultdict(list)
    for f,m,g,x,r,y in data:
        for k,A in y.items():
            for eff in A:
                intervals[g,k].append((x,[max(-clip,min(clip,eff[0])),*eff]))
    out=[]
    for k in names:
        levels=[]
        for g in sorted(set(r[2] for r in data)):
            val=intervals[g,k]
            if not val:continue
            xx,cols=zip(*val)
            levels.append([st.fmean(xx)]+[st.fmean(col)for col in zip(*cols)])
        xs,*ys=zip(*levels);mx=st.fmean(xs)
        if st.pstdev(xs)<=0:continue
        xx=[(x-mx)/st.pstdev(xs)for x in xs]
        slopes=[st.fmean(x*t for x,t in zip(xx,y))for y in ys]
        p=ys[0];mp=st.fmean(p)
        loo=[]
        for i in range(len(p)):
            loo.append(st.linear_regression(xx[:i]+xx[i+1:],p[:i]+p[i+1:]).slope)
        se=st.stdev(loo)*(len(p)-1)/math.sqrt(len(p))
        out.append(dict(term=k,mean=mp,slope=slopes[0],raw=slopes[1],quality=slopes[2],cost=slopes[3],risk=slopes[4],lo=min(loo),hi=max(loo),se=se,cluster=len(xs),low=st.fmean(t for x,t in zip(xx,p)if x<0),high=st.fmean(t for x,t in zip(xx,p)if x>=0)))
    return out

def check():
    data=frames()
    for sub in (True,False):
        rows=[r for r in data if r[1]==sub]
        x=[r[3]for r in rows]
        print('modeled' if sub else 'stress',len(x),round(st.fmean(x),4),round(st.pstdev(x),4))
        result=summarize(rows)
        with open('cfstat/mechanism_'+('old'if sub else 'stress')+'.csv','w',newline='')as out:
            w=csv.DictWriter(out,list(result[0]));w.writeheader();w.writerows(result)
        print('term slope SE raw dG dC dE LOO_min LOO_max low half high half')
        for r in sorted(result,key=lambda v:-abs(v['slope'])/(.0001+v['se']))[:9]:
            print(r['term'],*[round(r[k],4)for k in 'slope se raw quality cost risk lo hi low high'.split()])
if __name__=='__main__':check()

"""Descriptive response diagnostics. Never alter a score, solver or deployed generator."""
from collections import defaultdict
from pathlib import Path
import csv,statistics as st,math
from decision import data,contrast,PAIRS,SCENARIOS,RESEARCH
from assessment import PAIRS as RESERVED

base=RESEARCH/'results/cf_local'
def observe(group,model,pair,x,y):
    corr=lambda a,b:st.correlation(a,b) if st.pstdev(a)*st.pstdev(b)>0 else 0
    u,v=st.fmean(x),st.fmean(y)
    loss=lambda a:st.fmean(abs(z-r)for z,r in zip(a,y))
    base0=st.fmean(map(abs,y))
    shape=st.fmean(abs(a-b-u+v)for a,b in zip(x,y))
    return dict(group=group,model=model,contrast='-'.join(pair),local=sum(x),reported=sum(y),
      directional=int(u*v>0),corr=corr(x,y),absolute_corr=corr(list(map(abs,x)),list(map(abs,y))),
      mae=loss(x),zero=base0,ratio=loss(x)/base0,flat=loss([u]*len(x))/base0,shape=shape/st.fmean(abs(z-v)for z in y),
      centered_rmse=math.sqrt(st.fmean((a-b-u+v)**2 for a,b in zip(x,y))),level_bias=(u-v)*len(x),
      sdev_local=st.stdev(x),sdev_judge=st.stdev(y),
      high7=sum(abs(y[i])for i in sorted(range(len(x)),key=lambda i:-abs(x[i]))[:7])/(base0*len(y)))

def from_review():
    actual,arms,fail=data()
    for model,book in arms.items():
        for pair in PAIRS:
            x=[contrast(book,pair,i)for i in SCENARIOS]
            y=[contrast(actual,pair,i)for i in SCENARIOS]
            yield observe('old-6',model,pair,x,y)

def from_final(stem):
    rows=defaultdict(dict)
    for r in csv.DictReader((base/(stem+'_cases.csv')).open()):
        if r['judge']=='mean':rows[r['model']][r['arm'],int(r['profile'])]=r
    for name,book in rows.items():
        for a,b in RESERVED:
            def raw(col):
                return [float(book[a,i][col])-float(book[b,i][col])for i in SCENARIOS]
            yield observe('held-4',name,(a,b),raw('local'),raw('official'))

def run(stem):
    rows=list(from_review())+list(from_final(stem))
    p=base/('transfer_'+stem+'.csv')
    with p.open('w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    fields='corr absolute_corr ratio flat shape high7'.split()
    print('group model # direction total abs miss',*fields)
    for g,m in sorted({(r['group'],r['model'])for r in rows}):
        sub=[r for r in rows if r['model']==m and r['group']==g]
        print(g,m,len(sub),sum(r['directional']for r in sub),round(st.fmean(abs(r['level_bias']) for r in sub),4),
              *[round(st.mean(r[k]for r in sub),4)for k in fields])
if __name__=='__main__':
    import sys
    run(sys.argv[1])

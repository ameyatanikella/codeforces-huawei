"""Within-source judge differences, clustered by case for five pairs of runs."""
import statistics as st,csv,math
from statistics36 import RESEARCH,historical,keys
from pairedc import intervals,signflips
vid=['v36','v36b','v36c','v36d','v37']
D=RESEARCH/'results/v37'
data={k:[historical(k+'_g'+g) for g in ('20','23')] for k in vid}
rows=[]
for i in keys:
    coord={'test':i}
    for k,(a,b) in data.items():
        coord[k+'_score']=float(a[i][0]-b[i][0])
        coord[k+'_speed']=math.log(a[i][1]/b[i][1])
    rows.append(coord)
with (D/'compiler_by_case.csv').open('w',newline='')as f:
    w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
def metrics(arms,r):
    x=[];y=[]
    for o in r:
        for k in arms:x.append(o[k+'_speed']);y.append(o[k+'_score'])
    xc=st.fmean(x);yc=st.fmean(y)
    slope=st.covariance(x,y)/st.variance(x)
    return [25*yc,slope*25*math.log(1.1),25*(yc-slope*xc),st.correlation(x,y)]
results=[]
for arms in [[k]for k in vid]+[vid]:
    scores=[st.fmean(r[k+'_score']for k in arms)for r in rows]
    m=metrics(arms,rows)
    jack=[metrics(arms,rows[:i]+rows[i+1:])for i in range(25)]
    se=[st.stdev(x)*(24/5)for x in zip(*jack)]
    results.append(dict(source='all' if len(arms)>1 else arms[0],delta=m[0],se=se[0],associated_with_10pc=m[1],slope_se=se[1],intercept=m[2],intercept_se=se[2],corr=m[3],p=signflips([scores],143,16383)[0][0]))
with (D/'compiler_effect.csv').open('w',newline='')as f:
    w=csv.DictWriter(f,list(results[0]));w.writeheader();w.writerows(results)
print('source delta se associated_with_10pc se intercept se corr p')
for r in results:print(r['source'],*[round(v,4)for v in list(r.values())[1:]])

"""What would still be missing if each reported run could be picked in hindsight?"""
import math, csv, json, collections as co, statistics as st
from decimal import Decimal
rows=co.defaultdict(dict)
for q in csv.DictReader(open('../../results/official_results.csv')):
    rows[q['version']][int(q['test'])]=Decimal(q['points'])
time=json.load(open('../cf_local/targets_train.json'))
sizes=json.load(open('../research_shadow/targets.json'))
group=['v20','v21','v22','v23','v24','v25_g20','v25_g23','v26b']
alts=['v36_g20','v36_g23','v36b_g20','v36b_g23']
def mean(i,group):
    return st.mean(rows[g][i] for g in group)
def change(i,a,b):
    return float(mean(i,a)-mean(i,b))
key=lambda i:time[str(i)]['overall']
tests=list(range(1,26))
records=[]
for i in sorted(tests,key=key,reverse=True):
    r=time[str(i)]
    current=['v27b']
    earlier=group[4:]+['v27b']
    records.append(dict(i=i,n=sizes[str(i)]['N'],old=r['overall'],time=r['time'],modern=r['modern'],relative=change(i,current,group[4:]),relative_short=change(i,alts,earlier),v36=change(i,alts[:2],current),v36b=change(i,alts[2:],current),std_across_alts=st.stdev(float(rows[g][i]) for g in alts),best= max(float(z[i]-mean(i,current)) for z in rows.values() if i in z)))
with open('cfstat/probe_gains.csv','w',newline='') as w:
    f=csv.DictWriter(w,list(records[0]))
    f.writeheader()
    f.writerows(records)
print(' '.join(records[0]))
for row in records:
    print(*[round(t,3)for t in row.values()])
for sort in ['old','time','relative','std_across_alts']:
    t=sorted(records,key=lambda r:-r[sort])
    for name,sub in [('first8',t[:8]),('mid9',t[8:-8]),('last8',t[-8:])]:
        print(sort,name,*[round(sum(q[k]for q in sub),3)for k in list(records[0])[2:]])

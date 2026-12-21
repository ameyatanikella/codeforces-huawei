"""Descriptive sensitivity checks. No profile identifier is used by a solver."""
from pathlib import Path
import sys, csv, collections as co, statistics as st, math
sys.path.insert(0,str(Path('../cf_local').resolve()))
import catalog
t={i:catalog.features(x)for i,x in catalog.official().items()}
n={x['profile']:x['n']for x in catalog.legacy_config()['profiles']}
old=co.defaultdict(dict)
for x in csv.DictReader(catalog.HISTORY.open()):
    if x['version']in {'v27b','v36_g20','v36_g23','v36b_g20','v36b_g23','v20','v17','v17_quarter','v15','v16'}:
        old[int(x['test'])][x['version']]=float(x['points'])
idx=sorted(t)
shapes=['time','middle','overall','modern','extension','dense','early','later','level','size']
def score(i,a):
    if a=='v27b':return old[i][a]
    if a=='combined':return .5*(score(i,'v36')+score(i,'v36b'))
    return .5*(old[i][a+'_g20']+old[i][a+'_g23'])
def corr(x,y):
    sx,sy=st.pstdev(x),st.pstdev(y)
    return st.correlation(x,y)if sx*sy>0 else math.nan
def change(i,v):return score(i,v)-old[i]['v27b']
print('attribute association with v36 minus v27b, average over both compilers')
print('feature | correlation minmaxLOO | excluding most sensitive historical quarter case | robust [max loss or gain .10] | v36b correlation')
for key in shapes:
    x=[t[i][key] if key!='size'else n[i]for i in idx]
    y=[change(i,'v36')for i in idx]
    b=[change(i,'v36b')for i in idx]
    loo=[corr(x[:i]+x[i+1:],y[:i]+y[i+1:]) for i in range(len(x))]
    q=idx.index(max(idx,key=lambda i:t[i]['time']))
    print(key,*[round(v,3)for v in (corr(x,y),min(loo),max(loo),loo[q],corr(x,[max(-.1,min(.1,u))for u in y]),corr(x,b))])
loss={i:t[i]['time']*score(i,'v27b')*.01*math.log(.788/.925)/math.log(4) if n[i]>=50 else 0 for i in idx}
print('illustrative change at historical log-time slope for the different split',sum(loss.values()))
for group in ['time','middle','modern','dense']:
    order=sorted(idx,key=lambda i:t[i][group],reverse=True)
    for j,a in enumerate((order[:7],order[7:18],order[18:])):
        print(group,j,len(a),*[round(z,5)for z in (st.mean(t[i][group]for i in a),sum(change(i,'v36')for i in a),sum(change(i,'v36b')for i in a),sum(loss[i]for i in a))])

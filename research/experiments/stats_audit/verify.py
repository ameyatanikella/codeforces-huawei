"""Cross-check the frozen report. Run with Python 3.10+ without -O."""
import hashlib, math, itertools, csv, os, statistics
from pathlib import Path
from decimal import Decimal as D
from collections import defaultdict,Counter
from operator import itemgetter
os.chdir(Path(__file__).resolve().parent)
if not __debug__: raise RuntimeError("Do not disable assertions")
for line in Path('SHA256SUMS').read_text().splitlines():
    digest,file=line.split('  ')
    assert hashlib.sha256(Path(file).read_bytes()).hexdigest()==digest
def read(path):
    with open(path+'.csv',newline='') as f:return list(csv.DictReader(f))
v=defaultdict(dict)
for row in read('inputs/official_results'):
    a=v[row['version']];i=int(row['test'])
    assert i not in a
    a[i]=D(row['points'])
ids=range(1,26)
full={k:tuple(int(a[i]*10**10)for i in ids) for k,a in v.items()if len(a)==25}
tot={k:sum(a.values())for k,a in v.items()}
assert len(full)==40 and sum(map(len,v.values()))==1024
assert tot['v27b']==D('911.7276417861') and tot['v34']==D('910.8305082151')
assert sum(max(a[i]for a in v.values()if i in a)for i in ids)==D('912.8092295556')
assert all(tot[row['run']]==D(row['points']) for row in read('runs'))
# Independent enumeration, all 40 competitors, without elimination or score bounds.
for d in (1,5):
    wins=Counter()
    for dropped in itertools.combinations(range(25),d):
        keep=itemgetter(*(i for i in range(25)if i not in dropped))
        scores={k:sum(keep(a))for k,a in full.items()}
        top=max(scores.values())
        winners=[k for k,x in scores.items()if x==top]
        assert len(winners)==1
        wins[winners[0]]+=1
    assert wins=={r['winner']:int(r['count']) for r in read('sensitivity') if int(r['omit'])==d}
    assert wins['v27b']==(25 if d==1 else 46688)
    print('Verified all',sum(wins.values()),'panels of',25-d,'tests')
for row in read('paired'):
    k=row['contrast']
    z=[v[k][i]-v['v27b'][i]for i in ids]
    assert sum(z)==D(row['delta'])
    mu=statistics.mean(z);se=statistics.stdev(z)/5
    assert abs(float(mu/se)-float(row['t']))<1e-12
    for key,side in [('lo',-1),('hi',1)]:
        assert abs(float(mu)+side*2.06389856162802*float(se)-float(row[key]))<1e-11
    # Independent numerical quadrature of the t density for 24 df.
    t=abs(float(row['t']));n=4000
    factor=math.gamma(12.5)/(math.sqrt(24*math.pi)*math.gamma(12))
    fn=lambda k:(1+(k*t/n)**2/24)**-12.5
    p=1-2*factor*t/(3*n)*(fn(0)+fn(n)+sum((4 if j%2 else 2)*fn(j) for j in range(1,n)))
    assert abs(p-float(row['p_t']))<1e-11
    # Enumerate every subset of negatives directly, pruning by its remaining weight.
    weights=sorted([abs(int(x*10**10))for x in z if x],reverse=True)
    def count(j,left):
        if left<0:return 0
        if j==len(weights):return 1
        if left>=tails[j]:return 2**(len(weights)-j)
        return count(j+1,left-weights[j])+count(j+1,left)
    tails=[sum(weights[j:])for j in range(len(weights))]
    threshold=(sum(weights)-abs(int(sum(z)*10**10)))//2
    assert 2*count(0,threshold)/2**len(weights)==float(row['p_flip'])
assert all(r['compiler']=='GNU G++20' and r['verdict']=='OK' and D(r['v34_judge'])==v['v34'][int(r['test'])] for r in read('inputs/v34_judge_scorecard'))
post=list(v)[-9:]
assert [i for i in ids if all(v[k][i]<v['v27b'][i]for k in post)]==[3,4,5,10,23]
assert [i for i in ids if all(v[k][i]>v['v27b'][i]for k in post)]==[15,22]
large=[3,6,10,13,23]
assert all(sum(v[k][i]-v[b][i]for i in large)<0 for k in post for b in ['v26b','v27b'])
for panel,n in [('normal_fair',2),('trial_fair',4)]:
    rows=[r for r in read('inputs/v34_holdout')if r['panel']==panel]
    assert len(rows)==25*n
    delta={i:sum(D(r['v34'])-D(r['v27b'])for r in rows if int(r['profile'])==i)/n for i in ids}
    if n==2:assert all(delta[i]>0 and v['v34'][i]<v['v27b'][i]for i in large)
    check=next(r for r in read('benchmark') if r['arm']=='v34' and r['panel']==panel)
    assert abs(sum(delta.values())-D(check['local_total']))<D('1e-10')
    assert D(check['mae'])>D(check['mae_no_change'])
print('Verified input hashes, score sums, contrasts, intervals, flip tests and benchmark diagnostics')

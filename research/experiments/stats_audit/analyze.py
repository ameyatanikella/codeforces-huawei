"""Reproduce the routing analysis from the included snapshots. Python 3.10+, standard library."""
from pathlib import Path
import json, bisect, csv, itertools, math, collections, hashlib, statistics as st, os
from decimal import Decimal as D
os.chdir(Path(__file__).resolve().parent)
def read(file):
    with open('inputs/'+file+'.csv', newline='') as f: return list(csv.DictReader(f))
def write(name, rows):
    with open(name+'.csv','w', newline='') as f:
        w=csv.DictWriter(f, fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
def f(x): return round(x,10)
def sign(x):return (x>0)-(x<0)
def median(xs):return st.median(xs)
def counts(z):return [sum(sign(x)==v for x in z)for v in [1,-1,0]]
def sign_p(z):
    w,l,_=counts(z)
    return min(1.,2*sum(math.comb(w+l,k)for k in range(min(w,l)+1))/2**(w+l))
def flips(z):
    # Exact under independent sign symmetry. Integer 1e-10 point units.
    target=abs(sum(z))
    if not target:return 1.
    a=[abs(x)for x in z if x]
    def half(arr):
        r=[0]
        for v in arr:r=[x+v for x in r]+[x-v for x in r]
        return sorted(r)
    h=len(a)//2; l=half(a[:h]); r=half(a[h:])
    return 2*sum(bisect.bisect_right(r,-target-x)for x in l)/(len(l)*len(r))
def pt(t,df):
    # Two-sided t probability by x = sqrt(df)*tan(theta).
    def integral(a):
        m=df-1
        b,c=a,math.sin(a)
        if m==0:return b
        for j in range(2,m+1):b,c=c,(math.sin(a)*math.cos(a)**(j-1)+(j-1)*b)/j
        return c
    return max(0.,1-integral(math.atan(abs(t)/math.sqrt(df)))/integral(math.pi/2))
def critical(df):
    a=0.;b=10.
    for _ in range(64):
        m=(a+b)/2
        if pt(m,df)>.05:a=m
        else:b=m
    return (a+b)/2
assert abs(critical(24)-2.06389856162802)<1e-10
def holm(rows,k):
    high=0
    for j,q in enumerate(sorted(rows,key=lambda x:x[k])):
        high=min(1.,max(high,(len(rows)-j)*q[k]))
        q[k+'_holm']=high
S=10**10
def unit(x):
    y=D(x)*S
    assert y==int(y)
    return int(y)
def val(x):return D(x)/S
T=tuple(range(1,26)); Q={}; tm=collections.defaultdict(list);mem=collections.defaultdict(list)
raw=read('official_results')
for r in raw:
    k=r['version'];i=int(r['test']);x=unit(r['points'])
    assert i in T and 0<=x<=100*S and i not in Q.setdefault(k,{})
    Q[k][i]=x;tm[k].append(int(r['time_ms']));mem[k].append(int(r['mem_mb']))
allv=list(Q);complete=[k for k in Q if len(Q[k])==25]
assert (len(raw),len(allv),len(complete))==(1024,41,40)
assert set(T)-set(Q['v3.1_g23'])=={25}
def since(k):return allv[allv.index(k):]
base='v27b';late=since('v24');post=since('v28');modern=since('v20')
assert len(late)==14 and len(post)==9 and len(modern)==18
def total(k):return sum(Q[k].values())
def sd(k):return st.stdev(k)
def gap(k,b=base):return [Q[k][i]-Q[b][i]for i in T if i in Q[k] and i in Q[b]]
def calc(label,z,scale=S):
    n=len(z);w,l,t=counts(z);a=st.mean(z)/scale;s=sd(z)/scale;se=s/math.sqrt(n)
    crit=critical(n-1);stat=a/se if se else 0
    return dict(contrast=label,n=n,delta=sum(z)/scale,mean=a,median=median(z)/scale,sd=s,wins=w,losses=l,ties=t,
        t=stat,lo=a-crit*se,hi=a+crit*se,p_t=pt(stat,n-1),p_sign=sign_p(z),p_flip=flips(z),
        min_total_drop_one=(sum(z)-max(z))/scale,max_total_drop_one=(sum(z)-min(z))/scale)
for fn,fields in [('v27b_official',{'v27b':'v27b','v26b':'v26b','v25_g20':'v25_g20'}),('v13_repeat_scorecard',{'v13_first':'v13','v13_repeat':'v13_repeat'}),('v33_judge_scorecard',{k+'_judge':k for k in [base,'v33b','v33c']}),('v34_judge_scorecard',{k+'_judge':k for k in [base,'v33b','v33c','v34']})]:
    z=[a for a in read(fn) if a['test']!='Total'];assert len(z)==25 and {int(a['test'])for a in z}==set(T)
    for a in z:
        for k,name in fields.items():assert unit(a[k])==Q[name][int(a['test'])],(name,k,a)
ranking=sorted(complete,key=total,reverse=True)
runs=[dict(run=k,n=len(Q[k]),points=val(total(k)),rank=ranking.index(k)+1 if k in complete else '',vs_v27b=val(total(k)-total(base))if k in complete else '',mean_ms=st.mean(tm[k]),max_ms=max(tm[k]),max_MB=max(mem[k]))for k in allv]
write('runs',runs)
paired=[calc(k,gap(k))for k in late if k!=base]
for p in ['p_flip','p_t','p_sign']:holm(paired,p)
write('paired',paired)
special=[calc(k+' vs '+b,gap(k,b))for k,b in [('v13_repeat','v13'),('v25_g20','v25_g23'),('v3.1_g20','v3.1_g23'),('v27b','v26b'),('v17_quarter','v17')]]
write('other_pairs',special)
def stats(i):
    b=Q[base][i];z=[Q[k][i]for k in late];x=[Q[k][i]-b for k in post]
    m=max(q.get(i,-1)for q in Q.values());r=max(Q[k][i]for k in modern)
    w,l,t=counts(x)
    return dict(test=i,reference=val(b),recent_mean=st.mean(z)/S,recent_sd=sd(z)/S,post_delta=st.mean(x)/S,wins=w,losses=l,ties=t,
        v34_delta=val(Q['v34'][i]-b),all_best=val(m),all_gap=val(m-b),v20_on_gap=val(r-b),best_versions=' '.join(k for k in allv if Q[k].get(i)==m))
bytest=[stats(i) for i in T];write('by_test',bytest)
def B(ks):return sum(max(Q[k].get(i,-1)for k in ks)for i in T)
def effects(ks,b=base):return [sum(Q[k][i]-Q[b][i]for k in ks)for i in T]
g=effects(post)
roll=[calc('post mean vs '+ref,effects(post,ref),len(post)*S)for ref in (base,'v26b','v25_g20')]
roll.append(calc('v29 onward vs v27b',effects(since('v29')),len(since('v29'))*S))
write('post_by_test',roll)
sz={int(r['test']):int(r['estimated_N'])for r in read('v34_judge_scorecard')}
large=[i for i in T if sz[i]==max(sz.values())];rest=sorted(set(T)-set(large))
def speed(k,idx):return sum(Q[k][i]-Q[base][i]for i in idx)/S
def group(k,idx):return sum(Q[k][i]for i in idx)
groups=[]
for k in ['v26b',base]+post:
    groups.append(dict(run=k,largest_vs_v27b=speed(k,large),other_vs_v27b=speed(k,rest),
            largest_vs_v26b=(group(k,large)-group('v26b',large))/S,other_vs_v26b=(group(k,rest)-group('v26b',rest))/S))
write('sizes',groups)
# Which run wins all 25 leave-one-out panels and all 53,130 leave-five-out panels?
# Only consider full runs. Eliminate a run if even its five best omissions cannot catch v27b.
sensitivity=[]
for drop in [1,5]:
    eligible=[k for k in complete if total(k)-total(base)>=sum(sorted(gap(k))[:drop])]
    c=collections.Counter()
    for omit in itertools.combinations(T,drop):
        sl={k:total(k)-group(k,omit)for k in eligible}
        win=' '.join(k for k in sl if sl[k]==max(sl.values()))
        c[win]+=1
    assert sum(c.values())==math.comb(25,drop)
    for k,n in c.most_common():sensitivity.append(dict(omit=drop,winner=k,count=n,share=n/math.comb(25,drop)))
write('sensitivity',sensitivity)
# Benchmark diagnostics use previously saved predictions for each matching profile.
local=collections.defaultdict(lambda:collections.defaultdict(list))
for r in read('v34_holdout'):
    assert unit(r['v34'])-unit(r['v27b'])==unit(r['delta']) and r['valid']=='1'
    local[r['panel']][int(r['profile'])].append(unit(r['delta'])/S)
checks=[]
for p,count in [('trial_fair',4),('normal_fair',2)]:
    assert all(len(local[p][i])==count for i in T)
    a=[st.mean(local[p][i])for i in T];b=[x/S for x in gap('v34')]
    for r in read('v34_judge_scorecard'):
        assert abs(a[int(r['test'])-1]-float(r['full_mean_delta' if count==2 else 'reduced_mean_delta']))<1e-10
    checks.append(dict(panel=p,n=count*25,estimate=sum(a),observed=sum(b),error=sum(a)-sum(b),mae=st.mean(abs(x-y)for x,y in zip(a,b)),
        pearson=st.correlation(a,b),same_direction=sum(x*y>0 for x,y in zip(a,b)),nonzero=sum(x*y!=0 for x,y in zip(a,b)),
        largest_estimate=sum(a[i-1]for i in large),largest_observed=sum(b[i-1]for i in large)))
write('local_check',checks)
if __name__=='__main__':
    for row in paired+special+roll:print(row['contrast'],*[round(row[k],5)for k in ['delta','sd','t','lo','hi','p_t','p_sign','p_flip']],row['wins'],row['losses'],row['ties'],round(row.get('p_flip_holm',1),5))
    print('sensitivity',sensitivity)
    print('envelopes',*[val(B(k)) for k in [allv,complete,modern,late]])
    print('post tests',counts([y for k in post for y in gap(k)]))
    print('post avg',sum(g)/(9*S),'loss five',sum(g[i-1]for i in [3,4,5,10,23])/(9*S))
    print('resources',max((max(tm[k]),k)for k in late),max((max(mem[k]),k)for k in late))
    print('sizes',large)
    for ref in [base,'v26b']:
        print(ref,[sum(group(k,idx)-group(ref,idx)for k in post)/(9*S)for idx in [large,rest]])
    print('post excluding worst',[(k,round((sum(gap(k))-min(gap(k)))/S,4))for k in post])

# Rebuild local diagnostics from individual program runs, including the alternate v27b seed.
def avg(xs):return st.mean(list(xs))
def mae(xs,ys):return avg(abs(x-y) for x,y in zip(xs,ys))
bench=[];profiles=[];seen=set()
for panel,rep in [('trial_fair',4),('normal_fair',2)]:
    data=collections.defaultdict(dict)
    for r in read(panel):
        key=int(r['profile']),r['group']
        assert r['arm'] not in data[key] and r['valid']=='1' and r['exit']=='0'
        data[key][r['arm']]=r
    assert len(data)==25*rep
    info=json.loads(Path('inputs/'+('test' if rep==4 else 'full')+'_manifest.json').read_text())
    assert len(info)==len(data)
    for entry in info:
        rows=data[entry['profile'],entry['group']]
        assert len({r['file'] for r in rows.values()})==1 and rows['repeat']['binary']==rows[base]['binary']
        assert entry['sha256'] not in seen
        seen.add(entry['sha256'])
    for arm in (['v20','v33b','v33c','v34'] if rep==4 else ['v20','v34']):
        def change(i,control):
            return avg((unit(rows[arm]['points'])-unit(rows[control]['points']))/S for (j,_),rows in data.items() if j==i)
        x=[change(i,base) for i in T];y=[v/S for v in gap(arm)]
        other=[change(i,'repeat') for i in T]
        if arm=='v34':assert all(abs(x[i-1]-avg(local[panel][i]))<1e-9 for i in T)
        cost=risk=0.
        for rows in data.values():
            a,b=rows[arm],rows[base]
            pa,pb=[float(z['points'])for z in (a,b)]
            weight=(pa-pb)/math.log1p((pa-pb)/pb)if pa!=pb else pa
            assert a['B']==b['B']
            cost-=weight*(int(a['cost'])-int(b['cost']))/int(a['B'])/rep
            risk-=weight*.002*(float(a['risk'])-float(b['risk']))/rep
        model=next(t for t in read('v34_comparison') if t['arm']==arm and t['panel']==panel and t['group']=='all')
        for key,value in [('delta',sum(x)),('cost',cost),('risk',risk),('quality',sum(x)-cost-risk),('delta_two_controls',(sum(x)+sum(other))/2)]:
            assert abs(float(model[key])-value)<1e-6
        bench.append(dict(panel=panel,arm=arm,local_total=sum(x),observed=sum(y),error=sum(x)-sum(y),
            local_vs_alt=sum(other),local_vs_two=(sum(x)+sum(other))/2,
            mae=mae(x,y),mae_no_change=mae([0]*25,y),r=st.correlation(x,y),quality=sum(x)-cost-risk,cost=cost,risk=risk,
            largest_local=sum(x[i-1]for i in large),largest_actual=sum(y[i-1]for i in large)))
        for i in T:
            profiles.append(dict(panel=panel,arm=arm,profile=i,est_N=sz[i],local=x[i-1],actual=y[i-1],difference=x[i-1]-y[i-1],local_alt=other[i-1]))
write('benchmark',bench);write('profiles',profiles)

# Concentration diagnostics, keeping the score-defined and size-defined groups separate.
sweep=[r['test'] for r in bytest if r['losses']==9]
up=[r['test'] for r in bytest if r['wins']==9]
def effect(idx,ks,ref):
    return sum(group(k,idx)-group(ref,idx)for k in ks)/(len(ks)*S)
diag=[]
for idx in [sweep,up,large,[10,23],[3,10,23]]:
    comp=sorted(set(T)-set(idx))
    for ref in [base,'v26b']:
        for ks in [post,['v34'],['v27b']]:
            diag.append(dict(tests=' '.join(map(str,idx)),reference=ref,run='post mean'if len(ks)>1 else ks[0],
                      inside=effect(idx,ks,ref),outside=effect(comp,ks,ref),total=effect(T,ks,ref)))
write('concentration',diag)

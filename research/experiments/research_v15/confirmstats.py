from report import *
summary('confirm','v14',20000)
for fname,base,target in [('confirm','v14','smoke'),('holdout','vanilla','gap@2')]:
 for fam in ['fp','hard']:
    pairs=collections.defaultdict(lambda:collections.defaultdict(list))
    for r in get(fname):
        if r['suite']==fam:
            pairs[r['file']][r['solver']].append(float(r['points']))
    v=[(st.mean(t[base]),st.mean(t[target])) for k,t in pairs.items()]
    rng=random.Random(77123)
    def rel(X):return 100*(sum(y for x,y in X)/sum(x for x,y in X)-1)
    a=sorted(rel(rng.choices(v,k=len(v))) for j in range(20000))
    print(fname,fam,len(v),rel(v),a[500],a[19500],sum(y>x for x,y in v))
print('default max timer',max(float(r['detail'].split('time=')[1]) for r in get('confirm')))

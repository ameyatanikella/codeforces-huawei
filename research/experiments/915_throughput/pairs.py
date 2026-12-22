"""pairs.py CSV REF : paired differences so far, by case type and overall (also while a run is still going)"""
import sys,collections,statistics as st
d=collections.defaultdict(dict)
for l in open(sys.argv[1]+'.csv'):
    p=l.strip().split(',')
    if len(p)==4 and p[3] not in('','None'):d[p[0],p[2]][p[1]]=float(p[3])
ref=sys.argv[2];arms=[];[arms.append(a) for v in d.values() for a in v if a not in arms and a!=ref]
fam=lambda c:'zero-value' if c[0] in 'zy' else 'other wide'
for a in arms:
    D=[(fam(c),v[a]-v[ref]) for (c,s),v in d.items() if a in v and ref in v and v[a]>0 and v[ref]>0];o='%-8s'%a
    bad=sum(1 for v in d.values() if a in v and v[a]<=0)
    for g in ('zero-value','other wide',None):
        x=[y for f,y in D if g in(None,f)]
        if len(x)>2:o+=' | %s n %d: %+.4f ± %.4f'%(g or 'ALL',len(x),st.mean(x),st.stdev(x)/len(x)**.5)
    x=[y for _,y in D]
    if len(x)>2:o+=' (t %+.1f)'%(st.mean(x)/(st.stdev(x)/len(x)**.5))
    print(o+(' INVALID %d'%bad if bad else ''))

import csv,math,statistics as st,sys,collections
for fn in sys.argv[1:]:
 t=collections.defaultdict(dict)
 for i in csv.DictReader(open(fn)):
  assert i['valid']=='1'
  t[i['family'],i['file'],i['seed']][i['arm']]=i
 arms=set.intersection(*(set(x)for x in t.values()))
 for a in sorted(arms-{'v23','v20'}):
  keep=[x for x in t.values() if a in x]
  def d(v):return [float(x[a]['points'])-float(x[v]['points']) for x in keep]
  h=d('v23');idx=[j for j,k in enumerate(t)if k[0].startswith('proxy')]
  print(fn[:5],a.replace('lab:','')[:31],len(keep),*(round(k,3) for k in [st.mean(d('v20'))*25,st.mean(h)*25,st.stdev(h)*25/math.sqrt(len(h)),25*st.mean(h[j]for j in idx)]),sum(x>0 for x in h),sum(x<0 for x in h))

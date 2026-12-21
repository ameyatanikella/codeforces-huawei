import sys,math,csv,statistics as st,collections
r=collections.defaultdict(dict)
for x in csv.DictReader(open('comparison.csv')):
 assert x['valid']=='1' and not x['log']
 r[x['family'],x['file']][x['arm']]=float(x['points'])
assert len(r)==70 and all(len(g)==4 for g in r.values())
for label,keys in [('modeled',[k for k in r if k[0].startswith('proxy')]),('other',[k for k in r if not k[0].startswith('proxy')]),('all',list(r))]:
 for x,y in [('noRepair','v25'),('noRepair','v26'),('v26','v25'),('noRepair','v20')]:
  pairs=collections.defaultdict(list);ds=[]
  for k in keys:
   d=r[k][x]-r[k][y];ds.append(d)
   pairs[k[1].split('_')[1] if k[0].startswith('proxy')else k].append(d)
  n=len(ds);g=len(pairs);mu=st.mean(ds)
  se=(g/(g-1)*sum((sum(t)-len(t)*mu)**2 for t in pairs.values()))**.5*25/n
  print(label,x,y,n,'delta SE W L',round(mu*25,4),round(se,4),sum(i>0 for i in ds),sum(i<0 for i in ds))

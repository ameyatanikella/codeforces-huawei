"""Contribution to the change in points, via the logarithmic mean identity."""
import statistics as st,math,csv,sys,collections,random
rows=collections.defaultdict(dict)
for r in csv.DictReader(open(sys.argv[1])):
 assert r['valid']=='1'
 rows[r['family'],r['file']][r['arm']]=r
def stats(keys,tag,arm):
 if not keys:return
 grouped=collections.defaultdict(list);terms=[]
 for k in keys:
  a=rows[k];x,y=a[arm],a['v26b']
  p,t=float(x['points']),float(y['points'])-float(x['points'])
  assert x['B']==y['B']
  w=t/math.log1p(t/p) if t else p
  e=.002*(float(x['E'])-float(y['E']))*w;c=(int(x['cost'])-int(y['cost']))/float(x['B'])*w
  terms.append([t-c-e,c,e,t])
  group=k[1].split('_')[1] if k[0].startswith('proxy') else k
  grouped[group].append(t)
 av=[st.mean(z) for z in grouped.values()]
 assert max(map(len,grouped.values()))==min(map(len,grouped.values()))
 rng=random.Random(131)
 samples=sorted(25*sum(rng.choices(av,k=len(av)))/len(av) for _ in range(10000))
 print(tag,arm,len(keys),'QG cost risk total',*(round(25*st.mean(z),4) for z in zip(*terms)),'95% bootstrap',round(samples[249],4),round(samples[9749],4))
for arm in ['v20','v25','v26']:
 for tag,groups in [('profiles',[k for k in rows if k[0].startswith('proxy')]),('unplanted',[k for k in rows if k[0] in ('block','mix','risk','tight','ind')]),('controlled',[k for k in rows if k[0] in ('gain','hazard','budget','ties','roles')]),('default',[k for k in rows if k[0].startswith('bench_shadow')])]:
  stats(groups,tag,arm)

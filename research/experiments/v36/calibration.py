import collections as co,csv,statistics as st,json,math
names=co.defaultdict(dict);tim=co.defaultdict(dict)
for r in csv.DictReader(open('../../results/official_results.csv')):
 v=r['version'];i=int(r['test']);names[v][i]=float(r['points']);tim[v][i]=int(r['time_ms'])
nn=json.load(open('../research_shadow/targets.json'))
late=[v for v in list(names)[:list(names).index("v35b")+1] if len(names[v])==25 and list(names).index(v)>=list(names).index('v25_g20')]
print('Recent',late)
print('t N level delta20 sd27 z27 35b-med t-response (pt/doubling), ctrl loss vs v20, SD and oracle8')
d=co.defaultdict(list);x=co.defaultdict(list)
for r in csv.DictReader(open('seeds.csv')):
 if r['arm'].startswith('v27b'):d[int(r['file'].split('_')[1])].append(float(r['points']))
 if r['arm']=='v20':x[int(r['file'].split('_')[1])]=float(r['points'])
s=[]
for t in range(1,26):
 a=[names[v][t]for v in late if v not in ('v27b','v35b')];b=names['v27b'][t]
 mu=st.mean(a);sd=st.stdev(a);z=(b-mu)/sd if sd>1.e-8 else 0
 u=st.linear_regression([math.log2(tim[v][t])for v in late],[names[v][t]for v in late])
 vals=[b,b-names['v20'][t],sd,z,names['v35b'][t]-st.median(a),u.slope,st.mean(d[t])-x[t],st.stdev(d[t]),max(d[t])-st.mean(d[t])]
 print('%02d'%t, nn[str(t)]['N'],*[round(c,4)for c in vals])
 s.append(vals)
for ids in [[3,4,5,10,23],list(range(1,26))]:
 a={t:[names[v][t] for v in late if v not in ('v27b','v35b')] for t in ids}
 med={t:st.median(a[t])for t in ids}
 for v in ['v27b','v35b']:
  print(v,len(ids),sum(names[v][i]-med[i]for i in ids),sum(names[v][i]>med[i]for i in ids),round(st.mean((names[v][i]-st.mean(a[i]))/st.stdev(a[i])for i in ids if st.stdev(a[i])>1e-7),3))
for f in [sum,st.mean,st.median]:print(f.__name__,*[round(f(x),5)for x in zip(*s)])
print('time vs mean, seed vs official correlations',st.correlation(*zip(*[(t[1],t[6])for t in s])),st.correlation(*zip(*[(t[2],t[7])for t in s])))
for v in late:
 print(v,round(sum(names[v].values()),3),sum(t<3000 for t in tim[v].values()),round(st.mean(math.log2(t/4500)for t in tim[v].values()),3),sum(names[v][i]==names['v27b'][i]for i in names[v]))

import statistics as st,csv,math,collections as co
z=co.defaultdict(dict);times=co.defaultdict(list)
for x in csv.DictReader(open('../../results/official_results.csv')):
 z[x['version']][int(x['test'])]=float(x['points']);times[x['version']].append(int(x['time_ms']))
ids=list(range(1,26));m=co.defaultdict(lambda: co.defaultdict(list))
for f in ('final','second'):
 for r in csv.DictReader(open('../v22/'+f+'.csv')):
  if r['family'].startswith('proxy'):m[r['arm']][int(r['file'].split('_')[1])].append(float(r['points']))
a,b,c='v20 v21 v22'.split()
for v in (a,b,c):print(v,round(sum(z[v].values()),10),st.mean(times[v]))
print('optimistic combination',sum(max(v[i] for v in z.values()if i in v)for i in ids))
for u,v in ((b,a),(c,a),(c,b)):
 d=[z[u][i]-z[v][i]for i in ids];h=[st.mean(m[u][i])-st.mean(m[v][i]) for i in ids]
 print(u,v,'delta W L SE',round(sum(d),4),sum(q>1e-8 for q in d),sum(q< -1e-8 for q in d),round(st.stdev(d)*5,3),'proxy corr MAE flat',*[round(j,4)for j in [sum(h),st.correlation(h,d),st.mean(abs(x-y)for x,y in zip(h,d)),st.mean(map(abs,d))]])
 if u==c and v==a:
  with open('miss.csv','w')as f:
   w=csv.writer(f);w.writerow(['test','ms','actual','proxy','error'])
   for i,y,x,t in zip(ids,d,h,times[u]):w.writerow([i,t,y,x,x-y])
  print('worst',sorted((round(y,3),i)for i,y in zip(ids,d))[:6], 'best',sorted((round(y,3),i)for i,y in zip(ids,d))[-5:])
  for p in (times[u],[x-y for x,y in zip(times[u],times[v])],[z[b][i]-z[a][i] for i in ids]):print(round(st.correlation(d,p),3))

import sys,csv,statistics as st,collections as co,random,math
totals=co.defaultdict(list)
for name in sys.argv[1:]:
 rows=co.defaultdict(dict)
 for r in csv.DictReader(open(name+'.csv')):
  rows[r['file']][r['arm']]=float(r['points'])
 n=max(map(len,rows.values()))
 for k,v in rows.items():
  if len(v)<n:continue
  c=[x for a,x in v.items()if a.split(':')[0]=='v27b']
  z=st.mean(c)
  for a,x in v.items():
   totals[a].append((k,x,v['v27b'],z))
for a,r in totals.items():
 if len(r)<70:continue
 print(a,len(r),'mean',round(25*st.mean(t[1]for t in r),4))
 for j in [2,3]:
  u=co.defaultdict(list)
  for t in r:u[t[0].split('_')[1]].append(t[1]-t[j])
  vals=list(map(st.mean,u.values()))
  print('vs',j,*[round(v,4)for v in [25*st.mean(vals),25*st.stdev(vals)/math.sqrt(len(vals))]],sum(t[1]>t[j]for t in r),sum(t[1]<t[j]for t in r),sum(t[1]==t[j]for t in r),sum(x>0 for x in vals),sum(x<0 for x in vals))

import sys,csv,collections as co,statistics as st
d=co.defaultdict(list)
for r in csv.DictReader(open(sys.argv[1]+'.csv')):
 d[r['arm']].append(r)
for a,v in d.items():
 print(a,'n phase penalty raw − final, simple − final, beam − final, first − final, oracle over final, n wins, calls, sec, failed')
 by=co.defaultdict(list)
 for i in range(1,7):
  r=[x for x in v if i==int(x['phase'])]
  ok=[x for x in r if float(x['beam'])]
  diff=[float(x['beam'])-float(x['full'])for x in ok]
  for x in ok:by[x['key']].append(max(0.,float(x['beam'])-float(x['full'])))
  print(len(r),i,round(st.mean(float(x['pen'])for x in r),1),*[round(sum(float(x[z])-float(x['full'])for x in ok if float(x[z]))/4,3)for z in ['raw','simple','beam','first']], round(sum(max(0,y)for y in diff)/4,4),sum(y>1e-7 for y in diff),round(st.mean(float(x['n'])for x in r),2),round(st.mean(float(x['time'])for x in r),4),len(r)-len(ok))
 print('best snapshot vs full',round(sum(map(max,by.values()))/4,4))

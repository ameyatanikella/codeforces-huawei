import sys,csv,collections as co
for group in sys.argv[1:]:
 d=co.defaultdict(dict)
 for arm,k,val,*q in csv.reader(open(group+'.csv')):
  d[k][arm]=float(val)
 top=max(next(iter(d.values())),key=lambda j:sum(a[j] for a in d.values()))
 oracle=sum(max(a.values()) for a in d.values()); high=sum(a[top]for a in d.values())
 print(group,'winner',top,round(high,4),'oracle',round(oracle,4),'count',sum(max(a.values())>0 for a in d.values()))
 print(', '.join(k[7:9]+' '+str(round(a[top],4))+'/'+str(round(max(a.values()),4)) for k,a in d.items() if max(a.values())>.001))

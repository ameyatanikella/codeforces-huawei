import csv,statistics as st,sys
for name in sys.argv[1:]:
 print(name,'rows cpu_med cpu_min wall_max paired_short')
 r=list(csv.DictReader(open('bin/cf_local/runs/'+name+'/scores.csv')))
 for a in sorted({v['arm'] for v in r}):
  l=[float(v['cpu'])for v in r if v['arm']==a]
  w=[float(v['time'])for v in r if v['arm']==a]
  print('%12s'%a,len(l),round(st.median(l),3),round(min(l),3),round(max(w),3),sum(x<1.45 for x in l))

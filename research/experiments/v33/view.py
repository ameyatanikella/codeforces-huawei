import csv,statistics as st
d=list(csv.DictReader(open('diag.csv')))
for i in range(11):
 r=[x for x in d if int(x['tranche'])==i]
 def sm(k):return sum(float(x[k])for x in r)
 print(i,len(r),*[round(sm(k)/1e6,2) for k in 'iter attempts recursions chainSuccess blocked candidates windows accepted'.split()],round(sm('feasible')/(sm('samples')or 1),3),round(sm('violations')/(sm('samples')or 1),2),round(sm('best'),3),round(sm('current'),3),round(sm('invT')/25,2))

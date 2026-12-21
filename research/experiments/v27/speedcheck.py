import csv,statistics as st, math
z={}
for r in csv.DictReader(open('speed.csv')):
 assert r['valid']=='1'
 z.setdefault((r['family'],r['file']),{})[r['arm']]=r
for a,b in [('bfast','st20'),('newfast','newt')]:
 def count(x):return int(x['log'].replace('/',' ').split()[-1])
 rates=[count(row[a])/count(row[b])-1 for row in z.values() if count(row[b])]
 d=[float(row[a]['points'])-float(row[b]['points'])for row in z.values()]
 print(a,b,len(rates),st.mean(rates),st.median(rates),st.stdev(rates)/len(rates)**.5,25*st.mean(d),25*st.stdev(d)/len(d)**.5)

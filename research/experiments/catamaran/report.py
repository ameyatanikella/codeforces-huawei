import csv,sys,statistics
s=[{} for _ in range(5)]
for r in csv.DictReader(open(sys.argv[1])):s[int(r['rep'])][int(r['case'])]=float(r['score'])
for j,k in [(4,0),(4,1),(4,2),(1,3)]:
 ds=[s[j][i]-s[k][i] for i in s[j] if i in s[k]]
 if ds:print(j,k,len(ds),sum(x>1e-8 for x in ds),sum(x<-1e-8 for x in ds),round(sum(ds),4),round(statistics.mean(ds)*25,4))
print([(i,round(s[4][i]-s[0][i],3)) for i in sorted(s[4]) if i in s[0]])

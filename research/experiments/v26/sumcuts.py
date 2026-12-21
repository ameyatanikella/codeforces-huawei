import csv
r=list(csv.DictReader(open("census.csv")))
for a in sorted(set(z['arm'] for z in r)):
 s=[z for z in r if z['arm']==a]
 print(a,len(s),*(sum(int(z[c])for z in s)for c in ['valid3','valid4']),*(round(sum(float(z[c])for z in s),6)for c in ['best3','best4']),round(sum(max(float(z['best3']),float(z['best4'])) for z in s),6),sum(max(float(z['best3']),float(z['best4']))>1e-9 for z in s))

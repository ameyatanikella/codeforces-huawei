from pathlib import Path
import csv
d=Path(__file__).parent
a=[]
for p in sorted(d.glob('*.csv')):
 if 'arm,time,points,cost,budget' not in p.open().readline():continue
 q=list(csv.DictReader(p.open()))
 names=set((r['case'],r['arm'],r['seed'])for r in q)
 assert len(q)==len(names)
 valid=sum(0<=int(r['cost'])<=int(r['budget'])and float(r['points'])>0 for r in q)
 assert valid==len(q)
 n=len({v[0]for v in names});k=len({v[1]for v in names});m=len({v[2]for v in names})
 assert m==4 and len(q)==m*n*k
 a.append([p.stem,n,m,k,len(q),valid])
with(d/'coverage.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('trial cases seeds builds total legal'.split());w.writerows(a)
print(len(a),sum(j[-1]for j in a),'legal')

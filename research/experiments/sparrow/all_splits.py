from pathlib import Path
from decimal import Decimal
import sys,csv
d=Path(__file__).parent
n=int(sys.argv[1])
o=(d/'runs.tsv').read_text().splitlines()[:n];assert len(o)==n
print(n)
a=[]
for l in o:
 k,t=l.split()[:2]
 cases=list(csv.DictReader((d/(k+'.csv')).open()))
 assert [int(x['test'])for x in cases]==list(range(1,26))
 a.append([Decimal(x['points'])for x in cases])
for l,v in zip(o,a):
 print(l.split()[1],*[int(((x-y)*10000000000).to_integral_value())for x,y in zip(v,a[0])])
for group in sys.argv[2:]:print(*group.split('-'))

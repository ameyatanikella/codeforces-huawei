"""Receipt for the user's run where we verified rendered source equality."""
from pathlib import Path
import csv,fcntl,hashlib,statistics as st
from decimal import Decimal as Dec,ROUND_HALF_UP
D=Path('research/experiments/meridian')
raw=Path('versions/compact/kagu.cpp').read_bytes().rstrip()
h=2166136261
for t in raw:h=((h^t)*16777619)&0xffffffff
assert len(raw)==64333 and h==0x1fc33ae7
data='''1,4656,48,48.1404558076 2,4687,49,43.9780869316 3,4671,50,35.320050097 4,4703,48,33.1592249043 5,4687,49,30.0994229569 6,4671,50,38.7166199736 7,4656,46,32.0924080949 8,4687,48,39.8492413239 9,4718,49,29.4117244959 10,4687,50,37.7498165979 11,4687,47,46.9753713496 12,4703,50,27.5862116987 13,4703,50,25.4574629825 14,4687,49,47.0219636808 15,4734,50,44.6627948472 16,4687,47,36.1324442469 17,4703,49,33.4904286439 18,4750,50,30.1846242903 19,4671,48,40.4870089744 20,4656,59,29.2808911263 21,4703,48,41.2523519581 22,4687,49,29.9088241165 23,4734,50,36.8768740065 24,4656,47,47.8741017224 25,4734,50,27.8180610625'''
name='kagu_repeat402987961_g23'
repeat=[[name]+r.split(',') for r in data.split()]
assert [int(r[1])for r in repeat]==list(range(1,26))
def score(r):return Dec(r[4]).quantize(Dec('.001'),rounding=ROUND_HALF_UP)
assert sum(map(score,repeat))==Dec('913.524') and max(int(r[2])for r in repeat)==4750
with open('research/results/official_results.csv','a+',newline='')as f:
 fcntl.flock(f,fcntl.LOCK_EX);f.seek(0)
 rows=list(csv.reader(f));exists=[r for r in rows if r[0]==name]
 first=[r for r in rows if r[0]=='kagu_g23'];assert len(first)==25 and sum(map(score,first))==Dec('914.101')
 if not exists:csv.writer(f).writerows(repeat);f.flush()
 else:assert exists==repeat
for ref in [first]+[[r for r in rows if r[0]==tag+'_g23']for tag in ['apexr1a','mr14']]:
 d=[float(y[-1])-float(x[-1])for x,y in zip(ref,repeat)]
 print(ref[0][0],'WLT',sum(y>1e-8 for y in d),sum(y<-1e-8 for y in d),sum(abs(y)<1e-8 for y in d),'total',round(sum(d),4),'SE',round(st.stdev(d)*5,4),'worst',sorted([(round(q,4),k+1)for k,q in enumerate(d)])[:5])
print('individual-run sigma under an independent common-mean model',round((sum((float(x[-1])-float(y[-1]))**2 for x,y in zip(first,repeat))*.5)**.5,3))

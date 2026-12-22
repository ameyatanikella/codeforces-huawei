"""Receipt for the user's run where we verified rendered source equality."""
from pathlib import Path
import csv,fcntl,hashlib,statistics as st
from decimal import Decimal as Dec,ROUND_HALF_UP
D=Path('research/experiments/meridian')
raw=Path('versions/compact/grosbeak.cpp').read_bytes().rstrip()
h=2166136261
for t in raw:h=((h^t)*16777619)&0xffffffff
assert len(raw)==64268 and h==0xc170c3d2
data='''1,4656,48,48.1550477485 2,4687,49,44.0153094374 3,4718,50,35.2487962367 4,4671,48,33.1926576891 5,4703,49,30.0942041373 6,4703,50,38.8726742232 7,4640,46,32.1149524413 8,4703,48,39.8476984471 9,4687,49,29.4474817264 10,4718,51,37.8748921194 11,4687,47,47.0107689109 12,3546,50,27.5667232502 13,4687,50,25.4595343399 14,4687,49,46.9588215064 15,4703,50,44.6945662013 16,4656,47,36.1377321729 17,4734,49,33.4849543714 18,4718,50,30.197349613 19,4703,48,40.4160885708 20,4671,58,29.2808911263 21,4656,48,41.240726704 22,4671,49,29.9166235615 23,4671,50,36.939841382 24,4671,47,47.8741017224 25,4671,50,27.8388611378'''
name='grosbeak_repeat402982333_g23'
repeat=[[name]+r.split(',') for r in data.split()]
assert [int(r[1])for r in repeat]==list(range(1,26))
def score(r):return Dec(r[4]).quantize(Dec('.001'),rounding=ROUND_HALF_UP)
assert sum(map(score,repeat))==Dec('913.884') and max(int(r[2])for r in repeat)==4734
with open('research/results/official_results.csv','a+',newline='')as f:
 fcntl.flock(f,fcntl.LOCK_EX);f.seek(0)
 rows=list(csv.reader(f));exists=[r for r in rows if r[0]==name]
 first=[r for r in rows if r[0]=='grosbeak_g23'];assert len(first)==25 and sum(map(score,first))==Dec('913.623')
 if not exists:csv.writer(f).writerows(repeat);f.flush()
 else:assert exists==repeat
for ref in [first]+[[r for r in rows if r[0]==tag+'_g23']for tag in ['apexr1a','mr14']]:
 d=[float(y[-1])-float(x[-1])for x,y in zip(ref,repeat)]
 print(ref[0][0],'WLT',sum(y>1e-8 for y in d),sum(y<-1e-8 for y in d),sum(abs(y)<1e-8 for y in d),'total',round(sum(d),4),'SE',round(st.stdev(d)*5,4),'worst',sorted([(round(q,4),k+1)for k,q in enumerate(d)])[:5])
print('individual-run sigma under an independent common-mean model',round((sum((float(x[-1])-float(y[-1]))**2 for x,y in zip(first,repeat))*.5)**.5,3))

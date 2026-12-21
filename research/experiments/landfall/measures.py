import csv,statistics as st,math,sys
from pathlib import Path
d=Path(__file__).parent
job='map_A'
w=[]
for r in csv.DictReader((d/(job+'.csv')).open()):
 key='_'.join(r[k]for k in ('case','seed','arm'))
 z=list(map(float,(Path('bin/stride')/job/(key+'.log')).read_text().split()))
 if len(z)!=12:continue
 times=z[::2]
 gains=[math.exp(f-z[-1])*float(r['points'])for f in z[1::2]]
 w.append([r['case'],r['seed'],*[times[j]-times[j-1]for j in range(1,6)],*[gains[j]-gains[j-1]for j in range(1,6)]])
with (d/'stage.csv').open('w',newline='')as f:
 writer=csv.writer(f);writer.writerow('case seed anneal_s trellis_s band_s merge_s polish_s anneal trellis band merge polish'.split());writer.writerows(w)
for key,x in [('all',w),('wide',[r for r in w if r[2]>1.46]),('other',[r for r in w if r[2]<=1.46])]:
 if not x:continue
 print(key,len(x),'avg ms',*[round(1000*st.mean(l),1)for l in list(zip(*x))[2:7]],'mean Δ25',*[round(25*st.mean(l),4)for l in list(zip(*x))[7:]],'hits',*[sum(x>1e-10 for x in l)for l in list(zip(*x))[7:]])

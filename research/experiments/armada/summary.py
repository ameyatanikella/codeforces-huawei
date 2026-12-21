from pathlib import Path
import statistics as st,csv
base=Path('research/experiments')
out=[]
for trial,name in [('catamaran/s0','catamaran'),('regatta/s1','regatta'),('flotilla/s2','flotilla'),('flotilla/s3','flotilla'),('armada/paired','flotilla2'),('armada/paired','armada')]:
 rows=list(csv.DictReader((base/(trial+'.csv')).open()))
 def panel(k):return {int(r['case']):float(r['score']) for r in rows if r['arm']==k or r['rep']==k}
 a=panel(name)
 def delta(k):
  b=panel(k)
  return [a[i]-b[i] for i in a if i in b]
 d=delta('spinnaker')
 if not d:continue
 out.append([name,trial,len(d),sum(x>1e-8 for x in d),sum(x< -1e-8 for x in d)]+[round(sum(delta(k)),5) for k in ['spinnaker','1','3','v36d']])
 print(*out[-1])
if len(rows)==150:
 with (base/'armada/summary.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['variant','panel','cases','wins','losses','delta_spinnaker','delta_v38_1','delta_v38_2','delta_v36d']);w.writerows(out)

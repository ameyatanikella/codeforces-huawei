from pathlib import Path
import csv,statistics as st,collections
folder=Path(__file__).resolve().parent
with (folder/'comparison.csv').open('w') as f:
 w=csv.writer(f);w.writerow(['panel','arm','matched_inputs','wins','ties','losses','delta_per25','se_per25','delta_without_largest_win_per25'])
 for name in ['pulse','splice','deep','qualify','escape','shelf','novel','split','confirm','echo','learn','tilt','finalcheck','round2']:
  p=folder/(name+'.csv')
  if not p.exists():continue
  d=collections.defaultdict(dict)
  for r in csv.DictReader(p.open()):d[r['name']][r['case']]=float(r['points'])
  for key in sorted(d):
   if key=='base':continue
   delta=sorted(v-d['base'][i] for i,v in d[key].items() if i in d['base'])
   n=len(delta)
   if n<2:continue
   w.writerow([name,key,n,sum(x>0 for x in delta),delta.count(0),sum(x<0 for x in delta),round(st.mean(delta)*25,5),round(st.stdev(delta)*25/n**.5,5),round(st.mean(delta[:-1])*25,5)])

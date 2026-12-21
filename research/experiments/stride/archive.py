from bench import read,st,math,sys
from pathlib import Path
import csv,hashlib
from collections import defaultdict
root=Path('research/experiments')
for key,rows in [('orbit',[('fusion1','share','screen50'),('hold1','orbit','hold100'),('lake1','orbit','retest50'),('mirror1','orbit','direction50'),('hold2','orbit','second100')]),('prism',[('mirror2','projection','screen50'),('hold2','prism','hold100'),('duplex1','prism','combined50')])]:
 out=root/key
 with (out/'comparison.csv').open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow(['version','suite','case_seed_or_set','seconds','trial','cases','wins','ties','losses','delta_per25_vs_mean_of_v39b_and_repeat','se_per25_within_family','s00_delta','s01_delta','s02_delta','s03_delta'])
  for tag,k,label in rows:
   src=Path('bin/stride')/tag
   if not (src/'scores.csv').exists():continue
   a=read(tag)
   if k not in a or len(a[k])!=int(''.join(i for i in label if i.isdigit())):continue
   b=(src/'cmd.txt').read_text().split()
   assert set(a[k])==set(a['v39b'])==set(a['repeat'])
   d={case:x-.5*(a['v39b'][case]+a['repeat'][case])for case,x in a[k].items()}
   g=defaultdict(list)
   for case,x in d.items():g[case[:3]].append(x)
   se=math.sqrt(sum(st.variance(y)/len(y) for y in g.values()))
   by=[sum(v for case,v in d.items() if case[5:7]=='%02d'%t) for t in range(int(b[3]))]
   w.writerow([key,label,{'bin/stride/future':'12260219','bin/stride/holdprism':'12181752'}.get(b[2],b[2]),b[4],k,len(d),sum(x>1e-7 for x in d.values()),sum(abs(x)<=1e-7 for x in d.values()),sum(x< -1e-7 for x in d.values()),round(25*st.mean(d.values()),6),round(se,6),*[round(v,6)for v in by]])
   (out/(label+'.csv')).write_bytes((src/'scores.csv').read_bytes())

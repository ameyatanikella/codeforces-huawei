from pathlib import Path
import csv,statistics as st,sys
from collections import defaultdict
d=Path('bin/altitude')/sys.argv[1]
r=defaultdict(list)
S={}
for row in csv.DictReader(open(d/'scores.csv')):
 f,k=row['file'],row['arm']
 s=(d/(k+'_'+f+'.log')).read_text().split()
 if not s or s[0]!='seed':continue
 S[f,k]=float(s[1])
 r[k].append([float(s[1]),float(s[2])*1000,float(row['points'])])
for k,L in sorted(r.items()):print(k,len(L),*[round(st.mean(v),5)for v in zip(*L)])

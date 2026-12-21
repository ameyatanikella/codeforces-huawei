import csv,statistics as st,math,sys
from collections import defaultdict
s=defaultdict(dict)
for r in csv.DictReader(open(sys.argv[1])):
 s[r['family'],r['file']][r['arm']]=r
for base in ('v20','v22','proto'):
 samples=[(key,float(a['v23']['points'])-float(a[base]['points'])) for key,a in s.items() if base in a and 'v23' in a]
 if len(samples)<5:continue
 print(base)
 for which in ('profile','unplanted','controlled','all'):
  def label(x):return 'profile' if x.startswith('proxy')else ('controlled'if x in ['gain','hazard','ties','roles','budget']else 'unplanted')
  d=sorted((v,k)for k,v in samples if which=='all'or label(k[0])==which)
  if len(d)<3:continue
  u=[x for x,k in d];n=len(u);b=max(1,int(n*.05))
  print(which,n,'mean/trimmed/omit best/min/max',*[round(x,4)for x in [25*st.mean(u),25*st.mean(u[b:-b]),25*st.mean(u[:-1]),u[0],u[-1]]])
  if which=='profile':print('runs',*[round(sum(x for x,k in d if k[0]==g),4)for g in sorted({k[0] for x,k in d})])
  if which=='all':print('extremes',d[:1],d[-1:])

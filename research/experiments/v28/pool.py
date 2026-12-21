import csv,statistics as st,math,collections
from compare import compare
with open('pooled.csv','w')as f:
 w=None
 for fn in ['confirm.csv','confirm_b.csv']:
  for r in csv.DictReader(open(fn)):
   if not w:w=csv.DictWriter(f,list(r));w.writeheader()
   if r['arm']=='holes':r['arm']='v28b'
   if fn=="confirm_b.csv" and not r["family"].startswith("proxy"):r["file"]="world286_"+r["file"]
   w.writerow(r)
for tag in ['v27b','v28']:
 compare('pooled.csv','v28b',tag)
compare('pooled.csv','v28','v27b')

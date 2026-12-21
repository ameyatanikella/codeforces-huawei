from pathlib import Path
import csv, math, sys, collections, statistics as st
for tag in sys.argv[1:]:
 z=collections.defaultdict(dict);props=collections.defaultdict(list)
 for r in csv.DictReader(open('research/results/v47/'+tag+'.csv')):
  z[r['name']][r['arm']]=r
 for key,rows in z.items():
  if 'release' not in rows or 'v38_original' not in rows or 'repeat' not in rows:continue
  p=rows['release'];i=int(p['profile'])
  def mean(k):return st.mean(float(rows[q][k])for q in ['v38_original','repeat'])
  s=float(p['score']);v=s-mean('score');c=(mean('cost')-float(p['cost']))*s;e=(mean('risk')-float(p['risk']))*s*.002
  props[i].append([v,c,e,v-c-e])
 print(tag,'change cost risk quality')
 for i in sorted(props):
  print(i,*('%+.4f'%st.mean(a)for a in zip(*props[i])))

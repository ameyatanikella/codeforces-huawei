from pathlib import Path
import csv,sys,statistics as st,collections as co,math,os,random
name=sys.argv[1]
p=co.defaultdict(dict)
for r in csv.DictReader(open(name+'.csv')):
 p[r['file']][r['arm']]=r
arms=['fullhist','rapid']+sys.argv[2:]
for arm in arms:
 if arm not in next(iter(p.values())):continue
 g=co.defaultdict(list)
 for k,v in sorted(p.items()):
  if arm not in v or 'v27b' not in v:continue
  a,b=v[arm],v['v27b'];t=float(a['points']);q=float(b['points']);s=t-q
  u=s/(math.log(t/q)) if s and t*q>0 else q
  tok=u*(int(b['cost'])-int(a['cost']))/int(b['B'])
  risk=.002*u*(float(b['E'])-float(a['E']))
  group=k.split('_')[0]
  g[group].append([s,s-tok-risk,tok,risk])
 print(arm,'# Δ per25 G C E WLT')
 for group,z in sorted(g.items()):
  print(group,len(z),*[round(st.mean(v)*25,3)for v in zip(*z)],*[sum((x[0]>0)-(x[0]<0)==i for x in z)for i in (1,-1,0)])

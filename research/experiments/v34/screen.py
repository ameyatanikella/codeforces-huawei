import sys,csv,statistics as t,collections,math
for fn in sys.argv[1:]:
 tab=collections.defaultdict(dict)
 for r in csv.DictReader(open(fn+'.csv')):
  assert int(r['valid']),r
  tab[r['file']][r['arm']]=r
 def parts(u,v):
  p=float(u['points']);d=float(v['points'])-p
  f=d/math.log1p(d/p)if d else p
  r=.002*f*(float(u['risk'])-float(v['risk']))
  c=f*(int(u['cost'])-int(v['cost']))/int(u['B'])
  return d,d-r-c,c,r
 for arm in sorted(set.intersection(*[set(z)for z in tab.values()])-{'v27b'}):
  vals=[parts(z['v27b'],z[arm]) for z in tab.values()]
  gp=collections.defaultdict(list)
  for z,row in zip(tab.values(),vals):gp[z[arm]['group']].append(row[0])
  print(arm,len(vals),*[round(t.mean(x)*25,4)for x in zip(*vals)],round(25*t.stdev([x[0]for x in vals])/len(vals)**.5,4),[sum((x[0]>0)-(x[0]<0)==i for x in vals)for i in (1,-1,0)],*[k+str(round(25*t.mean(v),3))for k,v in sorted(gp.items())])

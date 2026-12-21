from panel import *
for tag in sys.argv[1:]:
 manifest=json.loads((b/tag/'manifest.json').read_text())
 rs=collections.defaultdict(list)
 for row in csv.DictReader((d/(tag+'.csv')).open()):
  a=row['arm']
  if not a.startswith('snap'):continue
  m=re.search(r'graph (.*)',(b/tag/(row['name']+'.'+str(manifest['arms'].index(a))+'.log')).read_text())
  if m:
   q,f,s,t,r=map(float,m[1].split());w=float(row['score'])
   rs[a].append([q*w,f*w,s,t,r*w])
 for a,v in rs.items():
  print(a,len(v),'base vs new, max_s, delta, count',*(round(sum(q),6) for q in zip(*v) if q==tuple(t[0] for t in v)or q==tuple(t[1] for t in v)),*(round(max(t[j] for t in v),4)for j in (2,3)),round(sum(t[-1]for t in v),6),sum(t[-1]>1e-10 for t in v))

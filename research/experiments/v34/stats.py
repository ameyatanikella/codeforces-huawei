from pathlib import Path
import statistics as st,random,csv,collections,math,sys
def run(fn):
 d=collections.defaultdict(dict)
 for x in csv.DictReader(open(fn+'.csv')):
  i,g,a=int(x['profile']),x['group'],x['arm']
  assert a not in d[i,g]
  d[i,g][a]=x
 arms=set.union(*(set(q)for q in d.values()))
 assert all(set(q)==arms for q in d.values())
 assert len(d)in (100,50)and len(set(i for i,g in d))==25
 for a in sorted(arms-{'v27b'}):
  def part(i,g):
   v=d[i,g];t=v[a];u=v['v27b']
   p=float(u['points']);m=float(t['points'])-p
   if min(p,p+m)<=0:return m,0.,0.,0.
   w=m/math.log1p(m/p)if m else p
   assert t['B']==u['B']
   c=w*(int(u['cost'])-int(t['cost']))/int(u['B'])
   r=w*.002*(float(u['risk'])-float(t['risk']))
   return m,m-c-r,c,r
  p={k:part(*k)for k in d}
  for group in ['all','legacy','alt','free','chain']:
   rows={k:x for k,x in p.items()if group=='all'or k[1]==group}
   means=[25*st.mean(q)for q in zip(*rows.values())]
   robust=25*st.mean(x[0]+.5*(float(d[k]['v27b']['points'])-float(d[k]['repeat']['points'])) for k,x in rows.items())
   vals=collections.defaultdict(list)
   for (i,g),x in rows.items():vals[i].append(x[0])
   z=[st.mean(vals[i])for i in sorted(vals)];n=len(z)
   rng=random.Random(88341)
   boot=sorted(25*sum(rng.choices(z,k=n))/n for _ in range(12000))
   low,high=boot[299],boot[11699]
   worst=25*(sum(z)-max(z))/(n-1)
   counts=[sum((q[0]>0)-(q[0]<0)==j for q in rows.values())for j in [1,-1,0]]
   line=[fn,a,group,len(rows),n,*counts,*[round(x,7)for x in [*means,robust,low,high,worst]]]
   w.writerow(line)
   if group=='all' or a=='v34':print(*line)
  rr=[v[a]for v in d.values()]
  if a=='v34':print('candidate max wall cpu RSS',*[max(float(r[k])for r in rr)for k in ['wall','cpu','mb']])
 for (i,g),q in sorted(d.items()):
  x=q['v34'];u=q['v27b'];rep=q['repeat']
  detail.writerow([fn,i,g,u['points'],rep['points'],x['points'],round(float(x['points'])-float(u['points']),10),x['wall'],x['cpu'],x['mb'],x['valid']])
with open('comparison.csv','w')as out,open('holdout.csv','w')as per:
 w=csv.writer(out);w.writerow('panel arm group n profiles wins losses ties delta quality cost risk delta_two_controls p025 p975 min_leave_one_out'.split())
 detail=csv.writer(per);detail.writerow('panel profile group v27b v27b_repeat v34 delta wall cpu mib valid'.split())
 for f in sys.argv[1:]:run(f)

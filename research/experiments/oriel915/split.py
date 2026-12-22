"""Score in points decomposed exactly by the logarithmic mean."""
from bench import *
def decompose(tag,cand,refs):
 rows=collections.defaultdict(dict)
 for r in csv.DictReader((D/(tag+'.csv')).open()):
  rows[r['case']][r['arm']]=[float(r[k])for k in ('score','cost','budget','gain','risk')]
 result=collections.defaultdict(list);w=[]
 for k,arms in rows.items():
  if not all(q in arms for q in refs+[cand]):continue
  ps,c,b,g,r=arms[cand]
  vv=[]
  for other in refs:
   p0,y,_,z,x=arms[other]
   if min(ps,p0)<1e-6:continue
   w=math.log(ps/p0)
   factor=25*((ps-p0)/w if w else ps)
   c0=(y-c)*factor/b
   r0=(x-r)*factor*.002
   q0=25*(ps-p0)-c0-r0
   vv.append([25*(ps-p0),c0,q0,r0,q0+r0])
  if vv:
   t=list(map(st.mean,zip(*vv)))
   for j in [k.split('/')[0],'ALL']:result[j].append(t)
 print(tag,cand,'vs',','.join(refs),'n score       cost       gain      risk     gain+risk')
 for j,v in sorted(result.items()):
  if len(v)<2:continue
  print('%-12s%3d'%(j,len(v)),*['%+.2f/%.2f'%(st.mean(w),st.stdev(w)/len(w)**.5)for w in zip(*v)])
if __name__=='__main__':
 for a in sys.argv[3:]:decompose(sys.argv[1],a,sys.argv[2].split(','))

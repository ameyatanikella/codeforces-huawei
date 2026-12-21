"""Controlled charged and uncharged transitions. Validate the sampler
checks and report a contrast for each intended intervention."""
from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n=r['name'];c=r['case'];s=float(r['points'])
   assert s>0,(t,c,n)
   if not n.startswith(('talus:','talusStrict:')):continue
   seq=next(l for l in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('talus '))
   it,ac,*z=map(int,seq.split()[1:])
   mode=int(n.partition(':')[-1])
   assert 0<ac<=it and len(z)==15
   for j,opt in enumerate([8,8,16,4,2]):
    a,u,q=z[3*j:3*j+3]
    assert 0<=u<=a and 0<=q<=(a if 'talusFull'in tags else a//37)
    if not mode&opt:assert u==0
    if mode&1 and j==4:assert a==0
    if not mode&16384:assert q==0
   rows[t,c][mode&16383]=[25*s,100*math.log(it),100*math.log(ac)]+z
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(m)==modes for m in rows.values())
 print(len(rows),'cases',len(modes),'choices')
 for j,k in enumerate(['swap','cross','lift','pivot','arch']):
  a,u,q=map(sum,zip(*(v[3+3*j:6+3*j]for r in rows.values()for v in r.values())))
  print(k,a,'transitions',u,'adjusted',q,'verified')
  if 'talusFull'in tags:assert u>0 and q>=u
  if 'talusCheck'in tags and j!=0:assert u>0 and q>0
 print('contrast  mean     SE    W/L   logWork% logAccept%  by panel')
 for i,j in [(1,0),(2,0),(128,0),(256,0),(4,0),(8,0),(16,0),(24,0),(28,0),(30,0),(62,0),(62,30),(62,2),(29,1),(29,30),(512,0),(513,1),(541,29),(541,0),(514,2),(542,30),(158,30),(286,30)]:
  if i not in modes or j not in modes:continue
  a,l,s=map(list,zip(*([x-y for x,y in zip(r[i][:3],r[j][:3])]for r in rows.values())))
  print('%3d/%3d %+.4f %.4f %3d/%3d %+.2f %+.2f'%(i,j,st.mean(a),st.stdev(a)/len(a)**.5,sum(t>1.e-7 for t in a),sum(t< -1.e-7 for t in a),st.mean(l),st.mean(s)),
      ' '.join('%+.3f'%st.mean(r[i][0]-r[j][0]for(t,c),r in rows.items()if t==h)for h in tags))
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','ibisbill_min','spoonbill_min','hawfinch_min','talus:0','talus:1','talus:62','talus:541'])
if __name__=='__main__':analyze(sys.argv[1:])

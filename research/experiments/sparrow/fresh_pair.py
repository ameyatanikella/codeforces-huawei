"""Report only fully observed pairs on each group. Earlier pilots used
to choose treatments are excluded. Every forecast uses generated cases."""
from duels import *
import random
def main(tags,names):
 a=read(tags);print('Joined runs',len(a),'for',' '.join(tags))
 weights={};meta={};seen=set()
 for key,g in a.items():
  t,c=key
  folder='foreshore'if t.startswith('solsticeF')else'bayfield'if t.endswith('B')else'headland'if t=='skeinFlow'else t
  if folder not in meta:
   meta[folder]={r['id']:r for r in json.load(open(b/folder/'manifest.json'))['cases']}
  r=meta[folder][c]
  assert r['sha'] not in seen and r['sha']==hashlib.sha256((b/folder/(c+'.in')).read_bytes()).hexdigest()
  assert int(g['dunlin_min']['budget'])==r['budget']
  seen.add(r['sha'])
  weights[key]=r['family']
 print(len(seen),'distinct inputs',len(set(weights.values())),'generator profiles')
 rng=random.Random(61258317)
 for n in names:
  for ref in ('dunlin_min','kagu_min'):
   u=matchup(a,n,ref,weights)
   by=defaultdict(list)
   for k,r in a.items():
    x=float(r[n]['points']);left=float(r[ref]['points']);right=float(r[ref+':r']['points'])
    by[weights[k]].append(25*(x-.5*(left+right)))
   m=[(sum(v),len(v))for v in by.values()]
   def replicate(sample):
    return sum(t for t,c in sample)/sum(c for t,c in sample)
   assert abs(replicate(m)-u['score'])<1.e-9
   boot=sorted(replicate(rng.choices(m,k=len(m)))for _ in range(3000))
   print(n,ref,compact(u),'family bootstrap interval','%+.3f %+.3f'%(boot[75],boot[-76]))
  y=[]
  for k,g in a.items():
   t=float(g[n]['points']);xs=[t-float(g[h]['points'])for h in ['dunlin_min','dunlin_min:r','kagu_min','kagu_min:r']]
   y.append(xs)
  print(n,'above all four',sum(min(r)>1.e-8 for r in y),'below all four',sum(max(r)<-1.e-8 for r in y))
if __name__=='__main__':main(sys.argv[1:],['redwing_min','pratincole_min'])

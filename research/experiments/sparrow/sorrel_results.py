"""Filter changes are measured in place. Final scores and the number
of attempted roots include all subsequent effects on the live search."""
from release_pairs import *
b=Path('bin/sparrow')
def summarize(tags):
 groups=defaultdict(dict);verified=0
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   c,k,p=r['case'],r['name'],float(r['points']);assert p>0,(c,k)
   if not k.startswith('sorrel:'):continue
   line=next(l.split()for l in(b/t/(c+'_'+k+'.log')).read_text().splitlines()if l.startswith('sorrel '))
   it,a,offers,credits,changed,rejected,e,roots,w=map(int,line[1:])
   m=int(k.split(':')[-1])
   assert 0<=w<=roots<=e and 0<=rejected<=changed<=credits<=offers and a<=it
   if not m&1:assert not credits
   if m&16:assert not rejected
   if m&16384:verified+=credits
   groups[t,c][m&16383]=[25*p,100*math.log(it),100*math.log(a),100*math.log(max(1,roots)),100*w/max(1,roots),e/max(1,roots),100*changed/max(1,credits),100*rejected/max(1,credits)]
 modes=sorted(next(iter(groups.values())))
 assert all(sorted(v)==modes for v in groups.values())
 if 'sorrelCheck'in tags:assert verified>0
 print(len(groups),'cases',len(modes),'options',verified,'checked credits')
 print('delta    points     SE    W / L   logIter% logAcc% logRoot% success% depth  change% prune%')
 for i,j in [(1,0),(2,0),(3,1),(4,0),(7,3),(9,1),(17,1),(32,0),(39,7),(47,39),(47,0),(64,0),(65,64),(67,64),(128,0),(129,128),(131,3),(131,0),(135,7),(167,39)]:
  if i not in modes or j not in modes:continue
  r=list(zip(*([x-y for x,y in zip(v[i],v[j])]for v in groups.values())))
  x=r[0]
  print('%3d/%3d %+.4f %.4f %3d/%3d'%(i,j,st.mean(x),st.stdev(x)/len(x)**.5,sum(y>1.e-7 for y in x),sum(y< -1.e-7 for y in x)),*['%+.3f'%st.mean(y)for y in r[1:]])
 assess(tags,['kagu_min','dunlin_min','v36d','v38_original','spinnaker','bustard_min','woodpecker_min','kingbird_min','sorrel:0'])
if __name__=='__main__':summarize(sys.argv[1:])

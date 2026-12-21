from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 tbl=defaultdict(dict);audits=0
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n=r['name'];c=r['case'];s=float(r['points'])
   assert s>0,(t,c,n)
   if not n.startswith('basalt:'):continue
   line=next(l.split()for l in(b/t/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('basalt '))
   it,ac,count,cnt2,pair,extra,hit,done,allok,verified=map(int,line[1:])
   m=int(n.split(':')[1])
   assert it>=ac>0 and 0<=extra<=cnt2<=count and 0<=hit<=pair and 0<=done<=extra and 0<=hit+done<=allok<=count
   if not m&1:assert pair==0
   if not m&2:assert extra==0
   if not m&16384:assert not verified
   audits+=verified
   tbl[t,c][m&16383]=[25*s,100*math.log(it),100*math.log(ac),100*cnt2/max(count,1),100*hit/max(1,allok),100*done/max(1,allok),100*allok/max(1,count)]
 if 'basaltCheck'in tags:assert audits>0
 modes=sorted(next(iter(tbl.values())))
 assert all(sorted(r)==modes for r in tbl.values())
 print(len(tbl),'cases',len(modes),'arms',audits,'verified moves')
 print('pair      score   SE   W / L   work  accepts   dual% joint% second% closed%')
 for i,j in [(1,0),(2,0),(3,0),(3,1),(3,2),(6,2),(7,3),(7,0),(9,1),(11,3),(15,7),(19,3),(35,3),(43,35),(129,1),(131,3),(256,0),(259,3),(299,43),(299,0),(513,1),(523,11)]:
  if i not in modes or j not in modes:continue
  x,y,z=zip(*([u-v for u,v in zip(q[i][:3],q[j][:3])]for q in tbl.values()))
  vals=[st.mean(a)for a in zip(*(q[i][3:]for q in tbl.values()))]
  print('%3d/%3d %+.4f %.4f %3d/%3d %+.2f %+.2f %.2f %.2f %.2f %.2f'%(i,j,st.mean(x),st.stdev(x)/len(x)**.5,sum(tt>1.e-7 for tt in x),sum(tt< -1.e-7 for tt in x),st.mean(y),st.mean(z),*vals))
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','coquette_min','bluebird_min','shrikelet_min','basalt:0'])
if __name__=='__main__':analyze(sys.argv[1:])

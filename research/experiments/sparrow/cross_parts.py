"""Paired two-factor contrasts in the randomized complementary design.
Never use single-case maps of apparent interactions for selection."""
from ginkgo_results import *
from itertools import combinations
def stats(x):
 m=st.mean(x);s=st.stdev(x)/len(x)**.5
 return m,s,m/max(s,1.e-9)
def loadraw(tags):
 block=defaultdict(list)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   k=r['name'];c=r['case']
   if not k.startswith('ginkgo:') or int(k.split(':')[1])>=32:continue
   mask,x,y=metrics(t,c,k)
   block[t,c].append((mask,float(r['points'])*25))
 assert len(block)==25*len(tags)and all(len(g)==32 for g in block.values())
 return block
def analyze(tags):
 a=loadraw(tags)
 out=defaultdict(list)
 def pair(x,y):return '/'.join(sorted([x,y]))
 important=[pair('archive_cuts','mirror'),pair('price_relief','prices'),pair('fan_scan','learned_filter')]
 for key,g in a.items():
  for i,j in combinations(range(16),2):
   cells=[[]for _ in range(4)]
   for mask,val in g:cells[(mask>>i&1)*2+(mask>>j&1)].append(val)
   assert all(len(s)==8 for s in cells)
   p,q,r,s=map(st.mean,cells)
   out[pair(switches[i],switches[j])].append((s-q)-(r-p))
 h=50 if len(tags)>=2 else 25
 chosen=sorted(out,key=lambda k:(-abs(stats(out[k][:h])[2]),k))[:5]
 print('two-way contrasts, true points / 25, discovery mean SE z then validation')
 with (d/('interactions'+str(len(a))+'.csv')).open('w')as f:
  wt=csv.writer(f);wt.writerow(['pair','mean0','SE0','z0','mean1','SE1','z1'])
  for k in sorted(out):
   v=out[k];z=stats(v[:h]);w=stats(v[h:])if len(tags)>2 else ()
   wt.writerow([k,*z,*w])
 for k in dict.fromkeys(important+chosen):
  v=out[k];z=stats(v[:h]);w=stats(v[h:])if len(tags)>2 else ()
  print('%-28s'%k,*['%+.3f'%x for x in (*z,*w)])
 if len(tags)>2:
  contrasts=[[a*(1 if st.mean(out[k][:h])>0 else -1)for a in out[k][h:]]for k in chosen]
  v=stats([st.mean(row)for row in zip(*contrasts)])
  print('top five test',*['%+.3f'%x for x in v])
if __name__=='__main__':analyze(sys.argv[1:])

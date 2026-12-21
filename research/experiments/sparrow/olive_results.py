from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 by=defaultdict(dict);checked=0
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n=r['name'];c=r['case'];s=float(r['points'])
   assert s>0,(n,c,t)
   if not n.startswith('olive:'):continue
   v=next(l.split()[1:]for l in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('olive '))
   i,a,m,k,h,u,w,y=map(float,v)
   z=int(n.split(':')[-1])
   assert 0<a<=i and 0<k<=m and 0<w<=u and 0<y<=m
   if not z&64:assert h==0
   if z&8192:assert abs(y/m-.05)<1e-6
   if z&16384:checked+=int(m)
   by[t,c][z&16383]=[25*s,100*math.log(i),100*math.log(a),100*k/m,math.sqrt(u/m),math.sqrt(w/k),y/m,h]
 modes=sorted(next(iter(by.values())))
 assert all(sorted(m)==modes for m in by.values())
 if 'oliveCheck'in tags:assert checked>0
 print(len(by),'cases',len(modes),'arms',checked,'verified price updates')
 print('contrast   points    SE    good/bad logWork% fresh%   RMSE  newRMSE  gain   flips')
 for j,k in [(0,8192),(1,0),(2,0),(3,1),(5,1),(9,1),(17,1),(33,1),(64,0),(65,1),(128,0),(192,0),(193,1),(257,1),(449,257),(449,0),(513,1),(1024,0),(1030,0)]:
  if j not in modes or k not in modes:continue
  z=[[a-b for a,b in zip(m[j],m[k])]for m in by.values()]
  v=next(zip(*z))
  f=st.stdev(v)/len(v)**.5
  print('%4d/%4d %+.4f %.4f %3d/%3d  %+.1f %+.1f %+.5f %+.5f %+.4f %+.2f'%(j,k,st.mean(v),f,sum(a>1.e-7 for a in v),sum(a< -1.e-7 for a in v),*(st.mean(x)for i,x in enumerate(zip(*z))if i not in(0,2))))
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','waxbill_min','woodcock_min','darter_min','olive:8192'])
if __name__=='__main__':analyze(sys.argv[1:])

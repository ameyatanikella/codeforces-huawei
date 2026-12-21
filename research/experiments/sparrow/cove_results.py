"""Report separately paid window excursions and legal occupancy.
Per-input differences in exposure are outcomes of the intervention."""
from release_pairs import *
b=Path('bin/sparrow')
def stats(v):
 return st.mean(v),st.stdev(v)/len(v)**.5
def cove(tags):
 h=defaultdict(dict);checks=0
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   k=r['name'];c=r['case'];score=float(r['points'])
   assert score>0,(k,c)
   if not k.startswith('cove:'):continue
   data=(b/tag/(c+'_'+k+'.log')).read_text().splitlines()
   y=next(l for l in data if l.startswith('cove ')).split()
   it,ac,life,leak,ready,price,ct=map(float,y[1:])
   assert it>=ac>0 and 0<=ready<=1.0000001,(tag,k,c,y)
   a=[list(map(float,l.split()[1:]))for l in data if l.startswith('slot')]
   assert len(a)==8 and all(q[0]>=q[1]>=0 and q[2]>=0 and q[3]>=0 for q in a),(k,c,a)
   mode=int(k.split(':')[1]); assert mode&16384 or ct==0
   checks+=int(ct)
   def avg(i,j,r):
    return sum(q[r]for q in a[i:j])/max(1,sum(q[0]for q in a[i:j]))
   h[tag,c][mode&16383]=[score*25,100*math.log(it),100*math.log(ac),100*avg(0,8,1),100*avg(0,3,1),100*avg(3,6,1),100*avg(6,8,1),avg(0,8,2),avg(0,8,3)]
 print(len(h),'cases',sum(map(len,h.values())),'profiles',checks,'full recomputations')
 modes=sorted(set.intersection(*(set(v)for v in h.values())))
 assert 8192 in modes and all(set(q)==set(modes)for q in h.values())
 assert not ('coveCheck'in tags and checks==0)
 active=[v for v in h.values()if min(q[3]for q in v.values())<99.95]
 print('pressure effects on',len(active),'bounded cases. Scores on all cases. Work and accept in log percent')
 print(' mode   score     SE  work   ok   legal%  early   mid    end   avgDebt  price')
 for k in modes:
  def diff(v,i):
   return v[k][i]-v[8192][i]
  v=[diff(q,0)for q in h.values()]
  w=[st.mean(diff(q,i)for q in active)for i in range(1,9)]
  print('%5d %+.4f %.4f'%(k,*stats(v)),*['%+6.2f'%n for n in w])
 for k in [0,1,32,64,65,96,1120,4160,4192]:
  if k not in modes:continue
  if k&4096:k0=k-4096
  elif k&64:k0=k-64 if k!=96 else 8192
  else:k0=8192
  if k0 not in modes:continue
  val=[q[k][0]-q[k0][0] for q in h.values()]
  occ=[q[k][3]-q[k0][3]for q in active]
  print('%d vs %d point shift %+.4f (%.4f) legal pp %+.2f (%.2f)'%(k,k0,*stats(val),*stats(occ)))
 assess(tags,['dovekie_min','grackle_min','warbler_min','dunlin_min','spinnaker','v38_original','v36d','kagu_min','cove:8192'])
if __name__=='__main__':cove(sys.argv[1:])

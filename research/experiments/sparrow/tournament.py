# Score the route that would win a short race, using its actual completion
# in the recorded trials. No input's family occurs on both sides of a fit.
from outlook_fit import *
def getall(tags):
 groups=collections.defaultdict(list)
 for tag in tags:
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   if not r['name'].startswith('outlook:') or float(r['points'])<=0.:continue
   q=b/tag/(r['case']+'_'+r['name']+'.log')
   if not q.exists():continue
   data={int(row[1]):list(map(float,row[2:]))for row in csv.reader(q.open())if len(row)==42 and row[0]=='outlook'}
   if len(data)<19:continue
   if not all(math.isfinite(x)for v in data.values()for x in v):continue
   groups[tag,r['case']].append(([data[t] for t in range(1,20)],float(r['points'])))
 return {k:v for k,v in groups.items()if len(v)>=12}

def cuts(group,t):
 out={}
 for k,v in group.items():
  if st.stdev(q[-1]for q in v)<1e-5:continue
  z=[]
  for data,y in v:
   m=[]
   for i in [0,1,2,3,6,9,10,11,12,13,15,18,22,23,25,27,30,32,38]:
    m.append(mean([q[i]for q in data[max(t-3,0):t]]))
   z.append(data[t-1][:4]+m+[y])
  avg=list(map(mean,zip(*z)))
  out[k]=[[a-h for a,h in zip(row,avg)]for row in z]
 return out

def win(row,val,m=2):
 n=len(row)
 if n<m:return 0
 # All choices inside an exact tie are equally likely.
 vals=collections.defaultdict(list)
 for r,x in zip(row,val):vals[x].append(r[-1])
 s=0;t=0
 for x,r in sorted(vals.items()):
  s+=(math.comb(t+len(r),m)-math.comb(t,m))*mean(r)
  t+=len(r)
 return 25*s/math.comb(n,m)

def calc(groups,t):
 out=cols=None;res=collections.defaultdict(list)
 rows=cuts(groups,t)
 for parity in [0,1]:
  train=[r for (tag,c),v in rows.items() if int(c[1:3])%2!=parity for r in v]
  if not train:continue
  cf=ridge(list(range(len(train[0])-1)),train,.13)
  for k,z in rows.items():
   tag,c=k
   if int(c[1:3])%2!=parity:continue
   pred=[dot(r,cf)for r in z]
   m=[win(z,x) for x in list(zip(*z))[:7]]
   m+=[win(z,pred),win(z,pred,4),win(z,[r[-1]for r in z])]
   res[tag,c[:3]].append(m)
 return {k:list(map(mean,zip(*v)))for k,v in res.items()}
def display(group,stages):
 print('early fraction, 2-run advantages per 25. F Best Live Bill F3 Best3 Live3 Fit Fit4 Oracle. Cost for 2 runs. N')
 lines=[]
 for t in stages:
  values=calc(group,t)
  if not values:continue
  out=list(map(mean,zip(*values.values())))
  # Indicative cost from a 4x increase on the development group.
  rate=float(os.getenv('RATE','1.675'))
  debt=rate*math.log(1+t/20)/math.log(4)
  lines.append((t,*out,debt,len(values)))
  print('%3d'%(5*t),*['%5.2f'%x for x in out],'%5.2f %3d'%(debt,len(values)),flush=True)
 return lines
if __name__=='__main__':
 z=getall(sys.argv[1:]or['outlookB','outlookX'])
 print(len(z),'cases',sum(map(len,z.values())),'complete trials')
 display(z,[1,2,3,4,5,6,8,10,12,14,16,18,19])

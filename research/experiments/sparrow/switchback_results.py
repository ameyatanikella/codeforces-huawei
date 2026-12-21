"""Unconditional paired treatment response in a time block. Center all
scores within an input and slot, then estimate differences per input.
Block clocks and mask schedules are separate from the search RNG."""
from predict import *
from switchback import labels
b=Path('bin/sparrow')
def loadtraces(tags):
 cases=defaultdict(list)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   c,k=r['case'],r['name'];score=float(r['points'])
   assert score>0,(t,c,k)
   if not k.startswith('switchback:'):continue
   h=[]
   for l in (b/t/(c+'_'+k+'.log')).read_text().splitlines():
    if not l.startswith('sw '):continue
    j,m,it,ac,f,val,cost,risk,debt,q=map(float,l.split()[1:])
    assert j==len(h) and int(m)==m and 0<=m<65536 and it>=ac and (not h or 25*val>=h[-1][4]),(t,c,k,j,m,it,ac,val,len(h),h[-1:] )
    assert 0<f and val<score+1.e-5 and q+1.e-6>=j/128,(c,k,j,q,f,val,score)
    h.append((int(m),it,ac,25*f,25*val,cost,risk,debt,q))
   assert len(h)==129 and h[-1][1]>0,(k,c,len(h))
   cases[t,c].append(h)
 assert len(cases)==25*len(tags) and len(set(len(v)for v in cases.values()))==1
 return cases
def one(traces,lo,hi):
 n=len(traces);assert n>=4
 # Slot differences in points per 25 cases. The first two measurements
 # are negative controls from BEFORE the treatment assignment.
 m=len(labels)
 out=[[0.]*10 for _ in range(m)]
 for j in range(lo,hi):
  a=[row[j]for row in traces];u=[row[j-1]for row in traces]
  v=[row[j+1]for row in traces];w=[row[j+4]for row in traces];z=[row[j+12]for row in traces]
  mat=[[b[3]-g[3],b[4]-g[4],p[3]-b[3],p[4]-b[4],q[4]-b[4],r[4]-b[4],
        100*math.log(max(256,p[1]-b[1])),100*math.log(max(1,p[2]-b[2])),
        -b[3]*(p[5]-b[5]),-b[3]*(p[6]-b[6])] for g,b,p,q,r in zip(u,a,v,w,z)]
  x=[sum(v)/n for v in zip(*mat)]
  for xi,point in zip(mat,a):
   z0=[2*(a-b)/((hi-lo)*(n-1))for a,b in zip(xi,x)]
   for i,row in enumerate(out):
    if point[0]>>i&1:
     for l,c in enumerate(z0):row[l]+=c
    else:
     for l,c in enumerate(z0):row[l]-=c
 return out
def analyze(tags):
 cases=loadtraces(tags);k=len(next(iter(cases.values())))
 print(len(cases),'independent cases',k,'replicates each')
 def brief(x):
  y=list(x);return st.mean(y),st.stdev(y)/len(y)**.5
 with (d/('switches'+str(len(cases))+'.csv')).open('w')as f:
  writer=csv.writer(f)
  writer.writerow('set case start end label preWalk preBest walk best best4 best12 tries accepted cost risk'.split())
  for l,h in [(12,44),(44,79),(79,117)]:
   v=[one(b,l,h)for b in cases.values()]
   for (t,c),rows in zip(cases,v):
    for name,row in zip(labels,rows):writer.writerow([t,c,l,h,name,*row])
   print('blocks',l,h,'effects x 1000 per slot except log work and acceptance x 100')
   print('factor         preBest    walk   best+1  SE     best+4  SE    best+12 SE     work    ok')
   for i,name in enumerate(labels):
    pre,p,walk,b1,b4,b12,it,ac,cost,risk=zip(*(a[i]for a in v))
    vals=[st.mean(p),st.mean(walk),*brief(b1),*brief(b4),*brief(b12)]
    print('%-13s'%name,*['%+6.2f'%(z*1000)for z in vals],'%+6.2f %+6.2f'%(st.mean(it),st.mean(ac)))
if __name__=='__main__':analyze(sys.argv[1:])

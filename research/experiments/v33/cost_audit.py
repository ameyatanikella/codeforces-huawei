import csv,sys,os,statistics as st
from pathlib import Path
def audit(fn,src,folder,out):
 rows=list(csv.DictReader(open(fn)))
 docs={}
 for r in rows:
  if r['file']not in docs:docs[r['file']]={}
  docs[r['file']][r['arm']]=r
 data=[]
 for f,d in docs.items():
  with (src/f).open()as fp:
   def first():
    for line in fp:
     yield from line.split()
   it=iter(first());N,L,B=[int(next(it))for _ in range(3)];P=[];O=[]
   for _ in range(N):
    next(it);O.append(int(next(it)));P.append(int(next(it)));next(it)
  def read(a):
   order=[int(x)-1 for x in (folder/(Path(f).stem+'_'+a+'.out')).read_text().split()]
   I=[0]*N;pos=[0]*N;po=pp=0
   for i,x in enumerate(order):
    I[x]=P[x]*po-O[x]*pp
    po+=O[x];pp+=P[x];pos[x]=i
   return I,pos
  for a in sorted(d):
   if a in ('v20','v27b'):continue
   u,v=read('v27b');x,y=read(a)
   dc=int(d[a]['cost'])-int(d['v27b']['cost'])
   assert sum(x)-sum(u)==2*dc
   gross=sum(abs(i-j)for i,j in zip(x,u))
   data.append([f,a,sum(abs(i-j)for i,j in zip(v,y)),dc/B,gross/(2*B),1-2*abs(dc)/gross if gross else ''])
 with open(out,'w')as fp:
  w=csv.writer(fp);w.writerow('file arm distance net_budget gross_budget cancelled'.split());w.writerows(data)
 vals=[x[-1]for x in data if x[-1]!='']
 print(out,len(data),'nonzero gross',len(vals),'median cancellation',round(st.median(vals),5),'pooled cancellation',round(1-sum(abs(x[3]) for x in data)/sum(x[4]for x in data),5))
if __name__=='__main__':
 for t in sys.argv[1:]:
  if t=='a':t=''
  audit('standard'+t+'.csv',Path('../research_v20/bench_shadow_holdout'),Path(os.getenv('ORDERS','/tmp/ic33'))/('orders'+t),'burden'+t+'.csv')

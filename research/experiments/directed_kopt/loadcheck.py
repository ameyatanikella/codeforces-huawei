"""Compare independent throughput at different levels of concurrency on
the same synthetic input previously run on Codeforces. Local profiles only.
"""
from common import *
def speed(q):
 n='testspeedpathlk26'
 r=sp.run([g/n],input=str(q),text=True,capture_output=True,env=dict(os.environ,ROUTE_TL='3.4'),check=True)
 v=r.stdout.split()
 assert len(v)==13 and v[-1]=='1'and v[2]=='32.337015',v
 return int(v[4])
def capacity(label):
 local=[int(r['steps'])for r in csv.DictReader((k/'calibration26.csv').open())if r['family']=='1']
 rate=st.median(local)
 fn=j/(label+'.pace')
 a=[]
 with fn.open('x')as out:
  for workers in [2,4,6,4,2]:
   with ThreadPoolExecutor(workers)as pool:values=list(pool.map(speed,[1]*workers))
   m=st.median(values)/rate
   print(workers,round(m,3),round(m*workers,2),values,flush=True)
   print(workers,*values,file=out,flush=True)
   a.append((workers,m))
 opts=[]
 for count in [2,4,6]:
  u=st.median(v for n,v in a if n==count)
  opts.append((min(1.08,u)*count,count,u))
 near=[p for p in opts if p[2]>.78]
 _,jobs,ratio=max(near or opts)
 if jobs==6 and not near:jobs=4;ratio=opts[1][2]
 return jobs,min(3.4,max(.88,1./ratio))
if __name__=='__main__':print(capacity(sys.argv[1]))

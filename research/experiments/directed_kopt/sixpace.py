"""Simultaneous measurements of recent solver builds at panel concurrency."""
from common import *
from balanced_clock import indicator,regime
def estimate():
 rows=list(csv.DictReader((k/'calibration6.csv').open()))
 tl=[[]for _ in range(3)]
 for ver in ['26','40','44']:
  for x in csv.DictReader((k/('capacity'+ver+'_cf.csv')).open()):
   v=int(x['family'])
   a=[y for y in rows if y['version']==ver and y['family']==str(v)]
   assert len(a)==4 and all(abs(float(x['initial'])-float(y['initial']))<1.e-5 for y in a)
   steps=[int(y['steps'])for y in a]
   n=int(x['steps'])
   mid=st.median(steps)
   guess=3.4*n/mid
   print(ver,v,n,mid,'%.3f s (noise %.1f%%)'%(guess,100*st.stdev(steps)/mid))
   tl[v].append(guess)
 return [st.median(x)for x in tl]
def test(block,i):
 ver=['26','40','44'][i//2]
 v=(i%2+block+i//2)%3
 start=indicator()
 q=sp.run([g/('testspeedpathlk'+ver)],input=str(v),env=dict(os.environ,ROUTE_TL='3.4'),text=True,capture_output=True,check=True)
 end=indicator()
 z=q.stdout.split()
 assert len(z)==13 and z[12]=='1'
 return [block,i,ver,v,start,end,z[2],z[4],z[6]]
def run():
 if not (k/'calibration6.csv').exists():
  data=[]
  for block in range(6):
   with ThreadPoolExecutor(6)as pool:a=list(pool.map(lambda i:test(block,i),range(6)))
   if max(regime(r[p])for p in (4,5) for r in a)>1:raise RuntimeError('slow regime')
   data+=a;print(block,'median',st.median(int(r[7]) for r in a))
  with (k/'calibration6.csv').open('x')as out:
   w=csv.writer(out);w.writerow('block slot version family before after initial steps accepted'.split());w.writerows(data)
 print('judge times',estimate())
if __name__=='__main__':
 from sequential import run as series
 run()
 series('refitcalendar')

def use_recent():
 import balanced_clock as clock
 if not (k/'calibration6.csv').exists():
  print('Using prior calibrated times',clock.clocks);return
 candidate=estimate()
 assert all(1.90<a<4.60 for a in candidate) and candidate[0]<candidate[1]<=candidate[2]
 clock.clocks[:]=candidate
 print('Using recent six-worker times',clock.clocks)

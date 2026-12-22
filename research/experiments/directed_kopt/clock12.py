from capacity12 import *
def use(n='lkspeed12',tl=3.4):
 write(n,make());cc(n)
 values=[]
 def case(i):
  v=i%3
  r=sp.run([g/n],input=str(v),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=str(tl)),check=True)
  a=r.stdout.split()
  assert len(a)==13 and a[-1]=='1',a
  return [i//3,v,tl,a[1],a[2],a[4],a[6],a[8],a[10],a[12]]
 for block in range(3):
  with ThreadPoolExecutor(7)as pool:
   x=list(pool.map(case,range(7*block,7*(block+1))))
   values+=x;print('block',block,x[0],flush=True)
 with (k/'calibration12.csv').open('x')as o:
  w=csv.writer(o);w.writerow('block family tl init initial steps accepted end final valid'.split());w.writerows(values)
 for x in csv.DictReader((k/'capacity12_cf.csv').open()):
  a=[v for v in values if v[1]==int(x['family'])]
  assert all(abs(float(x['initial'])-float(z[4]))<1.e-5 for z in a)
  steps=[int(v[5])for v in a];mid=st.median(steps)
  print(x['family'],'steps CF',x['steps'],'local',mid,'est TL %.3f scatter %.4f'%(tl*int(x['steps'])/mid,st.stdev(steps)/mid))
if __name__=='__main__':use()

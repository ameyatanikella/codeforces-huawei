from panel import *
def run0(t,mode):
 files=cases(t)
 def one(p):
  with p.open() as fi:
   res=sp.run([B/'vacAud'],env=dict(os.environ,ROUTE_TL='.6',TRIAL=mode),stdin=fi,text=True,capture_output=True,check=True)
  return [list(map(int,row.split()))for row in res.stderr.splitlines()]
 with concurrent.futures.ThreadPoolExecutor(5) as pool:data=list(pool.map(one,files))
 for i in range(10):
  called=sum(row[i][0]for row in data if row)
  won=sum(row[i][1]for row in data if row)
  if called:print(mode,i+1,called,won,round(won/called,5),flush=True)
if __name__=='__main__':run0(*sys.argv[1:])

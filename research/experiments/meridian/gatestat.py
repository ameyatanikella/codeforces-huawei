from panel import *
def run(group='traits36411:2:0:12,tough70891:2:0:12'):
 paths=cases(group)
 def one(p):
  with p.open()as f:
   v=sp.run([B/'gateCount'],env=dict(os.environ,ROUTE_TL='2'),stdin=f,text=True,capture_output=True,check=True,timeout=36)
  return [list(map(int,q.split())) for q in v.stderr.splitlines()]
 with concurrent.futures.ThreadPoolExecutor(4)as pool:rows=list(pool.map(one,paths))
 table=[list(map(sum,zip(*(q[k][1:] for q in rows))))for k in range(10)]
 for k,q in enumerate(table):print(k,*q)
 print('all',*map(sum,zip(*table)))
if __name__=='__main__':run(*sys.argv[1:])

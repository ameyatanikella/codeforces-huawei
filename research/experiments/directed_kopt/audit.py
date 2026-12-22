from common import *
def harness(extra='',call='auditRoutes()'):
 z=base()
 init=z[z.index('int main(){'):z.index(' double maxRowS=0;',z.index('int main(){'))]
 return z[:z.index('static inline void deltaBlock')]+source('cover')+extra+init+' return '+call+';\n}\n'
def cases():
 for name,group in [('matched0','seven'),('matched1','eight')]:
  for row in profiles(group,1):
   yield row['src'],g/name/(row['id']+'_dunlin.out')
def paired(p):
 a,b=p
 return a.read_bytes()+b'\n'+b.read_bytes()
def run(n,tests=None):
 def test(p):
  q=sp.run([g/n],input=paired(p),stdout=sp.PIPE,stderr=sp.PIPE)
  if q.returncode:print(p,q.stderr[:600]);q.check_returncode()
  return list(map(float,q.stdout.split()))
 with ThreadPoolExecutor(6)as pool:rows=list(pool.map(test,tests or cases()))
 print(n,len(rows),'results',' '.join('%g'%s for s in map(sum,zip(*rows))),flush=True)
 return rows
if __name__=='__main__':
 write('covercheck',harness(source('audit')));cc('covercheck');r=run('covercheck')
 print([int(x)for x in map(sum,zip(*r))])

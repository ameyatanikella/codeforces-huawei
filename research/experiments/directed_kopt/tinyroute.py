from common import *
def small(program):
 r=random.Random(72623432)
 def group(idx):
  n=idx%9+2
  a=list(range(n));r.shuffle(a)
  b=a[:];r.shuffle(b)
  agent=[f'{r.randint(1,81)} {r.randint(1,20)} {r.randint(1,13)} {r.randint(0,11)}'for i in a]
  tables=[[str(r.randrange(101))for _ in range(n*n)],[str(r.randrange(1001)/1000)for _ in range(n*n)]]
  edges=[(u+1,v+1)for u in a for v in b if a.index(u)<a.index(v)and b.index(u)<b.index(v) and r.random()<.27]
  bounds=[(r.randint(1,min(a.index(u),b.index(u))+1),r.randint(max(a.index(u),b.index(u))+1,n)) for u in range(n)]
  def line(xs):return ' '.join(map(str,xs))
  text='\n'.join([f'{n} 5 100000',*agent,*map(line,tables),str(len(edges)),*map(line,edges),*map(line,bounds),'2',line(x+1 for x in a),line(x+1 for x in b),'2','0 1','1 0'])+'\n'
  p=sp.run([program],input=text,capture_output=True,text=True)
  if p.returncode or len(p.stdout.splitlines())!=2:
   (j/'ribbon_bad.in').write_text(text)
   raise ValueError((idx,p.returncode,p.stdout,p.stderr))
 with ThreadPoolExecutor(6)as pool:list(pool.map(group,range(225)))
 print('450 exhaustive trials verified')

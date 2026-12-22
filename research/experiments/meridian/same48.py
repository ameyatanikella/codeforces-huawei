"""Controlled-work equivalence of the trial and its actual publication."""
from panel import *
from build import many
def replace_elapsed(z):
 k=z.rindex('static double elapsed(){')
 j=z.index('#endif',k)
 return z[:k]+'''static double elapsed(){static int step;return .0013*++step;}
'''+z[j:]
def verify(arg):
 name,screen,mode=arg.split(',')
 prepare={'fixed_'+name:replace_elapsed(Path('versions/compact',name+'.cpp').read_text()),'fixed_'+screen:replace_elapsed((B/('cpu_'+screen+'.cpp')).read_text())}
 many(prepare)
 def test(item):
  j,p=item
  out=[]
  for exe in prepare:
   with p.open() as f:q=sp.run([B/exe],env=dict(os.environ,TRIAL=mode,ROUTE_TL='4.75',ROUTE_RNG=str(j*773+11999)),stdin=f,capture_output=True,check=True,timeout=12)
   out.append(q.stdout)
  if out[0]!=out[1]:print('different',p,flush=True)
  return out[0]==out[1]
 files=cases('traits80315:2:0:8,spread90531:2:0:6,tight671293:1:0:4,dag65037:2:0:7')
 with concurrent.futures.ThreadPoolExecutor(5)as pool:m=sum(pool.map(test,enumerate(files)))
 print(name,screen,mode,'fixed-work identical orders',m,len(files),flush=True)
 assert m==len(files)
if __name__=='__main__':
 for arg in sys.argv[1:]:verify(arg)

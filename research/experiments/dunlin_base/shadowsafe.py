"""Require exact agreement when toggling path comparisons in the same binary.
Compare the two builds using the same rounding operations too."""
from lab import *
from shadow import shadow,replay,cols,targets,fields
def freeze(z):
 # Remove wall effects in control and use one rounding rule across separately compiled instrumentation.
 z='#pragma GCC optimize("fp-contract=off")\n'+replay(z)
 return z.replace('if(backup.b&&!retried&&!shadowing&&!(pick.next()&31))','if(backup.b&&!retried&&!shadowing&&studyOn&&!(pick.next()&31))').replace('static bool shadowing=false;', 'static bool shadowing=false,studyOn=atoi(envs("STUDY","0"));')
def verify():
 new('shadowB',freeze(shadow(base())))
 new('baseB',freeze(base()))
 compile_all('shadowB','baseB')
 def run(r):
  src=r['src'].read_bytes()
  def play(n,on):
   q=sp.run([g/n],env=dict(os.environ,ROUTE_TL='10.',STUDY=str(on)),input=src,stdout=sp.PIPE,stderr=sp.PIPE,check=True)
   assert q.stdout.startswith(b'327936 ')
   return q.stdout,len(q.stderr)
  a,w=play('baseB',0);b,x=play('shadowB',0);c,y=play('shadowB',1)
  assert not w+x
  if a!=b or b!=c:print('fail',r['id'],a==b,b==c,a[:72],b[:72],c[:72],flush=True)
  return a==b,b==c,y
 with ThreadPoolExecutor(6)as pool:r=list(pool.map(run,profiles('one')))
 print('separate and toggle agreements, bytes',list(map(sum,zip(*r))),flush=True)
 assert all(a and b for a,b,y in r)
if __name__=='__main__':
 verify()
 trial('shadowset','two',0,['shadow'],2.35,7721)
 n=4*(2*(len(cols)+len(targets))+len(fields));logs=list((g/'shadowset').glob('*_shadow.log'))
 assert len(logs)==25 and all(x.stat().st_size%n==0 for x in logs)
 print(sum(x.stat().st_size//n for x in logs),'rows',flush=True)
 sp.check_call([sys.executable,'-u',f/'counter.py'])

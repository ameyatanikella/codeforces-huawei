from compass import *
from collect26 import groups
import time
def buildstudy():
 code=(D/'linkmap.inc').read_text()+'\n'+(D/'stay.inc').read_text()
 z=baseline()
 z=replace(z,'static void anneal(',code+'\nstatic void anneal(')
 z=replace(z,' propagateWindows();',' teacher.read();propagateWindows();')
 z=replace(z,'   if(soft&&frac>=archStart', '   if(soft)teacher.save(s,win,frac,invT);\n   if(soft&&frac>=archStart')
 z=replace(z,' fputs(buf.c_str(),stdout);',' fputs(buf.c_str(),stdout);teacher.finish(out);')
 return z
def run():
 from gate import hold
 jobs=list(groups())
 path=B/'stay'
 path.mkdir(exist_ok=True)
 def one(x):
  held,file,labels=x
  p=path/(file.parent.name+'_'+file.stem)
  f=p.with_suffix('.out')
  diag=p.with_suffix('.dat')
  if diag.exists()and f.exists()and diag.stat().st_size>0:return held,diag
  with hold(False):
   with f.open('wb')as output,diag.open('wb')as dest:
    r=sp.run([B/'cpu_stay'],input=file.read_bytes()+b'\n'+labels.encode(),stdout=output,stderr=dest,env=dict(os.environ,ROUTE_TL='1.28',ROUTE_RNG='12247279'),timeout=43)
   assert r.returncode==0,(file,r.returncode)
   sp.check_output([B/'scorer',file,f])
   assert diag.stat().st_size%160==0 and diag.stat().st_size>0,(file,diag.stat().st_size)
  return held,diag
 with concurrent.futures.ThreadPoolExecutor(int(os.getenv('WORKERS','4')))as pool:
  with (B/'staytrain.bin').open('wb')as tr,(B/'stayval.bin').open('wb')as va:
   for i,(held,file) in enumerate(pool.map(one,jobs)):
    (va if held else tr).write(file.read_bytes())
    if i%50==49:print('completed',i+1,tr.tell()//160,va.tell()//160,flush=True)
if __name__=='__main__':
 if 'build' in sys.argv:cpumany({'stay':buildstudy()})
 if 'run' in sys.argv:run()

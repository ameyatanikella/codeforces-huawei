from bench import *
def onejob(pair):
 c,p=pair
 dest=B/'learn'/(c.replace('/','-')+'.bin')
 if dest.exists()and dest.stat().st_size>0 and dest.stat().st_size%164==0:return
 tmp=dest.with_suffix('.out')
 with open(p)as f,tmp.open('w') as o:
  r=sp.run([B/'outcome'],env=dict(os.environ,TRACE=str(dest),ROUTE_TL='1.65'),stdin=f,stdout=o,stderr=sp.PIPE,timeout=15)
 if r.returncode:raise ValueError(c,r.returncode,r.stderr[:200])
 sp.check_output([B/'scorer',p,tmp])
 if dest.stat().st_size%164:raise ValueError(dest)
if __name__=='__main__':
 (B/'learn').mkdir(exist_ok=True)
 cases=list(suite('dag4147:2,flat64031:0,traits80315:1,loose31973:0,tight59133:0,spread65317:2,mix72913:0,budget23481:0'))
 with ThreadPoolExecutor(7)as pool:
  list(pool.map(onejob,cases))
 print(len(cases),'checked',flush=True)

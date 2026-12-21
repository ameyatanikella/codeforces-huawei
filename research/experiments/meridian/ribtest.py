from ribbon import *
from cpu import cpu
import statistics as st
def record():
 z=ribbon(kagu(),512)
 z=replace(z,'  if((mode&16)&&!offset&&n<3000)samples=0;', '  if((mode&512)||((mode&16)&&!offset&&n<3000))samples=0;')
 z=replace(z,'    double tm=elapsed();\n    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));', r'''    double tm=elapsed();
    State best=BEST;
    for(int q:{512,0,2,4,8,36,64,68,128,129,132,192}){
     net.mode=q;
     BEST=best;BEST_F=best.F();cur=best;
     double now=elapsed();
     if(net.n)net.solve(cur,now+1.2);
     fprintf(stderr,"%d %d %.7f %.9f\n",q,net.n,elapsed()-now,2500*(exp(BEST_F)-exp(best.F()))/U);
    }
    return 0;''')
 return cpu(z)
def gather(group):
 from panel import cases
 def job(f):
  with f.open() as fi:
   q=sp.run([B/'ribtest'],stdin=fi,text=True,capture_output=True,env=dict(os.environ,ROUTE_TL='1.5'),check=True,timeout=75)
  return [str(f),q.stderr]
 with concurrent.futures.ThreadPoolExecutor(4)as pool,(D/'ribbon.tsv').open('x')as out:
  for f,lines in pool.map(job,cases(group)):
   for l in lines.splitlines():print(f,*l.split(),sep='\t',file=out,flush=True)
def report():
 from collections import defaultdict
 a=defaultdict(dict)
 for line in (D/'ribbon.tsv').read_text().splitlines():
  p,m,n,t,x=line.split();a[m][p]=(float(t),float(x))
 for m,v in a.items():
  u=[p for p in v if p in a['512']]
  d=[v[p][1]-a['512'][p][1] for p in u]
  print(m,len(d),*[round(q,4)for q in [st.mean(v[p][0]for p in u),st.mean(v[p][1]for p in u),st.mean(d),max(d)]],sum(y>1e-8 for y in d))
if __name__=='__main__':
 if len(sys.argv)==1:print(len(record()))
 elif sys.argv[1]=='build':compile_one('ribtest',record())
 elif sys.argv[1]=='gather':gather(sys.argv[2]);report()
 else:report()

from bench import *
import resource
name=sys.argv[1]
labels=['high31579:1','wide38681:2','s1217a:3','budget23481:1','dag65037:0','loose41137:0','tight59133:0']
def check(g):
 n,p=max(((int(p.stem.split('N')[-1]),p)for k,p in suite(g)))
 o=B/(name+'-'+p.stem+'.check')
 t=time.perf_counter()
 with p.open() as f,o.open('w')as fp:
  sp.run([B/name],stdin=f,stdout=fp,stderr=sp.PIPE,check=True,timeout=14)
 dt=time.perf_counter()-t
 sc=sp.check_output([B/'scorer',p,o],text=True)
 print(p.name,round(dt,3),sc.split()[-1],flush=True)
 return dt
with ThreadPoolExecutor(7)as pool:
 dt=list(pool.map(check,labels))
print('peak rss MiB',resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss/1048576,'wall',max(dt))

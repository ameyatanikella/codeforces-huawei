"""Measure default runs with separate CPU and external wall times."""
from bench import *
name=sys.argv[1]
exe=B/'localprod'/name
def elapsed(case):
 k,p=case
 out=B/('cpu-'+name+'-'+k.replace('/','-')+'.result')
 env=dict(os.environ)
 env.pop('ROUTE_TL',None);env.pop('ROUTE_RNG',None)
 with p.open()as f,out.open('w')as g:
  t0=time.monotonic();q=sp.Popen([exe],env=env,stdin=f,stdout=g,stderr=sp.DEVNULL)
  t1=time.monotonic()
  _,status,z=os.wait4(q.pid,0)
  t2=time.monotonic()
  q.returncode=os.waitstatus_to_exitcode(status)
  assert q.returncode==0
 line=sp.check_output([B/'scorer',p,out],text=True)
 return [k,z.ru_utime+z.ru_stime,t2-t1,t1-t0,z.ru_maxrss/1048576,float(line.split()[-1])]
cases=list(suite('mix807531:2,stress291635:2'))
large=[max((v for v in cases if v[0].startswith(k)),key=lambda x:int(x[1].stem.split('_N')[1])) for k in ['mix','stress']]
known=[max(suite(k),key=lambda x:int(x[1].stem.split('_N')[1])) for k in ['dag65037:2','high31579:0','budget23481:0','wide38681:2','tight59133:0','loose41137:2','s1217a:2','flat64031:0']]
if len(known)<10:known.extend(random.Random(33966).sample([v for v in cases if int(v[1].stem.split('_N')[1])>=455 and v not in large],2))
with ThreadPoolExecutor(6)as pool:
 results=list(pool.map(elapsed,large+known))
with (D/('cpu-'+name+'.csv')).open('w')as file:
 w=csv.writer(file)
 w.writerow(['case','cpu','wall','launch','rss','score'])
 w.writerows(results)
for k,cpu,wall,launch,rss,score in results:print('%-28s %.4f cpu %.4f wall %.4f launch %.1fMiB %.7f'%(k,cpu,wall,launch,rss,score))
print('peaks',*[round(max(x),4)for x in list(zip(*results))[1:-1]])

"""Run one new search seed only after a first submission sets a new record."""
from common import *
from scoreboard import dataset
from preflight import checkrelease
seed='8675309'
def prepare(i):
 parent='pathlk'+str(i);out='confirm'+str(i)
 records=dataset();r=records[parent];idx=int(r['id'])
 best=max(q['shown']for q in records.values() if q.get('id')and int(q['id'])<idx)
 assert r['shown']>best and out not in records
 assert r['shown']==max(q['shown']for q in records.values() if q.get('id'))
 src=root/'research/sources/former_names'
 for a,b in [(root/'versions/compact'/(parent+'.cpp'),root/'versions/compact'/(out+'.cpp')),(g/(parent+'.cpp'),g/(out+'.cpp')),(src/('solver_'+parent+'.cpp'),src/('solver_'+out+'.cpp'))]:
  z=a.read_text()
  x='"ROUTE_RNG","12345"';y='"ROUTE_RNG","'+seed+'"'
  assert z.count(x)==1 and y not in z
  v=z.replace(x,y)
  assert v.replace(y,x)==z
  if not b.exists():
   with b.open('x')as fp:fp.write(v)
  else:assert b.read_text()==v
 checkrelease(out)
 print(out,'parent',parent,'first',r['shown'],'prev',best,'seed',seed)
 return out
def verify(i):
 name=prepare(i)
 q=sp.run(['g++-16','-std=c++23','-O3','-march=native',g/(name+'.cpp'),'-o',g/name],stdout=sp.PIPE,stderr=sp.STDOUT)
 (j/(name+'.build')).write_bytes(q.stdout);q.check_returncode()
 rows=profiles('balance54',1)
 def job(row):
  dst=j/(name+'_'+row['id']+'.out')
  with dst.open('wb')as out:
   sp.run([g/name],input=row['src'].read_bytes(),stdout=out,check=True,env=dict(os.environ,ROUTE_TL='.69'))
  a=sp.check_output([root/'bin/scorer',row['src'],dst],text=True)
  assert a.startswith('valid: yes')
  return float(a.split()[-1])
 with ThreadPoolExecutor(6)as pool:s=list(pool.map(job,rows))
 assert len(s)==25 and min(s)>0
 print(len(s),'valid',seed,'new seed only')
if __name__=='__main__':verify(int(sys.argv[1])if len(sys.argv)>1 else 65)

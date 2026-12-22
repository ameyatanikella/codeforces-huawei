import sys,hashlib,os,subprocess as sp,resource
from pathlib import Path
d=Path(__file__).parent;b=Path('bin/kestrel915')
tests=Path('research/tests')
samples=sorted((tests/'ex').glob('*.in'))+sorted((tests/'tests').glob('*_060.in'))+sorted((tests/'tests').glob('*_500.in'))+sorted((tests/'tests_hard').glob('h00*.in'))+sorted(Path('bin/sparrow/mesa').glob('p0[1-5]_s00*.in'))
for name in sys.argv[1:]:
 raw=Path('versions/compact',name+'.cpp').read_bytes()
 assert raw==(b/(name+'_min.cpp')).read_bytes()
 assert len(raw)+raw.count(b'\n')<=65536
 assert len(samples)>=14
 for i,p in enumerate(samples):
  out=b/(name+'.out')
  with p.open()as f,out.open('w')as w:
   sp.run([b/name],stdin=f,stdout=w,env=dict(os.environ,ROUTE_TL='.12'if i+1<len(samples)else '1.9'),check=True,timeout=7)
  res=sp.check_output(['bin/scorer',p,out],text=True)
  assert 'valid: yes' in res
 rec=[name,len(samples),len(raw),len(raw)+raw.count(b'\n'),resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss,hashlib.sha256(raw).hexdigest()]
 with (d/'smoke.tsv').open('a')as f:print(*rec,file=f,sep='\t')
 print(*rec,flush=True)

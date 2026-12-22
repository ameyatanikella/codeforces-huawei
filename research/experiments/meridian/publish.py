from build import *
import re,hashlib,ast
sys.path.insert(0,'research/experiments/kestrel915')
import dictionary as pack
pack.b=B
def trim(z):
 # No-op experiments are not needed in the released program.
 z=replace(z,' double turn=1.,nov=1.,response=1.,switched=-1.;',' double response=1.;')
 z=section(z,' uint64_t known[505][8]', ' int16_t prev[505]',' ')
 z=section(z,'   uint64_t &row=known[u][v/64]','   dif+=','')
 z=replace(z,'add+=!(row&h);row|=h;','')
 z=section(z,'  turn+=.2*','  double movement=','')
 z=section(z,'  double detect=nov;', ' }'+'\n} flow;\n// Enumerate','')
 z=section(z,'  for(int a=0;a<N;a++){\n   flow.known[a][N/64]', ' }\n flip(s);flip(BEST);', '')
 z=replace(z,'int dif=0,add=0,dist=0;', 'int dif=0,dist=0;')
 z=replace(z,' const double grantW=0.76,gateW=1,radiusW=1.5;', ' const double grantW=0.76,gateW=1,radiusW=1.5;')
 return z
def compact(name,z,write=True):
 assert not Path('versions/compact',name+'.cpp').exists()
 assert not Path('research/sources/former_names','solver_'+name+'.cpp').exists()
 pack.squeeze(name,z,587,67250)
 compressed=B/(name+'_min.cpp')
 metadata=compressed.with_suffix('.map')
 mapping=ast.literal_eval(metadata.read_text())
 keep='duration_cast duration nanoseconds count time_since_epoch find iota partial_sum size_t vector_size class alignof __builtin_ctz __builtin_ctzll __builtin_popcount __builtin_popcountll __builtin_expect __builtin_prefetch __builtin_memcmp __vector_size__ __attribute__'.split()
 if 'time_since_epoch' not in z:keep.remove('count')
 restore={mapping.pop(k):k for k in keep if k in mapping}
 if restore:
  compressed.write_text(pack.ps.lex.sub(lambda m:restore.get(m[0],m[0]),compressed.read_text()))
  metadata.write_text(repr(mapping))
 code=Path('research/experiments/sparrow/lexcmp.py').read_text().replace('bin/sparrow','bin/meridian')
 sp.run([sys.executable,'-c',code,name],check=True)
 raw=compressed.read_bytes()
 assert len(raw)+raw.count(b'\n')<=65536 and not b'\r' in raw
 assert 'TRIAL' not in z
 compile_one(name+'_min',raw.decode(),output=name)
 if not write:return
 for p in Path('research/tests/ex').glob('*.in'):
  out=B/(name+'.warm')
  with p.open()as inp,out.open('w')as o:sp.run([B/name],env=dict(os.environ,ROUTE_TL='.2'),stdin=inp,stdout=o,check=True)
  sp.check_output([B/'scorer',p,out])
 if write:
  for src,dst in [(compressed,Path('versions/compact',name+'.cpp')),(B/(name+'.cpp'),Path('research/sources/former_names','solver_'+name+'.cpp'))]:
   with dst.open('xb')as f:f.write(src.read_bytes())
 print(name,'CRLF',len(raw)+raw.count(b'\n'),hashlib.sha256(raw).hexdigest(),flush=True)
def first(name):
 from dualend import close2
 from pricing import pricing,anchor
 z=kagu()
 if name in ['mr01','mr02','mr03']:
  mode=dict(mr01=0,mr02=3,mr03=1)[name]
  z=close2(z).replace('atoi(envs("TRIAL","0"))',str(mode)).replace('fade=.058','fade=.075')
 elif name.startswith('mprice'):
  mode=int(name[6:])
  z=pricing(z,mode)
  if mode&128:z=anchor(z)
 else:raise ValueError(name)
 return trim(z)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=first(name)
  if os.getenv('CHECK'):print(len(z));continue
  compact(name,z)

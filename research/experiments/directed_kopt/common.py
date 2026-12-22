from pathlib import Path
import sys
k=Path(__file__).resolve().parent
sys.path.insert(0,str(k.parent/'dunlin_base'))
from lab import *
j=root/'bin/directed_kopt'
def source(name):return (k/(name+'.inc')).read_text()+'\n'
def write(n,z):
 path=k/(n+'.cpp')
 if path.exists():assert path.read_text()==z,n
 else:
  with path.open('x')as o:o.write(z)
 return path
def cc(n,opts=()):
 file=k/(n+'.cpp')
 out=sp.run(['g++-16','-std=c++23','-O3','-march=native',*opts,file,'-o',g/n],stdout=sp.PIPE,stderr=sp.STDOUT)
 (j/(n+'.build')).write_bytes(out.stdout)
 if out.returncode:print(out.stdout[:1200].decode());out.check_returncode()
 print('compiled',n,flush=True)

"""Compare Spoonbill with the same scalar-width check as the Dunlin control."""
from lab import *
from baseline import verify
def prepare():
 s=verify().read_bytes()
 d=Path('versions/compact/dunlin.cpp').read_bytes()
 chk=Path('versions/compact/dunlin00a.cpp').read_bytes()[len(d):].replace(b'Dunlin',b'Spoonbill')
 assert chk.strip().startswith(b'// Spoonbill control.')and chk.count(b'static_assert')==1
 for p in [f,g,Path('versions/compact')]:
  dst=p/'spoonbillb.cpp'
  with dst.open('xb')as o:o.write(s+chk)
 assert len(s+chk)+(s+chk).count(b'\n')<65536
def test():
 p=Path('versions/compact/spoonbillb.cpp')
 assert verify().read_bytes()==p.read_bytes()[:64335]
 assert p.read_bytes()==(g/p.name).read_bytes()==(f/p.name).read_bytes()
 compile_all('spoonbillb')
 def code(n):
  v=sp.check_output(['otool','-t',g/n]).splitlines()
  assert v[1]==b'(__TEXT,__text) section' and len(v)>7000
  return b''.join(v[2:])
 assert code('spoonbill')==code('spoonbillb')
 print('Spoonbill local executable instructions matched',digest(p),'size',p.stat().st_size+p.read_bytes().count(b'\n'),flush=True)
if __name__=='__main__':
 if len(sys.argv)>1:prepare()
 else:test()

from lab import *
def check():
 base()
 z=Path('versions/compact/dunlin.cpp').read_bytes();v=Path('versions/compact/dunlin00a.cpp').read_bytes()
 assert v.startswith(z) and v== (f/'dunlin00a.cpp').read_bytes()==(g/'dunlin00a.cpp').read_bytes()
 assert v[len(z):].decode().strip().splitlines()[-1]=='static_assert(sizeof(int)==4 && sizeof(long long)==8 && sizeof(double)==8);'
 def code(n):
  v=sp.check_output(['otool','-t',g/n]).splitlines()
  assert v[1]==b'(__TEXT,__text) section' and len(v)>7000
  return b''.join(v[2:])
 a=code('dunlin');b=code('dunlin00a')
 print('Identical machine instructions',a==b,hashlib.sha256(a).hexdigest(),hashlib.sha256(b).hexdigest())
 assert a==b
if __name__=='__main__':check()

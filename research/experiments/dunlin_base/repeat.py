"""Archive a control under a distinct receipt label. 00 is the original Dunlin byte for byte."""
from lab import *
def prepare(n):
 base()
 p=root/'versions/compact/dunlin.cpp'
 text=p.read_bytes()
 if n=='dunlin00':
  assert len(text)==64334
 elif n=='dunlin00a':
  text+=b'\n// Dunlin control. Verify the scalar widths for the route and its objective.\nstatic_assert(sizeof(int)==4 && sizeof(long long)==8 && sizeof(double)==8);\n' 
 else:raise ValueError(n)
 assert len(text)+text.count(b'\n')<65536
 for dst in (g/(n+'.cpp'),root/'versions/compact'/(n+'.cpp')):
  with dst.open('xb')as w:w.write(text)
 assert (g/(n+'.cpp')).read_bytes()==(root/'versions/compact'/(n+'.cpp')).read_bytes()==text
 print('bytes and CRLF',len(text),len(text)+text.count(b'\n'),digest(g/(n+'.cpp')))
if __name__=='__main__':prepare(sys.argv[1])

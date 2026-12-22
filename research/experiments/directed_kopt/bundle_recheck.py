"""Restore a reserved keyword and repeat every normal release check."""
from second_bundle import *
import ast,re,shutil
b=root/'bin/sparrow';scripts=k.parent/'sparrow'
def repair():
 name='pathlk52_min'
 p=b/(name+'.cpp');mp=p.with_suffix('.map')
 assert not (root/'versions/compact/pathlk52.cpp').exists()
 book=ast.literal_eval(mp.read_text())
 if 'static_assert'in book:
  token=book.pop('static_assert')
  src=p.read_text()
  assert token=='b8' and src.count('b8(sizeof(t)==')==1
  pattern=r'\b'+token+r'\b'
  assert len(re.findall(pattern,src))==1
  for a in [p,mp]:
   backup=j/(a.name+'.before_keyword')
   if not backup.exists():backup.write_bytes(a.read_bytes())
  p.write_text(re.sub(pattern,'static_assert',src))
  mp.write_text(repr(book))
 assert 'static_assert(sizeof(t)=='in p.read_text() and p.stat().st_size+p.read_bytes().count(b'\n')<=65536
def checkall():
 x=second();repair()
 for n,z in x.items():
  assert (b/(n+'.cpp')).read_text()==z
  h=(b/(n+'_min.cpp')).read_bytes()
  print(n,len(h)+h.count(b'\n'))
  assert len(h)+h.count(b'\n')<=65536
 sp.check_call(['bash',scripts/'compile.sh',*[v for t in x for v in [t,t+'_min']]])
 sp.check_call([sys.executable,scripts/'lexcmp.py',*x])
 for name,z in x.items():
  sp.check_call([sys.executable,scripts/'check.py',name])
  sp.check_call([sys.executable,scripts/'resident.py',name])
  assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==z
  shutil.copyfile(root/'versions/compact'/(name+'.cpp'),g/(name+'.cpp'))
  shutil.copy2(b/(name+'_min'),g/name)
  print(name,digest(g/(name+'.cpp')),flush=True)
if __name__=='__main__':checkall()

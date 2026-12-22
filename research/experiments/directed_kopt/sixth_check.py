"""Restore a standard library name and repeat every normal release check."""
from sixth_bundle import *
import ast,re,shutil
b=root/'bin/sparrow';scripts=k.parent/'sparrow'
def repair():
 name='pathlk63_min'
 p=b/(name+'.cpp');mp=p.with_suffix('.map')
 assert not (root/'versions/compact/pathlk63.cpp').exists()
 book=ast.literal_eval(mp.read_text())
 if 'accumulate'in book:
  token=book.pop('accumulate')
  src=p.read_text()
  assert token=='gb' and src.count('gb(p,p+m,0LL)')==1
  pattern=r'\b'+token+r'\b'
  assert len(re.findall(pattern,src))==1
  for a in [p,mp]:
   backup=j/(a.name+'.before_accumulate')
   if not backup.exists():backup.write_bytes(a.read_bytes())
  p.write_text(re.sub(pattern,'accumulate',src))
  mp.write_text(repr(book))
 assert 'accumulate(p,p+m,0LL)'in p.read_text() and p.stat().st_size+p.read_bytes().count(b'\n')<=65536
def checkall():
 x=choices();repair()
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

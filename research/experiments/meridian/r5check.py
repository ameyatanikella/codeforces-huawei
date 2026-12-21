from panel import *
from hashlib import sha256
def chunk(path):
 return sp.check_output(['otool','-t',path]).split(b'\n',1)[1]
def link():
 for name,suffix in [('r5ejuc','_ejuc'),('r5ej','_ej'),('r5uc','_uc'),('r5plain','')]:
  src=Path('bin/apex915/apexr5'+suffix+'_g16')
  target=B/name
  if not target.exists():target.symlink_to(os.path.relpath(src,B))
  assert target.samefile(src)
 print('machine code',sha256(chunk(B/'r5ejuc')).hexdigest(),flush=True)
 assert chunk(B/'r5ejuc')==chunk(B/'r5ejuc_match')
if __name__=='__main__':
 link()
 if len(sys.argv)>1:run('r5check51','traits80315:2:17:25,spread90531:2:14:20,dag65037:2:15:22,tight671293:0:2:6',3.6,12345,'dunlin','dunlin:r','r5ejuc','r5ejuc:r','r5ej','r5uc','r5plain')

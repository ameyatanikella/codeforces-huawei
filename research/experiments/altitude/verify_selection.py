import subprocess as sp,concurrent.futures as cf
from pathlib import Path
here=Path('bin/quarry/tests')
def check(f):
 with f.open()as file:
  n=int(file.readline().split()[0])
  for _ in range(3*n):file.readline()
  m=int(file.readline())
  for _ in range(m):file.readline()
  span=sum(int(b)-int(a)+1 for a,b in (file.readline().split()for _ in range(n)))
 tag='altitude' if span>n*160 else 'updraft'
 selected=here/('glide_'+f.stem+'1.out')
 assert selected.read_bytes()==(here/(tag+'_'+f.stem+'1.out')).read_bytes(),f
 return True
files=sorted(Path('research/tests/ex').glob('*.in'))+sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00_*.in'))
print(sum(map(check,files)), 'selected paths matched under a fixed clock')

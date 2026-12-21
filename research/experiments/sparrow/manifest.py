from pathlib import Path
import sys,re,subprocess as sp
d=Path(__file__).parent
b=Path('bin/sparrow')
used=set();n=0
for tag in sys.argv[1:]:
 p=d/f'b{tag}.sh';sp.run(['bash','-n',p],check=True)
 for line in p.read_text().splitlines():
  if 'bench.py ' in line:
   a=line.split('bench.py ')[1].split()
   tag0,fd,seeds=a[:3]
   if not fd.startswith('@'):continue
   folder=b/fd.split('/')[-1]
   if not folder.is_dir():print('generate',folder);continue
   nc={s:len(list(folder.glob(f'p*_s0{s}_*.in')))for s in seeds}
   if min(nc.values())==0:print(tag0,'unknown group',folder,nc)
   if tag0 in used or (d/(tag0+'.csv')).exists():print('existing',tag0)
   used.add(tag0)
  if 'probe.py ' in line:n+=1
print(len(used),'bench panels and',n,'probes')

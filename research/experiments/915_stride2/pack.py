from pathlib import Path
import sys,subprocess as sp,shutil
sys.path.insert(0,'research/experiments/sparrow')
from light import squeeze,b
d=Path(__file__).parent
for arm in sys.argv[1:]:
 name='memo915'+arm
 s=(d/(arm+'.cpp')).read_text()
 squeeze(name,s,618,65980)
 assert (b/(name+'.cpp')).read_text()==s
 sp.run(['python3','research/experiments/sparrow/lexcmp.py',name],check=True)
 dest=Path('versions/compact')/(name+'.cpp')
 shutil.copyfile(b/(name+'_min.cpp'),dest)
 shutil.copyfile(b/(name+'_min.map'),dest.with_suffix('.map'))
 sp.run(['g++-16','-O3','-march=native','-std=c++23',dest,'-o',d/(arm+'release')],check=True)

from pathlib import Path
import subprocess
from bench import bench,base
exec(open('base.py').read())
exec(open('accel.py').read())
for name in ['bfast','newt','newfast']:
 s=Path('release.cpp').read_text() if name!='bfast' else Path('../v26/release_b.cpp').read_text()
 if name=='bfast':exec(open('core.py').read())
 else:pre(' BADN=0;\n}', ' if(getenv("LOG"))fprintf(stderr,"%ld/%ld",accepted,iters);')
 if name!='newt':accelerate()
 put(base/(name+'.cpp'))
 subprocess.run(['g++','-O3','-std=c++20','-march=native',str(base/(name+'.cpp')),'-o',str(base/name)],check=True)
files=subprocess.check_output(['python3','mixset.py','277'],text=True).split()
bench('speed.csv','1.5','v20,v26b,st20,bfast,newt,newfast','12345',files)

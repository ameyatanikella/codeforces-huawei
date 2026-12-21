from pathlib import Path
import subprocess
a,b=[subprocess.check_output(['otool','-t',Path('bin/sparrow',q)]).splitlines()[1:] for q in ('loom','loom_compare')]
print('Loom: compare restored machine code',a==b,len(a),len(b))
if a!=b:
 dif=[i for i,(x,y)in enumerate(zip(a,b)) if x!=y]
 print(len(dif),'different rows',dif[:5])

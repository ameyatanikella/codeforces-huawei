"""Get peak RSS from one child without querying the system clock frequency."""
import os,resource,subprocess,sys,time
from pathlib import Path
name=sys.argv[1]
b=Path('bin/sparrow')
p=b/(name+'_min')
test=b/'runoff/p10_s00_N500.in'
res=b/(name+'_peak.out')
with test.open()as inp,res.open('w')as out:
 t=time.monotonic()
 subprocess.run([p],stdin=inp,stdout=out,check=True,timeout=12)
 peak=resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss
 if sys.platform!='darwin':peak*=1024
 print(name,'duration %.3f'%(time.monotonic()-t),'peak MiB %.2f'%(peak/1048576),flush=True)
 assert peak<256*1048576
subprocess.run(['bin/scorer',test,res],check=True)

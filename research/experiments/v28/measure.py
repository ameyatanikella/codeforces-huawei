from pathlib import Path
import sys,os,resource,time,subprocess
arm=sys.argv[1]
src=sys.argv[2]
exe=Path(os.environ.get('BINDIR','/tmp/ic28'))
with open(src) as f,open(exe/('rss'+arm+'.out'),'w') as o:
 t=time.monotonic()
 subprocess.run([exe/arm],stdin=f,stdout=o,check=True)
 u=resource.getrusage(resource.RUSAGE_CHILDREN)
 print(arm,src,round(time.monotonic()-t,3),round(u.ru_utime+u.ru_stime,3),u.ru_maxrss,round(u.ru_maxrss/1024/(1024 if sys.platform=='darwin' else 1),3),'MiB')
print(subprocess.check_output([exe/'score',src,exe/('rss'+arm+'.out')],text=True))

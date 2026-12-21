"""Serialize offline diagnostics with our own controlled timing drivers."""
from pathlib import Path
import sys,os,time,subprocess
from machine import monitor
flag=Path('bin/v44_study/ongoing-diagnostic')
if __name__=='__main__':
 monitor()
 with flag.open('x')as f:f.write(str(os.getpid()))
 try:
  # No process signaling. Let any live timing batch finish its full budget.
  time.sleep(5.25)
  monitor()
  subprocess.run(sys.argv[1:],check=True)
 finally:
  flag.unlink(missing_ok=True)

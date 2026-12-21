import subprocess, time, os, re
from pathlib import Path
def check():
 s=subprocess.check_output(['memory_pressure','-Q'],text=True)
 q=int(re.search(r'free percentage: (\d+)%',s)[1])
 return q
def monitor():
 while check()<18:
  print('Paused while memory is busy',flush=True);time.sleep(12)

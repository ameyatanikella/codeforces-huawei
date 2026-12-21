"""Supplemental wall-clock tests on the four-worker setting authorized during outside activity.
Report CPU/wall and background activity separately. Keep the idle-host runs distinct."""
from pathlib import Path
import os,sys,time,subprocess,statistics,csv,re
import panel as p
from machine import monitor,check
def active():
 ps=subprocess.check_output(['ps','-Ao','pid,pcpu,comm'],text=True)
 c=[]
 for l in ps.splitlines()[1:]:
  i,f,path=l.split(maxsplit=2)
  if int(i)==os.getpid() or 'v44_study/' in path:continue
  if float(f)>55:c.append(float(f))
 return len(c),sum(c)
def supplement(tag,folder,seconds,subset,*arms):
 assert tag.startswith('shared_')
 with (p.d/(tag+'.load')).open('a')as f:
  def sample():
   monitor()
   while True:
    count,load=active()
    f.write(f'{time.time():.2f} {count} {load:.1f} {check()}\n');f.flush()
    if load<=475:return
    time.sleep(2)
  p.quiet=sample
  p.busy=lambda:[]
  p.run(tag,folder,seconds,4,subset,*arms)
 rows=list(csv.DictReader((p.d/(tag+'.csv')).open()))
 print('Shared host. Max MiB',max(int(r['rss']) for r in rows)/2**20)
 for a in p.controls+list(arms):
  qs=sorted(float(r['cpu'])/float(r['elapsed']) for r in rows if r['arm']==a)
  print(a,'CPU/wall mean',round(statistics.mean(qs),3),'p10',round(qs[len(qs)//10],3))
if __name__=='__main__':supplement(*sys.argv[1:])

"""Run only a small panel under moderate load, logging pressure before and after batches."""
import panel as p
import sys,time,subprocess,os
from machine import check
def shared(tag,folder,seconds,subset,*arms):
 with (p.d/(tag+'.load')).open('a') as f:
  def sample():
   ps=subprocess.check_output(['ps','-Ao','pid,pcpu,comm'],text=True)
   busy=[]
   for l in ps.splitlines()[1:]:
    i,c,path=l.split(maxsplit=2)
    if int(i)!=os.getpid() and 'v46_study/' not in path:busy.append(float(c))
   load=sum(busy);mem=check()
   print(round(time.time(),2),round(load,1),mem,sum(x>55 for x in busy),file=f,flush=True)
   return ['load'] if load>740 or mem<25 else []
  p.busy=sample
  p.run(tag,folder,seconds,6,subset,*arms)
if __name__=='__main__':shared(*sys.argv[1:])

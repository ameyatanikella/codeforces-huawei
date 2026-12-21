"""Pair equal proposal and finish budgets without claiming a time-equivalent score."""
import sys, os, subprocess, signal, time
from pathlib import Path
import panel as p
from machine import check,monitor
original=p.identify
worker_limit=4
def invoke(tag,folder,steps,beams,subset,*arms):
 assert int(steps)%256==0
 def identify(arm):
  path,options=original(arm)
  options.update(ROUTE_STEPS=steps,ROUTE_BEAMS=beams,ROUTE_TL='60')
  if arm=='repeat':options['ROUTE_RNG']='131974'
  return path.with_name('fixed_'+path.name),options
 p.identify=identify
 p.quiet=monitor
 p.busy=lambda:[]
 old=p.launch
 p.launch=lambda *args:old(*args[:-1],20.)
 p.verdict=lambda code,killed,wall,cpu,rss,v,mode,valid:('FIXED_STOP' if killed or code in (6,7,8,9) else 'RE' if code else 'MLE' if rss>256*1048576 else 'INVALID' if not valid else 'OK')
 print('Fixed-work diagnostics',steps,beams,'repeat seed 131974, memory',check(),flush=True)
 p.run(tag,folder,'fixed_'+str(steps)+'_'+str(beams),worker_limit,subset,*arms)
if __name__=='__main__':invoke(*sys.argv[1:])

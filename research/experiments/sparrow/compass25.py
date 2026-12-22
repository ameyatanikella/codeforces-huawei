from workshop import *
from both import csv,effect,st,defaultdict,math
from azimuth_pilot import report as az
from zephyr_pilot import report as ze
def report(tag):
 a=defaultdict(list)
 for row in csv.DictReader(open(d/(tag+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if n.split(':')[0]not in ['mantle','helmsman']:continue
  t=next(y for y in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith(('mantle ','helm ')))
  x=t.split()[1:]
  it,ac,asks,changes=map(int,x[:4]);a[n].append([it/1e6,ac/1e3,asks/1e3,changes/1e3,changes/max(asks,1)])
 print(tag,'step and acceptance counts (M/k), tests, changes, rate')
 for k in sorted(a):print(k,*('%.3f'%st.mean(v)for v in zip(*a[k])))
 az(tag);ze(tag)
if __name__=='__main__':
 os.environ['PANEL']='1,3,6,11,12,15,17,20,22,23'
 arms={'azimuth':[0,1,3,65,519],'helmsman':[0,1,3,17],'zephyr':[0,1,515,1029,2097],'mantle':[0,1,5,35,65]}
 hi=dict(azimuth=32768,helmsman=0,zephyr=16384,mantle=4096)
 trial('compass25Check','thicket',0,[f'{k}:{hi[k]+m}'for k,v in arms.items()for m in v],.55,517382)
 report('compass25Check')
 os.environ['PANEL']='1,2,3,4,6,7,8,9,11,12,13,14,16,17,18,20,21,22,23,24'
 arms={'azimuth':[0,1,2,3,5,17,33,65,513],'helmsman':[0,1,2,3,17,33],'zephyr':[0,1,5,9,17,65,1025,2049],'mantle':[0,1,5,17,33,65,513]}
 trial('compass25Large','ascent',1,[f'{k}:{m}'for k,v in arms.items()for m in v],3.39,976154)
 summary(['compass25Large'])
 report('compass25Large')

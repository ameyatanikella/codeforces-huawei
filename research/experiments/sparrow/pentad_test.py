from workshop import *
from duels import read,report,st,tally
arms=[0,1,3,10,11,19,27,35,67,131,155,7,31,279,407]
def inspect(tag):
 data=read([tag])
 count=0
 for n in sorted(next(iter(data.values()))):
  if not n.startswith('pentad:'):continue
  a=[]
  for _,p in data:
   f=b/tag/(p+'_'+n+'.log')
   lines=[list(map(int,v.split()[1:]))for v in f.read_text().splitlines()if v.startswith('pentad ')]
   assert lines
   a.append(max(lines,key=lambda q:q[0]))
  q=[sum(c)for c in zip(*a)]
  count+=q[5]
  print(n,'iterations, accepted, considered, live, tested, audited, installed, 2nd',*q)
  if not n.endswith(':0'):assert q[2]>0
 if tag=='pentadAudit':assert count>0
 else:
  for m in arms[1:]:
   n='pentad:'+str(m)
   x=[float(r[n]['points'])-float(r['pentad:0']['points'])for r in data.values()]
   print(n,'v0','%+.3f %.3f'%(st.mean(x)*25,st.stdev(x)*25/len(x)**.5),tally(x))
  report([tag])
if __name__=='__main__':
 os.environ['PANEL']='1,4,8,9,10,11,14,17,21,25'
 trial('pentadAudit','bayfield',1,['pentad:'+str(m+32768)for m in (3,27,67,155,279,407)],.58,299053)
 inspect('pentadAudit')
 del os.environ['PANEL']
 trial('pentadCoast','narrows',0,['pentad:'+str(m)for m in arms]+['yoke:3','yoke:129','terrace:257','longspur_min'],3.39,80185)
 inspect('pentadCoast')

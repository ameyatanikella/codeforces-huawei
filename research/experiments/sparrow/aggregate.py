from collections import defaultdict
from pathlib import Path
import statistics as st,csv,sys,os
d=Path(__file__).parent
def read(tags,base='spinnaker'):
 by=defaultdict(lambda:defaultdict(list))
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   name=r['name'].replace(':r','')
   if name.startswith('v38_') or name=='v36d':continue
   if os.getenv('PANEL') and int(r['case'][1:3])not in list(map(int,os.getenv('PANEL').split(','))):continue
   by[r['case']][name].append(float(r['points']))
 return {k:{a:st.mean(v) for a,v in b.items()}for k,b in by.items()if base in b}
def stat(b,name,base='spinnaker'):
 t=[v[name]-v[base]for k,v in b.items() if name in v and base in v]
 if len(t)<3:return []
 group=defaultdict(list)
 for k,v in b.items():
  if name in v and base in v:group[k[:3]].append(v[name]-v[base])
 return [len(t),25*st.mean(t),25*st.stdev(t)/len(t)**.5,25*st.median(t),sum(x>1e-6 for x in t),sum(x<-1e-6 for x in t),25*st.mean(sorted(t)[len(t)//6:len(t)-len(t)//6]),sum(st.mean(v)>1e-6 for v in group.values())]
def report(tags,base='spinnaker'):
 b=read(tags,base)
 print('arm             n /25    se   med   W  L  trim groups+')
 z={name:stat(b,name,base) for name in set().union(*(x.keys()for x in b.values())) if name!=base}
 for k,v in sorted(z.items(),key=lambda it:-it[1][1] if it[1]else 0):
  if v:print('%-15s%2d%+6.2f%5.2f%+6.2f%3d%3d%+6.2f%3d'%(k,*v))
if __name__=='__main__':
 from leader import by_panel
 base=by_panel(sys.argv[1:])
 print('Control',base)
 report(sys.argv[1:],base)


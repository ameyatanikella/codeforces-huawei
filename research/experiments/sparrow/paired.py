from aggregate import *
import math
def stack(tags,base='spinnaker'):
 data={}
 for t in tags:
  tag=t.split(',')
  for k,v in read(tag,base).items():data[(tag[0],k)]=v
 return data
def compare(tags,base):
 obj=stack(tags,base);ret=[]
 for name in set().union(*(x.keys()for x in obj.values()))-{base}:
  profiles=defaultdict(list)
  for (p,k),v in obj.items():
   if name in v:profiles[p,k[:3]].append(25*(v[name]-v[base]))
  if len(profiles)<4:continue
  y=[st.mean(w)for w in profiles.values()]
  n=sum(map(len,profiles.values()))
  delta=st.mean(y);se=st.stdev(y)/math.sqrt(len(y))
  ret.append((delta-se*.8,name,delta,se,st.median(y),sum(w>1.e-6 for w in y),len(y),n))
 print('arm              mean  family SE median positive N')
 for _,name,delta,se,m,w,l,n in sorted(ret,reverse=True):
  print('%-16s %+6.3f %6.3f %+6.3f %2d/%2d %3d'%(name,delta,se,m,w,l,n))
if __name__=='__main__':
 from leader import by_panel
 base=by_panel(sys.argv[1:]);print('Control',base)
 compare(sys.argv[1:],base)

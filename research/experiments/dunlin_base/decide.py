"""Selection from one screen, before opening any other panel."""
from lab import *
def order(tag,prefix):
 data=read([tag]);ctrl=prefix+':0'
 scores=[]
 for name in next(iter(data.values())):
  if not name.startswith(prefix+':')or name==ctrl:continue
  z=[];d=[];separate=[[],[]]
  for row in data.values():
   x=float(row[name]['points'])
   for idx,n in enumerate(['dunlin','dunlin~']):separate[idx].append(x-float(row[n]['points']))
   d.append(25*(separate[0][-1]+separate[1][-1])*.5)
   z.append(25*(x-float(row[ctrl]['points'])))
  mean=st.mean(d);sd=st.stdev(d)/math.sqrt(len(d))
  nominal=st.mean(z)
  pair=[25*st.mean(t)for t in separate]
  drop=st.mean(sorted(d)[:-2])
  merit=.6*mean+.2*nominal+.2*drop-.55*sd
  scores.append(dict(merit=merit,id=int(name.split(':')[1]),mean=mean,se=sd,off=nominal,minRef=min(pair),drop=drop))
 return sorted(scores,key=lambda a:a['merit'],reverse=True)
def printorder(tag,prefix):
 a=order(tag,prefix)
 print('screen',tag,'rank id  mean  se  disabled  lowD  drop2')
 for r in a:print('%+.3f %d %+.3f %.3f %+.3f %+.3f %+.3f'%tuple(r.values()))
if __name__=='__main__':
 for p in sys.argv[1:]:printorder(p+'_a',p)

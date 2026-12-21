from fresh import cf,cfg,sizes,make,os
def cases():
 for t in range(1,26):
  k=str(t);n=int(sizes[k]['N'])
  for r in range(2):
   d=cfg[k][0].copy()
   d['plant']=min(d.get('plant',0),(.22,.08)[r])
   d['chainfrac']=(.5,.25)[r]
   d['win']=max((.4,.8)[r],d.get('win',.5))
   d['edges']=min(d.get('edges',0),(3.,1.75)[r])
   if d['edges']>0:d['span']=max(d.get('span',0),n//(3-r))
   yield ('broad%d'%r,t,n,61151150+t+9323*r,d)
if __name__=='__main__':
 with cf.ProcessPoolExecutor(min(7,int(os.environ.get("WORKERS",7)))) as e:list(e.map(make,cases()))

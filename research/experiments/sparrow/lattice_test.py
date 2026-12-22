from lattice import *
from duels import *
def results(tag,check=False):
 data=read([tag]);track=defaultdict(list)
 for a,c in data:
  f=b/a/(c+'_latcomp:'+('32768'if check else'0')+'.log')
  for l in f.read_text().splitlines():
   if l.startswith('lattice '):
    k,v,rev,n,i,org,new,found,audited,steps,sec,old,next_,dx=map(float,l.split()[1:])
    assert old<=next_+1.e-9 and abs(dx)<15 and steps>=int(c.split('_N')[1])
    track[c,k][0:0]=[(int(v),org,new,found,audited,sec,old,next_,dx)]
 modes0=[0,15] if check else modes
 assert all(sorted(t[0]for t in g)==modes0 for g in track.values())
 assert len(track)>=len(data)*2
 rid={(c,k):{x[0]:x[1:]for x in g}for(c,k),g in track.items()}
 n=len(data);print(n,'trajectories,',len(rid),'stages, aggregate gains per 25 before postprocessing')
 for i in modes0:
  vals=[r[i] for r in rid.values()]
  org,new,found,audited,sec,old,next_,dx=map(sum,zip(*vals))
  net=defaultdict(float)
  for (c,k),r in rid.items():
   assert abs(r[i][-2]-r[0][-2]-r[i][-1])<1.e-9
   net[c]+=25*r[i][-1]
  if check and i:assert audited>0
  print(i,'new',int(new),'of',int(org),'hits',int(found),'audit',int(audited),'ms/case %.1f'%(1000*sec/n),'sum %.4f additional %+.4f %.4f'%(25*(next_-old)/n,st.mean(net.values()),st.stdev(net.values())/n**.5),tally(net.values()))
if __name__=='__main__':
 os.environ['PANEL']='1,3,4,8,15,16,23'
 trial('latticeCheck','foreshore',0,['latcomp:32768'],.71,365292)
 results('latticeCheck',True);del os.environ['PANEL']
 trial('latticeTrail','bayfield',1,['latcomp:0'],3.39,12345-87123)
 results('latticeTrail')

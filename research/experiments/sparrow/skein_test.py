from workshop import *
from duels import *
options=[0,1,2,4,8,9,10,12,17,20,24,33,36,40,65,68,72]
def stats(tag,check=False):
 data=read([tag]);tested=0
 for n in sorted(a for a in next(iter(data.values()))if a.startswith('skein:')):
  a=[]
  for t,p in data:
   f=b/t/(p+'_'+n+'.log')
   row,=[s for s in f.read_text().splitlines()if s.startswith('skein ')]
   q=list(map(int,row.split()[1:]))
   assert q[2]==q[4]+q[5]
   a.append(q)
  it,ac,ne,im,ok,undo,audited=map(sum,zip(*a))
  tested+=audited
  if check:assert audited==ne*2+im and ne>0
  v=[]
  if not check:v=[float(r[n]['points'])-float(r['skein:0']['points'])for r in data.values()]
  print(n,'steps M',round(it/1e6,1),'new, immediate, continued, accuracy',ne,im,ok,round(ok/max(1,ne),3),('vs0 %+.3f %.3f %s'%(25*st.mean(v),25*st.stdev(v)/(len(v)**.5),tally(v))if v else''),flush=True)
 if not check:report([tag])
 if check:print('full checks',tested);assert tested>0
if __name__=='__main__':
 os.environ['PANEL']='2,3,5,6,8,10,13,16,19,21,24'
 trial('skeinCheck','narrows',1,['skein:'+str(32768+m)for m in [1,2,4,12,17,36,65,72]],.57,130755)
 stats('skeinCheck',True);del os.environ['PANEL']
 group=['skein:'+str(m)for m in options]+[k+'_min'for k in ('redwing','pratincole')if Path('versions/compact',k+'.cpp').exists()]
 trial('skeinFlow','headland',1,group,3.39,12345-87123)
 stats('skeinFlow')

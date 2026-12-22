from workshop import *
from duels import *
arms=[0,1,2,3,4,5,8,9,11,15,18,19,34,35,65,67,129,131,258,259,514,515]
def scan(tag,check=False):
 rows=read([tag])
 all_audits=0;probed=0
 for key in sorted(k for k in next(iter(rows.values()))if k.startswith('inlay:')):
  m=int(key.split(':')[1])
  q=[];v=[]
  for (t,p),r in rows.items():
   f=b/t/(p+'_'+key+'.log')
   line,=[s for s in f.read_text().splitlines()if s.startswith('inlay ')]
   q.append(list(map(float,line.split()[1:])))
   if not check:v.append(float(r[key]['points'])-float(r['inlay:0']['points']))
  it,ac,sites,ch,offers,us,passed,rep,n,time=map(sum,zip(*q))
  assert ch>=0 and rep>=0 and ((not m)or n>0 and time>0)
  if check:
   if m&1:assert offers>0 and rep>0
   assert ch>0 and ch<=sites/73
   all_audits+=ch;probed+=rep
  print(key,'steps M, accepts k, offered, led, closed, avg ms',round(it*1e-6,1),int(ac/1e3),int(offers),int(us),int(passed),round(time/len(q),2),('versus neutral %+.3f %.3f %s'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5,tally(v))if v else''),flush=True)
 if check:print('verified:',int(all_audits),'donor prices,',int(probed),'reconstructions')
 else:report([tag])
if __name__=='__main__':
 os.environ['PANEL']='1,2,5,7,10,13,15,17,20,24'
 trial('inlayAudit','narrows',1,['inlay:'+str(m+32768)for m in [1,3,15,18,65,131,515]],.5,95847)
 scan('inlayAudit',True);del os.environ['PANEL']
 trial('inlayCoast','narrows',1,['inlay:'+str(m)for m in arms],3.39,12345-87123)
 scan('inlayCoast')

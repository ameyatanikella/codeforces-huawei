from orbit import *
from balanced_clock import test
def develop():
 return insert(source('carrier'),'shuttle','shuttle.batch(s,win,grow,frac,invT,price,pressure)',r"""
 auto&ex=shuttle;
 fprintf(stderr,"carry %.6f %ld %lld %lld %lld %lld %lld %lld %lld %lld\n",ex.spent,iters,ex.roots,ex.expanded,ex.tested,ex.accepted,ex.deep,ex.checked,ex.network,ex.changed);""",'511')
n='lkcarrier'
def audit(tag):
 trials=read([tag]);total=0
 for mode in sorted(next(iter(trials.values()))):
  if not mode.startswith(n+':'):continue
  data=[list(map(float,(g/tag/(c+'_'+mode+'.log')).read_text().split()[1:]))for t,c in trials]
  v=list(map(st.mean,zip(*data)))
  total+=sum(z[7]for z in data)
  print(mode,'ms %.1f it %.1f roots %.1fk pass %.0f extensions %.0f variable %.0f depth %d'%(v[0]*1000,v[1]/1e6,v[2]/1e3,v[5],v[8],v[9],max(z[6]for z in data)))
 print('full checks',int(total))
def verify():
 write(n,develop());cc(n)
 tag='lkcarrierproof'
 trial(tag,'balance4',1,[n+':'+str(65536+i)for i in (1,6,10,159,450,894)],.58,346582,include={1,2,4,7,9,11,13,14,16,18,20,22,23,25})
 audit(tag)
def benchmark():
 modes=[0,1,2,4,8,16,32,64,128,130,144,160,256,512,1024,1152,2048]
 tag='lkcarrier_a'
 test(tag,'balance16',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk26','pathlk31','pathlk33','pathlk35','pathlk36','pathlk37','pathlk38'],3.6,419235)
 audit(tag);report([tag])
if __name__=='__main__':
 from reclock import fix
 fix()
 from marchrelease import issueSix
 issueSix()
 verify();benchmark()

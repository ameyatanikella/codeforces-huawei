from orbit import *
from balanced_clock import test
def generate():
 return insert(source('rematch'),'market','market.run(s,win,grow,frac,invT,price,pressure)',r"""
 auto&ex=market;
 fprintf(stderr,"rematch %.6f %ld %lld %lld %lld %lld %lld %lld %lld %lld %.8f\n",ex.spent,iters,ex.draws,ex.agents,ex.partial,ex.success,ex.changed,ex.deep,ex.checked,ex.improved,ex.profit);""","((market.plan&8192)?32767:131071)")
n='lkrematch'
def audit(tag):
 rows=read([tag]);total=0
 for mode in sorted(next(iter(rows.values()))):
  if not mode.startswith(n+':'):continue
  data=[list(map(float,(g/tag/(c+'_'+mode+'.log')).read_text().split()[1:]))for t,c in rows]
  v=list(map(st.mean,zip(*data)))
  total+=sum(z[8]for z in data)
  print(mode,'ms %.1f M-steps %.1f draws %.1f width %.1f choices %.1f pass %.1f changed %.1f depth %d records %.2f gain %.5f'%(v[0]*1000,v[1]/1e6,v[2],v[3]/max(1,v[2]),v[4],v[5],v[6],max(z[7]for z in data),v[9],v[10]))
 print('full checks',int(total))
def proof():
 write(n,generate());cc(n)
 tag='lkrematchproof'
 trial(tag,'balance5',1,[n+':'+str(65536+i)for i in [8193,8194,8196,8208,9232,10384,14354]],.60,345618,include={1,2,5,7,9,10,11,13,14,16,18,20,23,25})
 audit(tag)
def run():
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,4608,5120,6144,8193,8208,9217,13312]
 tag='lkrematch_a'
 test(tag,'balance23',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk26','pathlk34','pathlk36','pathlk37'],3.6,1671928)
 audit(tag);report([tag])
if __name__=='__main__':proof();run()

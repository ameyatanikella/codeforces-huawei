from common import *
from orbit import insert
def build():
 return insert(source('vacancy'),'vacancy','vacancy.batch(s,win,grow,frac,invT,price,pressure)',r"""
 auto&ex=vacancy;
 fprintf(stderr,"vacancy %.6f %ld %lld %lld %lld %lld %lld %lld",ex.spent,iters,ex.attempted,ex.expanded,ex.exact,ex.passed,ex.deep,ex.checks);
 for(auto x:ex.bins)fprintf(stderr," %lld",x);
 fprintf(stderr,"\n");""",'1023')
def stats(tag,prefix='lkvacancy',head='vacancy'):
 d=read([tag])
 for n in sorted(next(iter(d.values()))):
  if not n.startswith(prefix+':'):continue
  a=[list(map(float,next(x for x in (g/t/(c+'_'+n+'.log')).read_text().splitlines()if x.startswith(head+' ')).split()[1:]))for t,c in d]
  v=list(map(st.mean,zip(*a)));print(n,'ms %.1f it %.1f k starts %.1f checked %.0f pass %.0f max %d verify %d'%(v[0]*1000,v[1]/1e6,v[2]/1e3,v[4],v[5],max(x[6]for x in a),sum(x[7]for x in a)),[round(z,2)for z in v[10:]],flush=True)
if __name__=='__main__':
 n='lkvacancy';write(n,build());cc(n)
 trial('lkvacproof','five',0,[n+':'+str(65536+x)for x in [5,2,256,32,68,514]],.77,995512,[1,3,5,7,8,9,10,12,14,17,18,21,25])
 stats('lkvacproof')
 modes=[0,1,2,4,5,8,16,32,64,128,256,512,1024]
 trial('lkvac_a','balance1',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15'],2.75,806701)
 stats('lkvac_a');report(['lkvac_a'])

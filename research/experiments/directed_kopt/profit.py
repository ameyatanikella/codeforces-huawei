from common import *
from orbit import insert
def make():
 a=source('orbit')
 z=a[:a.index(' int labelCover()')]+a[a.index(' // Scan only'):a.index(' bool extend(')]+source('profit')
 z=z.replace('sorted[0]','firstCut').replace('sorted[count-1]','lastCut')
 z=z.replace('deep=max(deep,(long long)count);','deep=max(deep,(long long)count);++got[min(5,count/2)];')
 return insert(source('alpha')+z,'orbit','orbit.active(s,win,grow,frac,invT,price,pressure,deadline)',r"""
 auto&ex=orbit;
 fprintf(stderr,"gainlk %.6f %ld %lld %lld %lld %lld %lld %d",ex.spent,iters,ex.starts,ex.attempts,ex.tries,ex.passed,ex.deep,ex.maxWalk);
 for(auto x:ex.got)fprintf(stderr," %lld",x);
 for(auto x:ex.shut)fprintf(stderr," %lld",x);
 fprintf(stderr,"\n");""")
def summary(tag,n):
 for t in sorted(next(iter(read([tag]).values()))):
  if not t.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+t+'.log')]
  v=list(map(st.mean,zip(*rows)))
  print(t,'ms %.1f it %.1f starts %.0f depth/try %.2f closed %.0f hits %.0f max %d reached %d'%(v[0]*1000,v[1]/1e6,v[2],v[3]/max(1,v[2]),v[4],v[5],max(x[6]for x in rows),max(x[7]for x in rows)),[round(z,1)for z in v[9:14]],flush=True)
if __name__=='__main__':
 n='lkprofit';write(n,make());cc(n)
 trial('lkprofitcheck','four',1,[n+':'+str(65536+v)for v in [1,256,15,97,2176,512]],.92,82372,[1,2,4,5,9,12,13,16,17,19,21,24])
 summary('lkprofitcheck',n)
 suite=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192]
 trial('lkprofit_a','arena4',0,[n+':'+str(v)for v in suite]+['judge403035776','pathlk07'],2.65,763021)
 summary('lkprofit_a',n);report(['lkprofit_a'])

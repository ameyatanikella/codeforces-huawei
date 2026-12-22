from matched import compare as show_paired
from extensions import *
from balanced_clock import test
from interlace import pairs
def build(parent=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('relink')+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',''' relink.mode=atoi(envs("STUDY","0"));RNG combine(rng.s^0x3deffc491ULL);
 static Pivot dual;RNG pivotRng''')
 sub('   if(soft&&frac>=archStart', '''   if(soft&&relink.mode&&frac>=((relink.mode&4096)?.57:.245)&&frac<.935&&!(iters&(relink.mode&8192?32767:131071))){
    double startCall=elapsed();
    bool rev=relink.mode&16384?false:relink.mode&32768?true:combine.range(2);
    accepted+=relink.run(s,win,BEST,combine,price,pressure,invT,rev);
    relink.spent+=elapsed()-startCall;
   }
   if(soft&&frac>=archStart''')
 sub('purse.reset();closeWindows();',r'''auto&h=relink;
 fprintf(stderr,"link %ld %lld %lld %lld %lld %lld %lld %d %d %lld %.8f\n",iters,h.calls,h.steps,h.attempts,h.admitted,h.better,h.promotions,h.longest,h.jump,h.checked,h.spent);
 purse.reset();closeWindows();''')
 return z
def offwalk():
 z=build()
 return z[:z.index(' double maxRowS=0;',z.index('int main(){'))]+r'''
 for(int u=0;u<N;u++)for(int v=0;v<N;v++)junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
 vector<int>a(N),b(N);
 for(int&x:a)x=readInt()-1;for(int&x:b)x=readInt()-1;
 if(!validOrder(a)||!validOrder(b))return 1;
 State first,second;first.init(a);second.init(b);
 scal=.001+38.*min(.01,first.invQG);
 WindowPenalty w;
 fill_n(w.multiplier,N,4);w.init(first);
 auto points=[](double f){return 100.*exp(f)/U;};
 BEST_F=-1e50;offerBest(first);offerBest(second);
 double base=BEST_F,ts=elapsed();
 for(int mode:{128,129,130,132,136,144,148,152,640,1152,1168,1172}){
  for(int dir=0;dir<2;dir++){
   auto s=first;auto win=w;
   relink.mode=mode|65536;relink.run(s,win,second,rng,1.,.04*scal,1./(.065*scal),dir);
   if(!validOrder(BEST.p)||fullCost(BEST.p)>B||abs(scoreF(BEST.p)-BEST_F)>1.e-8)abort();
  }
 }
 printf("%lld %lld %d %d %.9f %.10f %.10f\n",relink.checked,relink.attempts,relink.longest,relink.jump,elapsed()-ts,points(base),points(BEST_F));
}
'''
def offline():
 n='lkrelinkoff';write(n,offwalk());cc(n)
 def testpair(pair):
  case,data=pair
  q=sp.run([g/n],input=data,stdout=sp.PIPE,stderr=sp.PIPE)
  if q.returncode:print(case,q.stderr[:320]);q.check_returncode()
  return [case,*q.stdout.decode().strip().split()]
 with ThreadPoolExecutor(6)as pool:rows=list(pool.map(testpair,pairs()))
 with (k/'relinkparents.csv').open('x')as file:
  c=csv.writer(file);c.writerow('id checked examined length jump time base best'.split());c.writerows(rows)
 v=list(zip(*[[float(x)for x in q[1:]]for q in rows]))
 diff=[b-a for a,b in zip(v[-2],v[-1])]
 print('relink',len(rows),'evaluated',sum(v[1]),'checked',sum(v[0]),'largest',max(v[2]),'gain/25',25*st.mean(diff),'wins',sum(t>1.e-7 for t in diff),'seconds',st.mean(v[4]))
n='lkrelink'
def stats(tag):
 checked=0
 for key in sorted(next(iter(read([tag]).values()))):
  if not key.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+key+'.log')]
  checked+=sum(z[9]for z in rows)
  v=list(map(st.mean,zip(*rows)))
  print(key,'ms %.1f M-steps %.2f calls %.0f steps %.0f attempts %.0f took %.1f better %.1f records %.2f deep %d jump %d'%(1000*v[10],v[0]/1.e6,*v[1:7],max(z[7]for z in rows),max(z[8]for z in rows)))
 print('recomputed',int(checked))
def proof():
 write(n,build());cc(n)
 tag='lkrelinkproof'
 trial(tag,'balance19',1,[n+':'+str(65536+i)for i in [1,2,4,16,128,132,2048,8192,16384,32768]],.8,341812,include={1,2,3,4,5,6,7,8,11,12,15,17,20,21,22,25})
 stats(tag)
def panel():
 assert len(read(['lkrelinkproof']))==16
 tag='lkrelink_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768]
 test(tag,'balance15',1,[n+':'+str(m)for m in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk41','pathlk44','pathlk40']+[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()],3.6,513467)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 run('validate_basin calibrate40')
 panel()
 run('basin teacher_local')

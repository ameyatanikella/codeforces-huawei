"""Keep exploration adaptive to the objective difference between the
live trajectory and its best feasible state. Keep pricing consistent."""
from kagu import *
def modify(z,n=None):
 live=n is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 code=(d/'highwater.inc').read_text()
 if live:
  code=code.replace('TEST','''int count[4]={};
 double total[4][8]={};
 void report(long it,long accepted){
  fprintf(stderr,"highwater %ld %ld",it,accepted);
  for(int j=0;j<4;j++){
   fprintf(stderr," %d",count[j]);
   for(double x:total[j])fprintf(stderr," %.6f",x/max(1,count[j]));
  }
  fprintf(stderr,"\\n");
 }''').replace('LOG','''int j=min(3,int((f-.30)*4./.685));
  count[j]++;
  double x[]={raw/den,gap,max(0.,gap),double(gap>.25),double(gap>1.),double(gap>2.),rate,min(10.,room*invT)};
  for(int t=0;t<8;t++)total[j][t]+=x[t];
  if((mode&8192)&&count[j]%79==1){
   if(abs(s.F()-scoreF(s.p))>1.e-7||!validOrder(BEST.p)||fullCost(BEST.p)>B||abs(BEST_F-scoreF(BEST.p))>1.e-7)abort();
  }''')
  sub('purse.reset();closeWindows();','highWater.report(iters,accepted);purse.reset();closeWindows();')
  sub(' propagateWindows();',' propagateWindows();highWater.mode=atoi(envs("MODE","0"));')
 else:
  code=code.replace('TEST','').replace('LOG','').replace('int mode=0;',f'static constexpr int mode={n};')
 sub('struct Filter{',code+'\nstruct Filter{')
 sub('   if(adapt&&iters&&(iters&8191)==0){','''   if(soft&&!(iters&4095))highWater.sample(s,win,frac,price,pressure,invT);
   if(adapt&&iters&&(iters&8191)==0){''')
 if live or n&1:sub('    int changes=0;\n    for(int i=0;i<N;i++){','    if(soft)target*=highWater.rate;\n    int changes=0;\n    for(int i=0;i<N;i++){')
 if live or n&2:
  sub('   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', '   double coin=min(highWater.room,carry>=0?carry:coins[rng.next()&4095]/invT);')
 if live or n&64:
  sub('   layers=frac<.44?12:12;','''   if(highWater.mode&64)limitR=.50*clamp(highWater.rate,.50,1.22);
   layers=frac<.44?12:12;''')
 if live or n&2048:sub('CH=0.059,fade=.058;', 'CH=0.059,fade=highWater.mode&2048?.091:.058;')
 if live or n&4096:sub('weightR=.82;limitR=.50;', 'weightR=.82;limitR=highWater.mode&4096?.34:.50;')
 assert z.count('{')==z.count('}')and 'TEST'not in z and 'LOG'not in code
 return z
if __name__=='__main__':
 for i in [None,1,2,3,65,1025,2049,6161]:
  z=modify(kagu(),i);print('highwater',i,len(z))
  if i is None and 'inspect'not in os.environ:
   p=b/'highwater.cpp'
   if p.exists():assert p.read_text()==z
   else:p.open('x').write(z)

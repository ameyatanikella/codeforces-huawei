from workshop import *
def make(z,m=None):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 core=(d/'zephyr.inc').read_text()
 if m is None:
  core=core.replace('TRACE','ll count=0,checks=0,live=0;double total=0.;')
  core=core.replace('MEASURE','count++;live+=scale>0.;total+=scale*invT;')
  core=core.replace('CHECK','''if(mode&16384){
   int a=0,b=max(1,N/4),c=3*N/4;
   for(int k=0;k<8;k++){
    if(k){
     a=r.range(N-2);b=a+1+r.range(N-1-a);c=b+r.range(N-b);
    }
    Move h;h.a=a;h.b=b;h.c=c;
    double val=relief.add(s,h);
    auto tmp=s.p;
    rotate(tmp.begin()+a,tmp.begin()+b,tmp.begin()+c+1);
    for(int i=1;i<N;i++)val+=double(relief.rebate[s.p[i-1]][s.p[i]])-relief.rebate[tmp[i-1]][tmp[i]];
    if(abs(val)>1.e-7)abort();
    ++checks;
   }
  }''')
  sub(' propagateWindows();',' propagateWindows();zephyr.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' fprintf(stderr,"zephyr %ld %ld %lld %lld %lld %.7f\\n",iters,accepted,zephyr.count,zephyr.live,zephyr.checks,zephyr.total);
 purse.reset();closeWindows();''')
 else:
  core=core.replace('int mode=0;',f'static constexpr int mode={m};')
  for h in ['TRACE','MEASURE','CHECK']:core=core.replace(h,'')
 sub('static void anneal(',core+'\nstatic void anneal(')
 sub('relief.init();double adjustAt=.12;', 'relief.init();zephyr.prepare();double adjustAt=.12;')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);zephyr.freeze();}')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft)zephyr.refresh(s,frac,iters,invT);''')
 return z
if __name__=='__main__':save('zephyr',safe(make(dunlin())))

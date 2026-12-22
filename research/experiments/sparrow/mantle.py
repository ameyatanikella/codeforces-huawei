from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 core=(d/'mantle.inc').read_text()
 if live:
  core=core.replace('DIAG','ll pairs=0,changed=0;double refund=0.;')
  core=core.replace('EVAL','''++pairs;changed+=val!=q[u][v];refund+=(val-q[u][v])/scale;
    if((mode&4096)&&(!isfinite(q[u][v])||q[u][v]<-1.e-8||q[u][v]>scale))abort();''')
  sub(' propagateWindows();',' propagateWindows();mantle.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto&ls=mantle;
 fprintf(stderr,"mantle %ld %ld %lld %lld %.7f\\n",iters,accepted,ls.pairs,ls.changed,ls.refund);
 purse.reset();closeWindows();''')
 else:
  core=core.replace('int mode=0;',f'static constexpr int mode={m};')
  core=core.replace('DIAG','').replace('EVAL','')
 sub('struct Relief{',core+'\nstruct Relief{')
 sub('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));
  mantle.alter(rebate,unit,frac);''')
 sub('     if(!(iters&4095))purse.sample(s);','     if(!(iters&4095)){purse.sample(s);mantle.observed(s);}')
 return z
if __name__=='__main__':save('mantle',safe(make(dunlin())))

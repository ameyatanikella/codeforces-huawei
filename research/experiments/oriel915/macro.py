from thin import *
def macro(z=None):
 z=z or lean()
 z=one(z,'static bool retried;',inc('macro')+'\nstatic bool retried;')
 z=one(z,' nextK=30;stepK=5;', ''' patterns.mode=atoi(envs("MODE","1"));patterns.minlen=atoi(envs("LEN","4"));
 patterns.start=atof(envs("FROM",".24"));patterns.limit=atoi(envs("GAP","1"));
 patterns.trials=atoi(envs("TRIAL","3"));patterns.store=atof(envs("STORE",".09"));patterns.stop=atof(envs("TO",".97"));
 int patternRate=atoi(envs("HZ","36"));double patternHeat=atof(envs("HEAT","1"));
 nextK=30;stepK=5;''')
 z=one(z,'   layers=frac<.44?', '''   patterns.recording=soft&&frac>=patterns.store;
   patterns.active=patterns.mode&&frac>=patterns.start&&frac<patterns.stop;
   layers=frac<.44?''')
 z=one(z,'    turn(s,w,h,p);return true;', '''    int from[3]={s.at(L-1),s.p[C-1],s.p[D-1]},to[3]={s.p[L],s.p[C],s.at(D)};
    turn(s,w,h,p);patterns.capture(s,depth,from,to);return true;''')
 z=one(z,'   if(!m.type){turn(s,win,m,diff);}', '''   if(!m.type){
    if(patterns.recording&&patterns.minlen<=3){
     int l=m.a,k=m.b,r=m.c;
     int a[3]={s.at(l-1),s.p[k-1],s.p[r]},b[3]={s.p[l],s.p[k],s.at(r+1)};
     turn(s,win,m,diff);patterns.capture(s,prevDepth+1,a,b);
    }else turn(s,win,m,diff);
   }''')
 z=one(z,'  extension=recovery/invT;', '''  extension=recovery/invT;
  if(soft&&patterns.active&&int((rng.s>>5)&1023)<patternRate){
   if(patterns.attempt(s,win,rng,patternHeat/invT,price,pressure)){
    ++accepted;tide.record(s);if(!win.total)offerBest(s);
   }
   continue;
  }''')
 z=one(z,'purse.reset();closeWindows();','''fprintf(stderr,"pattern %d %lld %lld %lld %lld %lld %lld %lld\\n",patterns.head,patterns.ask,patterns.proposed,patterns.eligible,patterns.replay,patterns.won,patterns.steps,patterns.exact);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':build('macro',trial(macro()))

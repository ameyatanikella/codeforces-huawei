from workshop import *
def make(z,m=None):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 core=(d/'sector.inc').read_text()
 if m is None:
  core=core.replace('TEST','ll clusters=0,links=0,related=0,reach=0;')
  core=core.replace('SNAP','''++clusters;
   if(mode&16384){
    if(na!=size)abort();
    for(int i=0;i<na;i++){
     int x=active[i];if(x>=N||x<0||joined[x]!=stamp)abort();
     for(int j=0;j<i;j++)if(active[j]==x)abort();
     reach+=abs(st-s.pos[x]);
     for(int j=0;j<min(5,PREFN[x]);j++){
      int y=PREF[x*24+j]&65535,h=s.at(s.pos[y]-1);
      if(h>=0&&x!=h)++links,related+=joined[h]==stamp;
     }
    }
   }''')
  sub(' propagateWindows();',' propagateWindows();sector.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' fprintf(stderr,"sector %ld %ld %lld %lld %lld %lld\\n",iters,accepted,sector.clusters,sector.links,sector.related,sector.reach);
 purse.reset();closeWindows();''')
 else:core=core.replace('int mode=0,stamp','static constexpr int mode='+str(m)+';int stamp').replace('TEST','').replace('SNAP','')
 sub('static void anneal(',core+'\nstatic void anneal(')
 sub('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0){activeP=4;updateCoalitions(s,rng);}
    if(soft&&!(iters&2047))sector.make(s,frac,iters);''')
 return z
if __name__=='__main__':save('sector',safe(make(dunlin())))

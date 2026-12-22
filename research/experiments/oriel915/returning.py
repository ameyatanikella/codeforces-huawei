from thin import *
def returning(z=None):
 z=z or lean()
 z=one(z,'static bool retried;',inc('return')+'\nstatic bool retried;')
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 returns.mode=atoi(envs("MODE","1"));returns.tenure=atoi(envs("TTL","24"));
 returns.from=atof(envs("FROM",".24"));returns.to=atof(envs("TO",".94"));
 returns.strength=atof(envs("DAMP","1"));''')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   returns.phase=min(4,int(frac*5));
   returns.active=frac>=returns.from&&frac<returns.to;
   returns.temp=1./invT;
   if(!(iters&8191))returns.sample(s);''')
 z=one(z,'    reply.write(reply.record(s,h,g));', '''    if(returns.block(s,h,depth,gain,0.))continue;
    reply.write(reply.record(s,h,g));''')
 z=one(z,'   if(!m.type){turn(s,win,m,diff);}', '''   if(!m.type){
    if(returns.block(s,m,prevDepth+1,d+coin-pressure*diff,coin))continue;
    turn(s,win,m,diff);
   }''')
 z=one(z,'purse.reset();closeWindows();','returns.end(BEST.p.empty()?s:BEST);purse.reset();closeWindows();')
 return z
if __name__=='__main__':build('returning',trial(returning()))

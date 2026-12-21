from thin import *
def replicas(z=None):
 z=z or lean()
 z=one(z,'static void anneal(',inc('replicas')+'\nstatic void anneal(')
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 replicas.mode=atoi(envs("MODE","1"));
 replicas.start=atof(envs("FROM",".46"));replicas.stop=atof(envs("TO",".96"));
 replicas.period=atoi(envs("TOTAL","5"));replicas.span=atoi(envs("DUTY","2"));
 replicas.ratio=atof(envs("MULT",".80"));replicas.tolerance=atof(envs("LOSS","14"));
 int quantum=8192*atoi(envs("STEPS","2"));''')
 z=one(z,'    invert(hist);','    replicas.flip();invert(hist);')
 z=one(z,'    adj=clamp(adj+step,-1.8,1.0);','    if(!replicas.second||(replicas.mode&4))adj=clamp(adj+step,-1.8,1.0);')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&(iters%quantum==0))replicas.manage(s,win,hist,rng,frac,price,pressure,invT);
   if(soft&&replicas.second)invT/=replicas.ratio;''')
 z=one(z,'purse.reset();closeWindows();','''fprintf(stderr,"replicas %d %d %d %d\\n",replicas.passes,replicas.hops,replicas.exchanges,replicas.copies);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':build('replicas',trial(replicas()))

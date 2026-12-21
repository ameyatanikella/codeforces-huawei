from thin import *
def front(z=None):
 z=z or lean()
 z=one(z,'static int oldP=2,',inc('front')+'\nstatic int oldP=2,')
 z=one(z,' int id=0,x=s.pos[u],',' if(front.active)u=front.pick(s,u,(r>>12)&65535);\n int id=0,x=s.pos[u],')
 z=one(z,' int i=s.pos[u]+1,e=tableQ', ' if(front.active)u=front.pick(s,u,(a>>12)&65535);\n int i=s.pos[u]+1,e=tableQ')
 z=one(z,'    if(L==m.a&&D-1==m.c','    if(front.locked&&(L<front.l||D>front.r))continue;\n    if(L==m.a&&D-1==m.c')
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 front.mode=atoi(envs("MODE","1"));
 front.next=atof(envs("FROM",".54"));front.period=atof(envs("SPAN",".016"));
 front.duty=atof(envs("PORT",".52"));front.len=atoi(envs("LEN","117"));
 front.heat=atof(envs("HEAT","1.39"));front.cold=atof(envs("COLD",".74"));
 front.bias=atof(envs("BIAS",".63"));double stopPulse=atof(envs("TO",".963"));''')
 z=one(z,'   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){','''   if(front.active)front.visit(s,win,frac>=front.end||frac>=stopPulse||frac>=reflect&&frac<.956&&!(iters&16383));
   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){''')
 z=one(z,'     s=BEST;\n     if(soft)','     front.active=front.locked=false;s=BEST;\n     if(soft)')
 z=one(z,'    double step=clamp(-lambda','    double step=clamp(-lambda')
 z=one(z,'    adj=clamp(adj+step,-1.8,1.0);','    if(!front.active||(front.mode&32))adj=clamp(adj+step,-1.8,1.0);')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&front.mode&&!front.active&&frac>=front.next&&frac<stopPulse){
    front.begin(s,win,rng,frac,price,pressure);
   }
   if(front.active)invT/=front.factor(frac);''')
 z=one(z,'  double d=deltaF(s,m,1,price);','  if(front.locked&&(m.a<front.l||m.c>=front.r))continue;\n  double d=deltaF(s,m,1,price);')
 z=one(z,'purse.reset();closeWindows();','''fprintf(stderr,"front %d %d %d\\n",front.starts,front.updates,front.restores);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':build('front',trial(front()))

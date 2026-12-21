from build import *
def ablate():
 z=one(read('kagu'),'static int N;','static int N;static int modeA;')
 z=one(z,' N=(int)readInt();',' N=(int)readInt();modeA=atoi(envs("MODE","0"));')
 z=one(z,' if(N>1)seeds.push_back({\n  "sidney"', ' bool light=(modeA&1)&&N>60&&validOrder(edf)&&fullCost(edf)<=B;\n if(!light&&N>1)seeds.push_back({\n  "sidney"')
 z=z.replace('if(N>1&&N<=600)','if(!light&&N>1&&N<=600)').replace('if(N>10)jointSeeds','if(!light&&N>10)jointSeeds')
 z=one(z,'if(soft&&frac>=archStart','if(!(modeA&2)&&soft&&frac>=archStart')
 z=one(z,'if(soft&&dual.mode','if(!(modeA&2)&&soft&&dual.mode')
 z=one(z,'if(shortlist&&iters%GRate','if(!(modeA&2)&&shortlist&&iters%GRate')
 z=one(z,'}else if(shortlist && (rng.s>>60)','}else if(!(modeA&4)&&shortlist && (rng.s>>60)')
 z=one(z,'   if(soft&&frac>=reflect','   if(soft&&frac>=reflect')
 z=one(z,' double nextMerge=.625;', ' double nextMerge=modeA&8?2.:.625;')
 z=one(z,'double reflect=.385;', 'double reflect=(modeA&16)?.55:.385;')
 z=one(z,'reflect+=.25;','reflect+=(modeA&16)?1.:.25;')
 z=one(z,'if(net.n)net.solve(cur,min(TL*.945','if(!(modeA&8)&&net.n)net.solve(cur,min(TL*.945')
 z=one(z,'if(net.n&&BEST_F>preBF','if(!(modeA&8)&&net.n&&BEST_F>preBF')
 z=one(z,'   anneal(cur,rng,TL*','''   if(modeA&32)cutoff=.966;
   if(modeA&64)cutoff=.68;
   if(modeA&128)cutoff=mobility>.25*N*N&&M<2*N?.97:.90;
   if(modeA&256)net.size=1024;
   double before=elapsed();
   anneal(cur,rng,TL*''')
 z=one(z,'purse.reset();closeWindows();','''fprintf(stderr,"a %.4f %ld %ld %.10f ",start,iters,accepted,BEST_F);
 purse.reset();closeWindows();''')
 z=one(z,'   double before=elapsed();','')
 z=one(z,' string buf;',' fprintf(stderr,"f %.10f\\n",BEST_F);string buf;')
 z=one(z,' const double factor=1.82,',' const double factor=(modeA&512)?2.42:(modeA&1024)?1.38:1.82,')
 return z
if __name__=='__main__':build('ab',ablate())

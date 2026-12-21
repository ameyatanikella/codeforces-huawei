from build import *
def relaxed(z):
 z=z.replace('j=0;\n ll dC=0;','j=0,dBad=0;\n ll dC=0;')
 z=z.replace('static bool retried;', (d/'relax.inc').read_text()+'\nstatic bool retried;')
 i=z.index('static bool chainStep(');j=z.index('// Track connections',i)
 c=z[i:j]
 c=c.replace('turn(s,w,m,v);room-=v*pressure;', 'turn(s,w,m,v);room-=v*pressure;relaxD.bad+=m.dBad;')
 c=c.replace('   double val=room+deltaF(s,h,1,price);', '''   int dBad=h.dBad=relaxD.change(s,h);
   if(dBad==10000)continue;
   double val=room+deltaF(s,h,1,price)-relaxD.fee*dBad;''')
 c=c.replace('    if(!precedenceBlock(s,h))continue;', '    relaxD.bad+=h.dBad;')
 c=c.replace('||!precedenceBlock(s,h))continue;', ')continue;')
 c=c.replace(' turn(s,w,inv,-v);return false;', ' turn(s,w,inv,-v);relaxD.bad-=m.dBad;return false;')
 z=z[:i]+c+z[j:]
 i=z.index('static void anneal');j=z.index('// A beam',i)
 c=z[i:j]
 c=c.replace(' if(heat>.5&&N>=50)', ' relaxD.mode=atoi(envs("MODE","0"));\n if(heat>.5&&N>=50)')
 c=c.replace('  if(!win.total)return;', '  if(!win.total&&!relaxD.bad)return;')
 c=c.replace('win.total=0;', 'win.total=0;relaxD.bad=0;')
 c=c.replace('if(soft&&frac>=archStart', 'if(soft&&!relaxD.bad&&frac>=archStart').replace('if(soft&&dual.mode','if(soft&&!relaxD.bad&&dual.mode')
 c=c.replace('if(!win.total)offerBest(s);','if(!win.total&&!relaxD.bad)offerBest(s);')
 c=c.replace('if(!win.total&&(d>0', 'if(!win.total&&!relaxD.bad&&(d>0')
 c=c.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&arcs)relaxD.adjust(frac,scale,1./invT);
   if((relaxD.mode&256)&&!(iters&16383)&&relaxD.bad!=relaxD.violation(s))abort();''')
 c=c.replace('  if(shortlist&&iters%GRate==0){','''  bool fix=soft&&relaxD.bad&&!(relaxD.mode&2)&&!(iters&((relaxD.mode&16)?7:63));
  if(fix){if(!relaxD.target(s,m,rng))abort();}
  else if(shortlist&&iters%GRate==0){''')
 c=c.replace('   int old=win.before(m);', '''   if(m.type&&relaxD.bad)continue;
   if(!m.type&&(relaxD.cap||relaxD.bad)){
    if(d<-3.5*scal&&!relaxD.bad)continue;
    m.dBad=relaxD.change(s,m);
    if(m.dBad<10000)d-=m.dBad*relaxD.fee;
   }
   int old=win.before(m);''')
 c=c.replace('d+grant>bump&&precedenceBlock(s,m)', 'd+grant>bump&&m.dBad!=10000&&(relaxD.cap||relaxD.bad||precedenceBlock(s,m))')
 c=c.replace('precedenceSwap(s,m):precedenceBlock(s,m)', 'precedenceSwap(s,m):((relaxD.cap||relaxD.bad)?m.dBad!=10000:precedenceBlock(s,m))')
 c=c.replace('if(!m.type&&int(rng.s>>50&15)<liftR', 'if(!m.type&&!relaxD.bad&&int(rng.s>>50&15)<liftR')
 c=c.replace('if(!m.type)turn(s,win,m,diff);','if(!m.type){relaxD.bad+=m.dBad;turn(s,win,m,diff);}')
 return z[:i]+c+z[j:]
if __name__=='__main__':(b/'relax.cpp').write_text(relaxed(s))

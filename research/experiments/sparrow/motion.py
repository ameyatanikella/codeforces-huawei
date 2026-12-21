from rook import *
def measure(z):
 z=z.replace('static int oldP=2,', (d/'motion.inc').read_text()+'\nstatic int oldP=2,')
 z=z.replace(' uint64_t r=rng.next();\n int u=int((uint64_t(uint32_t(r))*N)>>32);',' mt.arm=5;uint64_t r=rng.next();\n int u=int((uint64_t(uint32_t(r))*N)>>32);')
 z=z.replace('  id=((r>>56)*recent.count)>>8;', '  mt.arm=6;id=((r>>56)*recent.count)>>8;')
 z=z.replace(' uint64_t a=r.next(),b=r.next();\n int u=int(', ' mt.arm=3;uint64_t a=r.next(),b=r.next();\n int u=int(')
 z=z.replace('  v=recent.next[u][(a>>56)*recent.count>>8];', '  mt.arm=4;v=recent.next[u][(a>>56)*recent.count>>8];')
 z=z.replace('  if((iters&255)==0){\n   double t=elapsed();', '''  if(!(iters&255)){
   mt.test(s,iters,false);
   double t=elapsed();''')
 z=z.replace('    mirror(s,win,shortlist);','    mt.test(s,iters,true);mirror(s,win,shortlist);')
 z=z.replace('  extension=recovery/invT;', '''  if(!(iters&255)){mt.sync(s,win.total);mt.stage=min(3,int(fraction*4));}
  Motion::Run measure(iters);extension=recovery/invT;''')
 z=z.replace('   if(!heatBath(s,rng,m', '   mt.arm=1;if(!heatBath(s,rng,m')
 z=z.replace('   if(!((rng.s&7)?braid','   mt.arm=2;if(!((rng.s&7)?braid')
 z=z.replace('  double d=deltaF(s,m,1,price);\n  if(soft)', '  ++mt.cur().propose;double d=deltaF(s,m,1,price);\n  if(soft)')
 z=z.replace('     prevDepth=fraction>=origin?', '     ++mt.cur().launch;prevDepth=fraction>=origin?')
 z=z.replace('      ++accepted;if(!win.total)', '      ++mt.cur().finish;mt.moved(s,win.total,mt.arm,pressure);++accepted;if(!win.total)')
 z=z.replace('     accepted++;if(!win.total)', '     mt.moved(s,win.total,7,pressure);accepted++;if(!win.total)')
 z=z.replace('  accepted++;\n  if(!win.total', '  mt.moved(s,win.total,mt.arm,pressure);accepted++;\n  if(!win.total')
 z=z.replace(' closeWindows();\n offerBest(s);', ' closeWindows();\n offerBest(s);mt.finish(BEST);')
 return z
if __name__=='__main__':(b/'motion.cpp').write_text(measure(rook()))

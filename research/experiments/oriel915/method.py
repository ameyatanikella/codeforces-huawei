from thin import *
def observe(z=None):
 z=z or lean()
 z=one(z,'static inline bool quick(',inc('method')+'\nstatic inline bool quick(')
 z=one(z,' int id=0,x=s.pos[u],e=', ''' reach.start(1);reach.describe(r,int((r>>47)&7)<oldP&&recent.count>=4,int((r>>43)&7)<coalP);
 int id=0,x=s.pos[u],e=''')
 z=one(z,' int i=s.pos[u]+1,e=tableQ', ''' reach.start(2);reach.describe(a,int(a>>46&7)<oldP&&recent.count>=4,int(a>>43&7)<coalP);
 int i=s.pos[u]+1,e=tableQ''')
 z=one(z,' for(;;iters++){',' reach.state=&s;reach.init(s);\n for(;;iters++){')
 z=one(z,'  extension=recovery/invT;', '''  if(!(iters&8191))reach.sample(s);
  reach.phase=min(3,int(fraction*4));
  Attribution::Tick attribution(reach,iters);
  extension=recovery/invT;''')
 z=one(z,'  double d=deltaF(s,m,1,price);\n  if(soft)', '  reach.bins[reach.which()].ok++;double d=deltaF(s,m,1,price);\n  if(soft)')
 z=one(z,'     if(chainStep(s,win,m,', '     reach.bins[reach.which()].called++;if(chainStep(s,win,m,')
 z=one(z,'      tide.record(s);++accepted;', '      reach.success=2;tide.record(s);++accepted;')
 z=one(z,'     accepted++;if(!win.total)offerBest(s);','     reach.success=3;accepted++;if(!win.total)offerBest(s);')
 z=one(z,'  accepted++;\n  if(!win.total','  reach.success=1;accepted++;\n  if(!win.total')
 z=one(z,'purse.reset();closeWindows();','reach.end(BEST.p.empty()?s:BEST);purse.reset();closeWindows();')
 return z
if __name__=='__main__':build('method',trial(observe()))

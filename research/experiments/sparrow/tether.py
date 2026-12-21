from aim import *
def tether(z):
 z=z.replace('static bool retried;', (d/'tether.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' tether.init();RNG track(rng.s^0xe7acd07ec9bb5a95ULL);\n const double curve=0.11,')
 z=z.replace('mirror(s,win,shortlist);','mirror(s,win,shortlist);tether.clear();')
 z=z.replace('   if(soft&&frac>=adjustAt){','   if(soft)tether.collect(s,track,iters,frac,price,invT);\n   if(soft&&frac>=adjustAt){')
 z=z.replace('  if(shortlist&&iters%GRate==0){','''  tether.from=false;
  if(soft&&!(tether.mode&16777216)&&!(iters&(tether.frequency-1))&&tether.propose(s,track,m)){
  }else if(shortlist&&iters%GRate==0){''')
 z=z.replace('Chronicle::Trio options[64];','Chronicle::Trio options[96];')
 z=z.replace('  tc=reply.entries(s,g,options,tc);','  tc=reply.entries(s,g,options,tc);int pre=tc;tc=tether.list(s,g,options,tc);')
 z=z.replace('    if(L==m.a&&D-1==m.c','    tether.expanded+=t< -pre;\n    if(L==m.a&&D-1==m.c')
 z=z.replace('    reply.write(reply.record(s,h,g));','    tether.closed+=t< -pre;reply.write(reply.record(s,h,g));')
 z=z.replace('tide.record(s);','tether.cheapwins+=tether.from;tide.record(s);')
 z=z.replace('purse.reset();closeWindows();','tether.show(iters,accepted);purse.reset();closeWindows();')
 for x in ['list','collect','clear','expanded','closed','show','init','propose','cheapwins']:assert 'tether.'+x in z,x
 return z
if __name__=='__main__':
 (b/'tether.cpp').write_text(tether(direct(linnet(),31)))

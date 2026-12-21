from loon import *
def wake(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 sub('static inline bool quick(',(d/'wake.inc').read_text()+'\nstatic inline bool quick(')
 sub('  id=((r>>56)*recent.count)>>8;', '''  int alt=wake.pick(u,s.at(x+1),r,false);
  if(alt>=0){id=-1;v=alt;}else{
  id=((r>>56)*recent.count)>>8;''')
 sub('  e=v;\n }\n int y=s.pos[v];','  }\n  e=v;\n }\n int y=s.pos[v];')
 sub('if(!(e>>16)&&oldP>int(r>>47&7)', 'if(id>=0&&!(e>>16)&&oldP>int(r>>47&7)')
 sub('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  v=wake.pick(u,s.at(i),a,true);
  if(v<0)v=recent.next[u][(a>>56)*recent.count>>8];
  if(v<0)return false;''')
 sub(' const double curve=0.11,',' wake.init();\n const double curve=0.11,')
 sub('   if(soft&&frac>=reflect','   if(soft)wake.observe(s,iters,win.total,price,pressure,frac);\n   if(soft&&frac>=reflect')
 sub('  extension=recovery/invT;', '  wake.u0=-1;extension=recovery/invT;')
 sub('      tide.record(s);++accepted;', '      wake.record(s);tide.record(s);++accepted;')
 sub('     accepted++;if(!win.total)', '     wake.record(s);accepted++;if(!win.total)')
 sub('  accepted++;\n  if(!win.total','  wake.record(s);accepted++;\n  if(!win.total')
 sub('purse.reset();closeWindows();','wake.report(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'wake.cpp').write_text(wake(loon()))

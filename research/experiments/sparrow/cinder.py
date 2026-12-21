from aim import *
def cinder(z,patch=False):
 code=(d/'cinder.inc').read_text()
 z=z.replace('static inline bool quick(',code+'\nstatic inline bool quick(')
 z=z.replace(' const double curve=0.11,',' cinder.init();\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=adjustAt){', '   if(soft)cinder.update(s,iters,frac);\n   if(soft&&frac>=adjustAt){')
 if patch:
  z=z.replace('static bool retried;', (d/'kiln.inc').read_text()+'\nstatic bool retried;')
  z=z.replace('Chronicle::Trio options[64];','Chronicle::Trio options[96];')
  z=z.replace('  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  int pre=tc;
  tc=kiln(s,g,options,tc,depth);
  if(cinder.mode&16777216)trials=max(10,trials-(tc-pre));''')
  z=z.replace('   if(L==m.a&&D-1==m.c','   cinder.scored+=t< -pre;\n    if(L==m.a&&D-1==m.c')
  z=z.replace('    reply.write(reply.record(s,h,g));','    cinder.chosen+=t< -pre;reply.write(reply.record(s,h,g));')
  for q in ('int kiln(', 'tc=kiln(', 'cinder.chosen','cinder.scored'):assert q in z,q
 else:
  z=z.replace(' int v=e&65535;\n if(int((r>>47)', ' e=cinder.mix(s,u,e,r,true);int v=e&65535;\n if(int((r>>47)')
  z=z.replace(' int ref=-1;\n if(int(a>>46',' e=cinder.mix(s,u,e,a,false);v=e&65535;int ref=-1;\n if(int(a>>46')
  z=z.replace('  id=((r>>56)*recent.count)>>8;', '  cinder.phase=false;id=((r>>56)*recent.count)>>8;')
  z=z.replace('  int id=(a>>56)*recent.count>>8;', '  cinder.phase=false;int id=(a>>56)*recent.count>>8;')
  z=z.replace('  Move m;\n  double carry=-1;', '  Move m;\n  cinder.phase=false;double carry=-1;')
  z=z.replace('  double d=deltaF(s,m,1,price);\n  if(soft){','  cinder.sent+=cinder.phase;double d=deltaF(s,m,1,price);\n  if(soft){')
  z=z.replace('tide.record(s);++accepted;','cinder.wins+=cinder.phase;tide.record(s);++accepted;')
  z=z.replace('   tide.record(s);\n','   cinder.kept+=cinder.phase;tide.record(s);\n')
  assert z.count('cinder.mix')==2 and z.count('cinder.phase=false')==3
  for q in ('cinder.sent','cinder.wins','cinder.kept'):assert q in z,q
 z=z.replace('purse.reset();closeWindows();','cinder.show(iters,accepted);purse.reset();closeWindows();')
 for q in ('cinder.update','cinder.show','cinder.init'):assert q in z
 return z
if __name__=='__main__':
 for name,patch in [('cinder',False),('kiln',True)]:
  z=cinder(direct(linnet(),7),patch)
  (b/(name+'.cpp')).write_text(z)

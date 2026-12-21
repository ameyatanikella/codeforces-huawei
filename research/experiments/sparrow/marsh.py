from vireo import *
def marsh(z):
 def sub(a,p,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a))
  z=z.replace(a,p)
 sub('struct Relief{',(d/'marsh.inc').read_text()+'\nstruct Relief{')
 sub(' turn(s,w,m,v);room-=v*pressure;', ''' if(depth==prevDepth&&marsh.live)marsh.align(s,tide.at);
 turn(s,w,m,v);room-=v*pressure;''')
 sub('tide.avoid(s,h,gain)||!precedenceBlock(s,h)', 'tide.avoid(s,h,gain)||!precedenceBlock(s,h)||marsh.forbid(s,h,depth,gain,tide.at)')
 sub('   if(!m.type){turn(s,win,m,diff);}', '''   if(marsh.forbid(s,m,-1,d+coin-pressure*diff,tide.at))continue;
   if(!m.type){turn(s,win,m,diff);}''')
 sub('tide.record(s);','tide.record(s);marsh.record(s,tide.at);',2)
 sub(' const double curve=0.11,', ' marsh.start();\n const double curve=0.11,')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   marsh.phase(frac,1./invT);''')
 sub('purse.reset();closeWindows();','marsh.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'marsh.cpp').write_text(marsh(vireo()))

from rook import *
def tide(z):
 z=z.replace('static bool retried;', (d/'tide.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' if(heat>.5&&N>=50)edgePrices', ' tide.start(atoi(envs("MODE","3")));\n if(heat>.5&&N>=50)edgePrices')
 z=z.replace('  extension=recovery/invT;', '  if(!(iters&255))tide.prepare(1./invT,fraction);\n  extension=recovery/invT;')
 z=z.replace(' turn(s,w,m,v);room-=v*pressure;', ' Tide::Cut entry(s,m);turn(s,w,m,v);room-=v*pressure;')
 z=z.replace('    if(!precedenceBlock(s,h))continue;\n    turn(s,w,h,p);return true;', '''    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;
    Tide::Cut end(s,h);
    turn(s,w,h,p);tide.commit(s,end);tide.commit(s,entry);return true;''')
 z=z.replace('pressure,depth-1))return true;', 'pressure,depth-1)){tide.commit(s,entry);return true;}')
 z=z.replace('      ++accepted;if(!win.total)', '      tide.record(s);++accepted;if(!win.total)')
 z=z.replace('   if(!(m.type==2?fourPrec', '''   if(tide.avoid(s,m,d+coin-pressure*diff))continue;
   if(!(m.type==2?fourPrec''')
 z=z.replace('   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}', '''   if(!m.type){Tide::Cut change(s,m);turn(s,win,m,diff);tide.commit(s,change);}
   else{applyMove(s,m);win.update(s,m,diff);}
   tide.record(s);''')
 return z
if __name__=='__main__':(b/'tide.cpp').write_text(tide(rook()))

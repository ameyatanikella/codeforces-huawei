from aim import *
def zone(z):
 z=z.replace('static inline bool quick(', (d/'zone.inc').read_text()+'\nstatic inline bool quick(')
 z=z.replace(' const double curve=0.11,',' zone.reset();\n const double curve=0.11,')
 z=z.replace(' int y=s.pos[v];\n if(y==x||y==x+1)return false;', ' int y=s.pos[v];\n if(y==x||y==x+1)return false;\n zone.select(u,s.at(y-1));')
 z=z.replace(' int x=i==N?N:s.p[i],y=!j?N:s.p[j-1];',' int x=i==N?N:s.p[i],y=!j?N:s.p[j-1];\n zone.select(u,y==N?-1:y);')
 z=z.replace(' double th=1/invT,best=0;', ' double th=zone.mult/invT,best=0;')
 z=z.replace('purse.reset();mirror(s,win,shortlist);','zone.reset();purse.reset();mirror(s,win,shortlist);')
 z=z.replace('    if((iters&8191)==0)updateCoalitions(s,rng);', '    if((iters&8191)==0){updateCoalitions(s,rng);zone.look(s,frac);}')
 z=z.replace('  extension=recovery/invT;', '  zone.mult=1;extension=recovery/invT;')
 z=z.replace('   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;','   double coin=carry>=0?carry:coins[rng.next()&4095]*zone.mult/invT;\n   extension*=zone.mult;')
 z=z.replace('      tide.record(s);++accepted;', '      zone.accept();tide.record(s);++accepted;')
 z=z.replace('  accepted++;\n  if(!win.total','  zone.accept();accepted++;\n  if(!win.total')
 z=z.replace('purse.reset();closeWindows();','zone.show(iters,accepted);purse.reset();closeWindows();')
 assert z.count('zone.select')==2 and z.count('zone.reset')==2 and 'zone.look' in z and 'extension*=zone' in z
 return z
if __name__=='__main__':(b/'zone.cpp').write_text(zone(direct(linnet(),7)))

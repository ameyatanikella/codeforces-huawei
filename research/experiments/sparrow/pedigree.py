from boundary import *
def pedigree(z):
 z=z.replace('static inline bool quick(', (d/'pedigree.inc').read_text()+'\nstatic inline bool quick(')
 for bit,t in [('int((r>>47)&7)<oldP&&recent.count>=4',1),('int(a>>46&7)<oldP&&recent.count>=4',3)]:
  needle=' if('+bit+'){'
  assert needle in z
  z=z.replace(needle,' pedigree.trial('+str(t)+'+int('+bit+'));\n'+needle,1)
 z=z.replace('  if(soft&&frac>=archStart','  if(soft&&frac>=archStart')
 z=z.replace('    turn(s,w,h,p);return true;', '    pedigree.depth=prevDepth-depth;turn(s,w,h,p);return true;')
 a=z.index('static void anneal');e=z.index('// A beam over',a);q=z[a:e]
 q=q.replace(' for(;;iters++){',' pedigree.start(s);\n for(;;iters++){')
 q=q.replace('fraction=frac;','fraction=frac;pedigree.phase=min(4,int(5*frac));')
 q=q.replace('accepted+=arch(s,win,rng,invT,price,pressure);','{pedigree.trial(7);if(arch(s,win,rng,invT,price,pressure)){++accepted;pedigree.note(s,7);}}')
 q=q.replace('&&dual.drive(s,win,pivotRng,invT,price,pressure))++accepted;', '){pedigree.trial(8);if(dual.drive(s,win,pivotRng,invT,price,pressure)){++accepted;pedigree.note(s,8);}}')
 q=q.replace('     s=BEST;','     s=BEST;pedigree.note(s,33);')
 q=q.replace('    if(u>=1.0)closeWindows();','    if(u>=1.0){closeWindows();pedigree.note(s,34);}')
 q=q.replace('   if(!heatBath(', '   pedigree.trial(5);\n   if(!heatBath(')
 q=q.replace('  }else if(!propose(s,rng,m,shortlist))continue;','  }else {pedigree.trial(6);if(!propose(s,rng,m,shortlist))continue;}\n  pedigree.row[pedigree.phase][pedigree.type].offered++;')
 q=q.replace('     prevDepth=fraction>=origin?layers:0;','     prevDepth=fraction>=origin?layers:0;\n     pedigree.row[pedigree.phase][pedigree.type].entered++;')
 q=q.replace('      tide.record(s);++accepted;', '      pedigree.repair(s);tide.record(s);++accepted;')
 q=q.replace('     accepted++;if(!win.total)', '     pedigree.note(s,35);accepted++;if(!win.total)')
 q=q.replace('  accepted++;\n  if(!win.total', '  pedigree.regular(s);accepted++;\n  if(!win.total')
 q=q.replace(' purse.reset();closeWindows();',' purse.reset();closeWindows();pedigree.note(s,34);')
 z=z[:a]+q+z[e:]
 z=z.replace(' const vector<int>&out=', ' pedigree.show(BEST);\n const vector<int>&out=')
 assert q.count('pedigree.trial')==4 and 'pedigree.note(s,8)' in q and 'pedigree.repair' in q and 'pedigree.regular' in q
 return z
if __name__=='__main__':(b/'pedigree.cpp').write_text(pedigree(seal(peregrine())))

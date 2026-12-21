from falcon import *
def spool(z):
 mark='static inline bool quick('
 z=z.replace(mark,'static inline bool rewindMove(const State&,Move&,uint64_t,int,int,bool);\n'+mark)
 z=z.replace('} chronicle;', '} chronicle;\n'+(d/'spool.inc').read_text())
 h=z.index(mark)
 z=z[:h]+z[h:].replace(' if(y==x||y==x+1)return false;',' if(y==x||y==x+1)return false;\n if(rewindMove(s,m,r,x+1,y,!(e>>16)))return true;')
 z=z.replace(' const double curve=0.11,',' spool.init();\n const double curve=0.11,')
 z=z.replace('fraction=frac;', 'fraction=frac;spool.phase=frac;')
 z=z.replace('  Move m;\n  double carry=-1;', '  spool.active=false;Move m;\n  double carry=-1;')
 z=z.replace('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){\n      if(spool.active)++spool.paid;')
 z=z.replace('  accepted++;\n  if(!win.total', '  accepted++;if(spool.active)++spool.chosen;\n  if(!win.total')
 z=z.replace('purse.reset();closeWindows();','spool.show(iters,accepted);purse.reset();closeWindows();')
 for k in ['rewindMove(s,m,r','spool.init','spool.phase','spool.active=false','spool.paid','spool.chosen','spool.show']:assert z.count(k)==1,k
 return z
if __name__=='__main__':(b/'spool.cpp').write_text(spool(falcon()))

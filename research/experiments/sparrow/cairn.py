from goshawk import *
def cairn(z):
 z=z.replace('static bool retried;', (d/'cairn.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' cairn.init();\n const double curve=0.11,')
 z=z.replace(' int g=-1;double low=1e5;', ' int g=-1;double low=1e5;')
 a=z.index('static bool chainStep(');e=z.index('// Track connections',a)
 c=z[a:e]
 c=c.replace('  int n=min(invK,nr[v]);','''  int n=min(invK,nr[v]);
  double upper=room-.32*scal,rawPeak=upper;
  auto teach=[&](bool won){cairn.learn(u,v,-low,room,rawPeak,upper,depth,won);};''')
 c=c.replace('    turn(s,w,h,p);return true;','''    cairn.last=gain;teach(true);
    turn(s,w,h,p);return true;''')
 c=c.replace('    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});','''    double l0=weak(xi,yj),l1=weak(xj,yk),l2=weak(xk,yi);
    double opt=max({l0,l1,l2});
    int xx=opt==l0?xi:opt==l1?xj:xk,yy=opt==l0?yj:opt==l1?yk:yi;
    if(xx!=N&&yy!=N)opt=cairn.adjust(opt,xx,yy,depth);
    double no= gain;''')
 c=c.replace('    // Pass the uncredited score down.', '''    rawPeak=max(rawPeak,no);upper=max(upper,gain);
    // Pass the uncredited score down.''')
 c=c.replace('depth-1)){return true;}', 'depth-1)){cairn.last=room+cairn.discount*(cairn.last-room);teach(true);return true;}')
 c=c.replace('\n }\n Move inv;inv.a=m.a;', '\n  teach(false);\n }\n Move inv;inv.a=m.a;')
 assert c.count('teach(true)')==3 and c.count('teach(false)')==1 and 'opt=cairn.adjust' in c
 z=z[:a]+c+z[e:]
 z=z.replace(' purse.reset();closeWindows();',' cairn.show();purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'cairn.cpp').write_text(cairn(goshawk()))

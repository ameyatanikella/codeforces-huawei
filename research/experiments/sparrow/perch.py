from goshawk import *
def perch(z):
 z=z.replace('static int oldP=2,',(d/'perch.inc').read_text()+'\nstatic int oldP=2,')
 z=z.replace(' const double curve=0.11,',' perch.init();\n const double curve=0.11,')
 z=z.replace('    reflect+=.25;', '    reflect+=.25;perch.flip();')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;perch.start(iters,frac);')
 z=z.replace('  extension=recovery/invT;', '  perch.clear();extension=recovery/invT;')
 z=z.replace('  e=v;\n }\n int y=s.pos[v];','''  e=v;
 }else{e=perch.select(s,u,e,r);v=e&65535;}
 int y=s.pos[v];''')
 z=z.replace(' if(y==x||y==x+1)return false;\n bool left=x<y;', ' if(y==x||y==x+1)return false;\n perch.begin(s,u,v);bool left=x<y;')
 z=z.replace('  e=v;\n }\n int j=s.pos[v];if(i==j||i-1==j)return false;', '''  e=v;
 }else{e=perch.select(s,u,e,a);v=e&65535;}
 int j=s.pos[v];if(i==j||i-1==j)return false;
 perch.begin(s,u,v);''')
 z=z.replace('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     auto c0=s.cost;double g0=s.G,e0=s.E,r0=s.invQG;int p0=win.total;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      perch.reward(s,m,(s.G-g0)*r0-.002*(s.E-e0)-price*(s.cost-c0)*INV_B-pressure*(win.total-p0),scal);''')
 z=z.replace('   tide.record(s);\n  }\n  else{','   perch.reward(s,m,d-pressure*diff,scal);tide.record(s);\n  }\n  else{')
 z=z.replace(' purse.reset();closeWindows();',' perch.show();purse.reset();closeWindows();')
 assert z.count('perch.select')==2 and z.count('perch.begin')==2 and z.count('perch.reward')==2 and 'perch.start' in z
 return z
if __name__=='__main__':(b/'perch.cpp').write_text(perch(goshawk()))

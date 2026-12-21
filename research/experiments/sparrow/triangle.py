from boundary import *
def triangle(z):
 z=z.replace('static bool retried;', (d/'triangle.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11',' triangle.init();\n const double curve=0.11')
 z=z.replace('Chronicle::Trio options[32];int tc=chronicle.moves(s,g,options,scene);','''Chronicle::Trio options[128];int base=chronicle.moves(s,g,options,scene);
  int tc=triangle.list(s,g,options,base,depth);
  if(triangle.mode&524288)trials=max(10,trials-(tc-base));
  bool alt=false;''')
 z=z.replace('    if(L==m.a&&D-1==m.c','    triangle.scored+=t< -base;\n    if(L==m.a&&D-1==m.c')
 z=z.replace('    turn(s,w,h,p);return true;', '    triangle.accepted+=t< -base;turn(s,w,h,p);return true;')
 z=z.replace('best=gain;more=h;remain=val;','best=gain;more=h;alt=t< -base;remain=val;')
 z=z.replace('   if(chainStep(s,w,more,remain,price,pressure,depth-1)){return true;}', '''   triangle.descend+=alt;
   if(chainStep(s,w,more,remain,price,pressure,depth-1)){triangle.kept+=alt;return true;}''')
 z=z.replace(' const vector<int>&out=', ' triangle.show();\n const vector<int>&out=')
 for x in ['triangle.show','triangle.accepted','triangle.kept','triangle.init','triangle.scored','triangle.list']:assert x in z,x
 return z
if __name__=='__main__':(b/'triangle.cpp').write_text(triangle(seal(goshawk())))

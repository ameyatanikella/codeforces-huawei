from swift import *
def relief(z):
 z=z.replace('static bool retried;', (d/'relief.inc').read_text()+'\nstatic bool retried;')
 z=z.replace('const double curve=0.11','relief.init();double adjustAt=.12;\n const double curve=0.11')
 z=z.replace('    reflect+=.25;','    reflect+=.25;adjustAt=frac;')
 z=z.replace('   if(soft&&frac>=archStart','''   if(soft&&frac>=adjustAt){
    adjustAt=frac+.052;
    if(frac>=(relief.mode&256?.52:.12)&&frac<.959)relief.update(s,frac);
    else relief.strength=0.;
   }
   if(soft&&frac>=archStart''')
 z=z.replace('  double d=deltaF(s,m,1,price);\n  if(soft){','''  double d=deltaF(s,m,1,price);
  if(soft){
   d+=relief.add(s,m);''')
 z=z.replace('   int d=w.before(h);\n   if(rem+pressure*d<=bound)continue;', '''   int d=w.before(h);
   double bonus=0;
   if(relief.strength){
    if(rem+pressure*d+.72*scal<=bound)continue;
    rem+=bonus=relief.local(xi,xj,xk,yi,yj,yk);
   }
   if(rem+pressure*d<=bound)continue;''')
 z=z.replace('double val=room+deltaF(s,h,1,price);','double val=room+deltaF(s,h,1,price)+bonus;')
 z=z.replace('     if(chainStep(s,win,m,d+coin,','     if(chainStep(s,win,m,d+coin,')
 assert z.count('bonus=relief') and z.count('d+=relief.add')
 return z
if __name__=='__main__':(b/'relief.cpp').write_text(relief(swift(rook())))

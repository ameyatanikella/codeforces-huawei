from goshawk import *
def current(z):
 z=z.replace('struct State{','''static int centers[505];
struct State{
 ll rank0[505]={};
 void refreshRanks(){for(int i=0;i<N;i++)rank0[i+1]=rank0[i]+centers[p[i]];}''')
 z=z.replace('   pos[p[k]]=k;\n   PO[k+1]', '   pos[p[k]]=k;rank0[k+1]=rank0[k]+centers[p[k]];\n   PO[k+1]')
 z=z.replace('  s.PO[k+1]=o+=z.o;', '  s.rank0[k+1]=s.rank0[k]+centers[v];s.PO[k+1]=o+=z.o;')
 z=z.replace('static bool retried;', (d/'current.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' current0.init();\n const double curve=0.11,')
 z=z.replace('    reflect+=.25;', '    reflect+=.25;current0.flip();')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&!(iters&8191))current0.sample(s,frac,scal);
   if(soft&&frac>=archStart''')
 z=z.replace('     s=BEST;\n     if(soft){','     s=BEST;s.refreshRanks();\n     if(soft){')
 z=z.replace('  double d=deltaF(s,m,1,price);\n  if(soft){','''  double d=deltaF(s,m,1,price);
  if(soft){
   d+=current0.delta(s,m);''')
 z=z.replace('   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;', '''   double extra=current0.shift(s,L,C,D);
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B+extra;''')
 z=z.replace('double val=room+deltaF(s,h,1,price);','double val=room+deltaF(s,h,1,price)+extra;')
 z=z.replace(' purse.reset();closeWindows();',' current0.show();purse.reset();closeWindows();')
 assert z.count('s.refreshRanks()')==2 and 'rank0[k+1]=rank0[k]' in z and 'd+=current0.delta' in z and 'extra=current0.shift' in z
 return z
if __name__=='__main__':(b/'current.cpp').write_text(current(goshawk()))

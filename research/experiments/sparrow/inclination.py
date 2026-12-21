from falcon import *
def tilt(z):
 def sub(old,new):
  nonlocal z
  assert z.count(old)==1,(old,z.count(old))
  z=z.replace(old,new)
 sub('static inline double deltaF(', (d/'inclination.inc').read_text()+'\nstatic inline double deltaF(')
 sub('const double v=dlogqFast(s.G,s.invQG,(double)m.dGi*0.001)-price*(double)m.dC*INV_B-(double)m.dEi*2e-6;', 'const double v=latitude.q*dlogqFast(s.G,s.invQG,(double)m.dGi*0.001)-price*(double)m.dC*INV_B-latitude.e*(double)m.dEi*2e-6;')
 sub('slack+dg*scale-dr*2e-6','slack+latitude.q*dg*scale-latitude.e*dr*2e-6')
 sub('rem=room+h.dGi*.001*s.invQG-.000002*h.dEi', 'rem=room+latitude.q*h.dGi*.001*s.invQG-latitude.e*.000002*h.dEi')
 sub('raw=m.dGi*s.invQG*.001-m.dEi*2.e-6', 'raw=latitude.q*m.dGi*s.invQG*.001-latitude.e*m.dEi*2.e-6')
 sub(' const double curve=0.11,',' latitude.init();\n const double curve=0.11,')
 sub('   if(soft&&frac>=reflect', '''   if(soft&&!(iters&8191))latitude.update(s,frac,scale);
   if(soft&&frac>=reflect''')
 sub('if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);', 'if(mainPass)price=latitude.c*(1.+initprice*extra*max(0.0,1.0-frac/pEnd));')
 sub('  soft=false;\n  if(!win.total)return;', '  latitude.reset();soft=false;\n  if(!win.total)return;')
 sub('purse.reset();closeWindows();', 'latitude.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'inclination.cpp').write_text(tilt(falcon()))

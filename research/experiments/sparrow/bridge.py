from shrike import *
def special(z):
 # A caller that has already installed a larger legal permutation supplies
 # its own open seams and restores its original state after a failed chain.
 i=z.index('static bool chainStep(')
 j=z.index(' int g=-1;double low=1e5;',i)
 first=z[i:j]
 aa=first.index(' int old=w.before(m);')
 first=first[:aa]+''' oldKey[depth]={s.cost,s.Gi,s.Ei};
 int v=0,cuts[3]={m.a,m.b,m.c};
 if(!m.type){
  int old=w.before(m);
  v=w.delta(s,m,old,[](int){return false;});
  if(v==w.forbidden)return false;
  turn(s,w,m,v);room-=v*pressure;
  cuts[1]=m.a+m.c+1-m.b;cuts[2]=m.c+1;
 }
'''
 z=z[:i]+first+z[j:]
 z=z.replace('    if(L==m.a&&D-1==m.c&&C==cuts[1])continue;', '    if(!m.type&&L==m.a&&D-1==m.c&&C==cuts[1])continue;')
 z=z.replace(' Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];',' if(m.type)return false;\n Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];')
 assert 'if(m.type)return false;\n Move inv;' in z
 return z
def bridge(z):
 z=special(z)
 z=z.replace('struct Purse{',(d/'bridge.inc').read_text()+'\nstruct Purse{')
 z=z.replace(' const double curve=0.11,',' bridge.init();\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&!(iters&(bridge.each-1)))
    accepted+=bridge.shift(s,win,rng,invT,price,pressure,frac);
   if(soft&&frac>=archStart''')
 z=z.replace(' purse.reset();closeWindows();',' bridge.show();purse.reset();closeWindows();')
 assert 'bridge.shift' in z and 'bridge.show' in z
 return z
if __name__=='__main__':(b/'bridge.cpp').write_text(bridge(efficient(hawk())))

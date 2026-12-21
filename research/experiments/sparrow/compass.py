from hawk import *
from raven import raven
def compass(z):
 z=raven(z)
 z=z[:z.index('// A poor transition can')]+z[z.index('} relief;')+9:]
 z=z.replace('static int oldP=2,GAP=6,coalP=3;', (d/'compass.inc').read_text()+'\nstatic int oldP=2,GAP=6,coalP=3;')
 z=z.replace('relief.init();double adjustAt=.12;','compass.init();').replace('reflect+=.25;adjustAt=frac;','reflect+=.25;compass.nextPick=0;')
 z=z[:z.index('   if(soft&&frac>=adjustAt)')]+'''   if(soft){compass.pulse(iters);compass.set(s,rng,iters,frac,invT,scal);}
'''+z[z.index('   if(soft&&frac>=archStart'):]
 z=z.replace('relief.','compass.')
 z=z.replace(' int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];', ''' bool pull=compass.bias(r)&&!(compass.mode&65536);
 if(pull)u=compass.key((r>>12)&65535);
 int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];''')
 z=z.replace(' if(int((r>>47)&7)<oldP&&recent.count>=4){',''' if(pull){v=compass.head[u];e=v;}
 else if(int((r>>47)&7)<oldP&&recent.count>=4){''')
 z=z.replace(' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){', ''' if(pull&&!(compass.mode&131072)){
  gap=1;
  if(side){while(y+gap<N&&compass.head[s.p[y+gap-1]]==s.p[y+gap])gap++;}
  else{while(x>=gap&&compass.head[s.p[x-gap]]==s.p[x+1-gap])gap++;}
 }else if(!pull&&!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){''')
 z=z.replace(' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;', ''' bool pull=compass.bias(a)&&!(compass.mode&65536);
 if(pull)u=compass.key((a>>12)&65535);
 int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;''')
 z=z.replace(' if(int(a>>46&7)<oldP&&recent.count>=4){',''' if(pull){v=compass.head[u];e=v;}
 else if(int(a>>46&7)<oldP&&recent.count>=4){''')
 z=z.replace('  if(++slot>=recent.count)slot=0;','''  if(++slot>=recent.count)slot=0;
  if((compass.mode&262144)&&compass.n&&compass.ref>=0)t=compass.ref-1;''')
 assert z.count('if(pull){v=compass')==2 and 'compass.local' in z and 'compass.set' in z
 return z
if __name__=='__main__':(b/'compass.cpp').write_text(compass(hawk()))

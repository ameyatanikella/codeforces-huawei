from build import *
s=(d/'ports.cpp').read_text()
def credit(bonus):
 return s.replace('return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);', '''double chance=portOut[x]+portIn[y];
     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)+WEIGHT*scal*(chance-.25);'''.replace('WEIGHT',str(bonus)))
def split(a):
 return a.replace('int span=limit+n;', 'int span=limit+n;bool flip=portIn[v]>portOut[u];').replace('int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;', 'int z=limit==n?(z0>>1)+(((z0&1)^flip)?limit:0):z0;')
def shorten(a):
 return a.replace('int trials=span?nextK:0;', '''int trials=span?nextK:0;
  if(span==10){
   double success=portIn[v]+portOut[u];
   if(success<.085)trials=10;
   else if(success<.21)trials=20;
  }''')
def distance(a):
 return a.replace('markPort(1);return true;', 'markPort(.55f);return true;').replace('turn(s,w,h,p);markPort(.55f);','turn(s,w,h,p);markPort(1);')
v={'credits':credit(.49),'payoff':shorten(split(credit(.34))),'direct':distance(split(s)),'sweep':shorten(s)}
compile_cases(v,sys.argv[1:])

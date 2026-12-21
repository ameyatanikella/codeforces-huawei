from swift import *
def echo(z):
 z=z.replace('struct LinkHistory{',(d/'echo.inc').read_text()+'\nstruct LinkHistory{')
 z=z.replace('purse.fresh();\n const double curve','purse.fresh();echo.start(atoi(envs("MODE","1")));\n const double curve')
 z=z.replace('if(!(iters&4095))purse.sample(s);','if(!(iters&4095)){purse.sample(s);echo.see(s,frac);}')
 z=z.replace('  int k=count++;\n  while(k&&key[k-1]<value){','''  if((echo.mode&1)&&echo.bright){
   double att=echo.belief(u,v);
   if(echo.mode&64&&p>=0)att-=.52*echo.belief(p,v);
   value+=echo.strength*att;
  }
  int k=count++;
  while(k&&key[k-1]<value){''')
 z=z.replace('  tmp[i]=ev[i];','''  if((echo.mode&2)&&echo.bright){
   ev[i]+=conf*(.001+40*s.invQG)*(echo.belief(a,b)-freq/16.)*.84;
  }
  tmp[i]=ev[i];''')
 z=z.replace('  if(z<low)g=k,low=z;', '''  if((echo.mode&1024)&&echo.bright)z+=echo.strength*scal*(echo.belief(x,y)-.4);
  if(z<low)g=k,low=z;''')
 z=z.replace(' double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});',''' double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    if((echo.mode&2048)&&echo.bright){
     double h0=echo.belief(xi,yj),h1=echo.belief(xj,yk),h2=echo.belief(xk,yi);
     gain+=.14*scal*(h0+h1+h2-min({h0,h1,h2})-.83);
    }''')
 z=z.replace('if(p>=0)value-=prior*scale*(trust[p]/16.0);','if(p>=0)value-=prior*scale*(trust[p]/16.0);')
 assert z.count('echo.start')==1 and 'double att=echo.belief' in z
 return z
if __name__=='__main__':(b/'echo.cpp').write_text(echo(swift(rook())))

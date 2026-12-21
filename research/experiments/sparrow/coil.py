from rook import *
def coil(z):
 z=z.replace('static bool retried;', (d/'coil.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' if(heat>.5&&N>=50)edgePrices', ' coil.mode=atoi(envs("MODE","3"));\n if(heat>.5&&N>=50)edgePrices')
 z=z.replace('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(!(iters&2047)){
     coil.scan(s);
     if(coil.mode&64){copy_n(coil.forward,N,coalFwd);copy_n(coil.backward,N,coalBwd);}
    }''')
 z=z.replace('   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);','''   int h0=gap,h1=gap;
   if(t>=0&&(coil.mode&1)){
    h0=coil.length(s,i,j,gap,xi,yj,false);
    h1=coil.length(s,i,j,gap,xi,yj,true);
   }
   int k0=i>j?max(a+1,b-h0):max(0,a-h0),k1=i>j?min(b-1,a+h1):min(N,b+h1);''')
 z=z.replace('  int trials=span?nextK:0;', '''  int trials=span?(coil.mode&256?40:30):0;''')
 z=z.replace('    if(k==a||k==b)continue;\n    Move h;', '''    if(k==a||k==b)continue;
    Move h;''')
 return z
if __name__=='__main__':(b/'coil.cpp').write_text(coil(rook()))

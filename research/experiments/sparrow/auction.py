from kestrel import *
def auction(z):
 z=z.replace('static bool retried;', (d/'auction.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',''' auction.init();
 int cycle=auction.mode&65536?32768:auction.mode&131072?262144:131072;
 int freqA=auction.mode&262144?1:auction.mode&524288?6:3;
 const double curve=0.11,''')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(mainPass&&shortlist&&(!(iters&(cycle-1))||adjustAt==frac))auction.inspect(s,frac,scale);
   if(soft&&frac>=archStart''')
 z=z.replace('    reflect+=.25;adjustAt=frac;', '    reflect+=.25;adjustAt=frac;auction.inspect(s,frac,scale);').replace('    high=-1e20;', '    high=-1e20;auction.inspect(s,frac,scale);')
 z=z.replace('    reflect+=.25;adjustAt=frac;auction.inspect(s,frac,scale);','    reflect+=.25;adjustAt=frac;')
 z=z.replace('  if(shortlist&&iters%GRate==0){','''  if(auction.count&&!(auction.mode&4194304)&&int(rng.s>>56&31)<freqA){
   if(!auction.draw(s,rng,m))continue;
  }else if(shortlist&&iters%GRate==0){''')
 z=z.replace('  if(z<low)g=k,low=z;', '''  if(auction.count&&(auction.mode&1048576)){
   z-=scal*auction.strength*(auction.mode&2097152?1.:.41)*(auction.urge[x]+auction.urge[y]);
  }
  if(z<low)g=k,low=z;''')
 assert 'auction.draw(s' in z and 'auction.urge' in z and 'auction.inspect' in z
 return z
if __name__=='__main__':(b/'auction.cpp').write_text(auction(kestrel()))

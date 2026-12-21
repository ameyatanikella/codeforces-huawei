from shrike import *
def outlook(z):
 z=z.replace('struct Purse{',(d/'outlook.inc').read_text()+'\nstruct Purse{')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft)outlook.row(s,win,iters,accepted,frac,price,pressure,1./invT);
   if(soft&&frac>=archStart''')
 z=z.replace(' RNG rng(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);', ''' RNG rng((strtoull(envs("ROUTE_RNG","12345"),nullptr,10)+atoi(envs("MODE","0"))*1713777ULL)*2654435761ULL+1);''')
 assert '1713777' in z and 'outlook.row' in z
 return z
if __name__=='__main__':(b/'outlook.cpp').write_text(outlook(efficient(hawk())))

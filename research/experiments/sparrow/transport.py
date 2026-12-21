from swift import *
def transport(z):
 z=z.replace('static void anneal(', (d/'transport.inc').read_text()+'\nstatic void anneal(')
 z=z.replace('const double curve=0.11','transport.mode=atoi(envs("MODE","0"));double fit=.145;\n const double curve=0.11')
 z=z.replace('   if(soft&&frac>=archStart','''   if(soft&&frac>=fit&&frac<.917){
    fit+=transport.mode&8192?.11:.24;
    purse.reset();transport.solve(s,price);
    if(transport.mode&16384){makeCandidates();initQ(shortlist);prepareIncoming();}
    purse.fresh();
   }
   if(soft&&frac>=archStart''')
 z=z.replace('if(!(iters&4095))purse.sample(s);','if((transport.mode&32768)&&!(iters&4095))purse.sample(s);')
 return z
if __name__=='__main__':(b/'transport.cpp').write_text(transport(swift(rook())))

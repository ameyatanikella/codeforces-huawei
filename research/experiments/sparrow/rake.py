from swift import *
def rake(z):
 z=z.replace('static void anneal(', (d/'rake.inc').read_text()+'\nstatic void anneal(')
 z=z.replace('const double curve=0.11','rake.start();\n const double curve=0.11')
 z=z.replace('   if((int)(rng.s>>48&15)<chance){','''   if(soft&&fraction>=.13&&int(rng.s>>52&15)<rake.rate){
    rake.scale=scal;
    if(!rake.propose(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;
   }else if((int)(rng.s>>48&15)<chance){''')
 z=z.replace('    if(fraction>=origin+.01&&d+grant<=bump&&int((rng.s>>34)&15)<freq){','''    if(rake.opt&16384&&carry>=0&&fraction>=.13)grant=max(grant,bump-d+1.e-8);
    if(fraction>=origin+.01&&d+grant<=bump&&int((rng.s>>34)&15)<freq){''')
 return z
if __name__=='__main__':(b/'rake.cpp').write_text(rake(swift(rook())))

from rook import *
def purse(z):
 z=z.replace('static void anneal(', (d/'purse.inc').read_text()+'\nstatic void anneal(')
 z=z.replace('const double curve=0.11', 'purse.mode=atoi(envs("MODE","1"));purse.fresh();\n const double curve=0.11')
 z=z.replace('mirror(s,win,shortlist);chronicle.index();','purse.reset();mirror(s,win,shortlist);chronicle.index();purse.fresh();')
 z=z.replace('edgePrices(s.invQG);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();','purse.reset();edgePrices(s.invQG);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();purse.fresh();')
 z=z.replace('    if((iters&8191)==0)updateCoalitions(s,rng);', '''    if(frac>=.03){
     if((purse.mode&1)&&!(iters&4095))purse.sample(s);
     if((purse.mode&256)&&!(iters&65535))purse.clear(s,price);
    }
    if((iters&8191)==0)updateCoalitions(s,rng);''')
 z=z.replace(' closeWindows();\n offerBest(s);',' purse.reset();closeWindows();\n offerBest(s);')
 return z
if __name__=='__main__':(b/'purse.cpp').write_text(purse(rook()))

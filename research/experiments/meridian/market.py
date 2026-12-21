from build import *
def market(z,mode=None):
 z=replace(z,'struct Filter{',(D/'market.inc').read_text()+'\nstruct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n market0.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'     if(!(iters&4095))purse.sample(s);','     if(!(iters&4095)){purse.sample(s);market0.sample(s,frac);}')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':print(len(market(kagu())))

from hawk import *
def tunnel(z):
 z=z.replace('static void anneal(', (d/'tunnel.inc').read_text()+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11',' tunnel.mode=atoi(envs("MODE","0"));\n const double curve=0.11')
 z=z.replace('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+grant<=bump)return;
    if(!precedenceBlock(s,m)){
     if((tunnel.mode&256)&&tunnel.open(s,win,m,d+coin,price,pressure,fraction))accepted++;
     return;
    }else{''')
 z=z.replace('    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){','''    if(!m.type&&tunnel.open(s,win,m,d+coin,price,pressure,fraction)){++accepted;continue;}
    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){''')
 z=z.replace(' purse.reset();closeWindows();',' tunnel.report();purse.reset();closeWindows();')
 assert z.count('tunnel.open')==2
 return z
if __name__=='__main__':(b/'tunnel.cpp').write_text(tunnel(hawk()))

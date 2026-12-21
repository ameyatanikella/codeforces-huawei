from swift import *
def live(z):
 z=z.replace('static void anneal(', (d/'relay.inc').read_text()+'\nstatic void anneal(')
 z=z.replace('const double curve=0.11','relay.start(atoi(envs("MODE","0")),s);\n const double curve=0.11')
 z=z.replace('   if(soft&&frac>=archStart','''   if(soft&&frac>.20&&frac<.973&&!(iters&(relay.mode&65536?255:relay.mode&131072?4095:1023)))
    accepted+=relay.attempt(s,win,pivotRng,(relay.mode&256?.55:relay.mode&512?1.33:1.)/invT,price,pressure);
   if(soft&&frac>=archStart''')
 return z
if __name__=='__main__':
 (b/'relay.cpp').write_text(probe(s,(d/'relay.inc').read_text(),'relay.run(cur,rng,elapsed()+TL,atoi(envs("MODE","0")));'))
 (b/'relayLive.cpp').write_text(live(swift(rook())))

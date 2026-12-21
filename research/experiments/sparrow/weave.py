from swift import *
def weave(z):
 z=z.replace('static void anneal(', (d/'weave.inc').read_text()+'\nstatic void anneal(')
 z=z.replace('const double curve=0.11','weave.start(atoi(envs("MODE","0")));\n const double curve=0.11')
 z=z.replace('   if(soft&&frac>=archStart','''   if(soft&&frac>.11&&frac<.965&&!(iters&(weave.mode&8192?2047:weave.mode&16384?16383:8191)))
    accepted+=weave.dive(s,pivotRng,(weave.mode&1024?.0:weave.mode&256?.68:weave.mode&512?1.30:1.)/invT,price,pressure,win);
   if(soft&&frac>=archStart''')
 return z
if __name__=='__main__':
 (b/'weave.cpp').write_text(probe(s,(d/'weave.inc').read_text(),'weave.run(cur,rng,elapsed()+TL,atoi(envs("MODE","0")));'))
 (b/'weaveLive.cpp').write_text(weave(swift(rook())))

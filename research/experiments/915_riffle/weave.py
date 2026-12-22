from build import *
s=(d/'crowd.cpp').read_text()
def weave(c,L,t,split,rate):
 a=(d/'weave.cc').read_text().replace('CHAINS',str(c)).replace('LEN',str(L)).replace('TEMP',str(t)).replace('SPLIT',split)
 return s.replace('static void anneal(',a+'static void anneal(').replace('   if(soft&&frac>=archStart',f'   if(soft&&N>={L}&&frac>.15&&frac<.957&&!(iters&{rate-1}))accepted+=weave(s,win,localChain,invT,price,pressure);\n   if(soft&&frac>=archStart')
v={'braid':weave(3,27,.22,'r.range(2)',8192),'loom':weave(4,19,.25,'true',16384),'shuttle':weave(3,18,.5,'r.range(3)',4096)}
compile_cases(v,sys.argv[1:])

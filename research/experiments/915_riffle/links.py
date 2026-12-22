from build import *
s=(d/'crowd.cpp').read_text()
def make(k,r,h,rate):
 c=(d/'links.cc').read_text().replace('COUNT',str(k)).replace('REACH',str(r)).replace('HEAT',str(h))
 return s.replace('static void anneal(',c+'static void anneal(').replace('   if(soft&&frac>=archStart',f'   if(soft&&frac>.1&&frac<.96&&!(iters&{rate-1}))accepted+=joinDP(s,win,localChain,invT,price,pressure);\n   if(soft&&frac>=archStart')
v={'junctions':make(6,88,.48,1024),'gathered':make(7,46,.65,2048),'remap':make(5,170,.86,512),'rethread':make(8,30,.32,4096)}
compile_cases(v,sys.argv[1:])

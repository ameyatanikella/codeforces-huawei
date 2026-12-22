from build import *
s=(d/'crowd.cpp').read_text()
def make(size,length,heat,mask):
 code=(d/'match.cc').read_text().replace('SIZE',str(size)).replace('LENGTH',str(length)).replace('HEAT',str(heat))
 return s.replace('static void anneal(',code+'\nstatic void anneal(').replace('   if(soft&&frac>=archStart',f'''   if(soft&&!win.total&&frac>.12&&frac<.967&&!(iters&{mask-1})&&reassign(s,localChain,1./invT,price)){{
    win.init(s);tide.record(s);accepted++;
   }}
   if(soft&&frac>=archStart''')
v={'auctiongap':make(44,1,.38,8192),'shiftset':make(64,5,.65,16384),'bipart':make(80,2,.2,32768),'interlock':make(36,7,.91,4096)}
compile_cases(v,sys.argv[1:])

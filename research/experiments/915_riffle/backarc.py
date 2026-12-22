from build import *
s=(d/'crowd.cpp').read_text()
def branch(L,T,P):
 a=(d/'backarc.cc').read_text().replace('LENGTH',str(L)).replace('HEAT',str(T))
 return s.replace('static bool arch(',a+'static bool arch(').replace(' if(b+2>c)return false;\n int l=min(b,',f' if(b>c+3&&r.range({P})==0)return backarc(s,w,r,u,v,invT,price,pressure);\n if(b+2>c)return false;\n int l=min(b,')
v={'reversearc':branch(5,1.3,1),'turnback':branch(3,.8,2),'invertarc':branch(8,1.65,3)}
compile_cases(v,sys.argv[1:])

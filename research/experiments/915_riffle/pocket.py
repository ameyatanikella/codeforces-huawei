from build import *
s=(d/'crowd.cpp').read_text()
def make(k,l,h,t):
 c=(d/'pocket.cc').read_text().replace('FREE',str(k)).replace('SPAN',str(l)).replace('MAXLEN',str(h))
 return s.replace('static void polish(',c+'\nstatic void polish(').replace('    w.apply(cur,rng,TL*.98);',f'    pocket(cur,rng,TL*{t});\n    w.apply(cur,rng,TL*.98);')
v={'crowd':s,'loose':make(6,120,1,.966),'pocket':make(6,160,5,.971),'globalfree':make(5,505,7,.972),'eight':make(8,76,4,.975)}
compile_cases(v,sys.argv[1:])

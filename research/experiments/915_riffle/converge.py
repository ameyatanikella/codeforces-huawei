from build import *
s=(d/'relight.cpp').read_text()
def fuse(arm):
 x=(d/(arm+'.cpp')).read_text()
 a='static int extraSteps;';b='struct Drift{'
 return s[:s.index(a)]+x[x.index(a):x.index(b)]+s[s.index(b):]
def merge(s):
 x=(d/'halo.cpp').read_text()
 a='struct Trellis{';b='static Trellis net;'
 return s[:s.index(a)]+x[x.index(a):x.index(b)]+s[s.index(b):]
v={'spark':fuse('ports'),'brighten':fuse('credits'),'ray':merge(s),'blendall':merge(fuse('ports'))}
compile_cases(v,sys.argv[1:])

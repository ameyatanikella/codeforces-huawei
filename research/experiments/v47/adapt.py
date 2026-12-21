import sys
from freeze import *
from react import change
def create(label,variant,coef='.35',mode='0'):
 s=batch(base())
 if variant=='gradient':s=market(s)
 s=change(s)
 i=s.index(' double weight=atof');j=s.index(' int count=0;',i)
 s=s[:i]+''' // Estimate the local relation between priced score and normalized cost.
 // This proposal price never enters the score of a legal incumbent.
 static constexpr double weight='''+coef+''';
 static constexpr int mode='''+str(mode)+''';
 double h=0,c=0,w=0,f=0,v=0,share=0;
'''+s[j:]
 s=s.replace('Routing v38.','Routing v47.')
 (d/(label+'.diff')).write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='solver_v38_original.cpp',tofile='solver_v47.cpp')))
 release(label,s,extra='market46 Response47 response47 lanes zeros frequency'.split())
 write(label+'_stats',counts(s))
if __name__=='__main__':create(*sys.argv[1:])

from boundary import *
from harrier import memo,reuse
def trimfour(z):
 # Lark already removed both generators of move type 2. Pivot
 # still has a separate update which uses m.j with type 0.
 assert 'm.type=2;' not in z and 'static inline bool four(' not in z
 z=z[:z.index('static inline bool fourPrec(')]+z[z.index('static inline bool feasibleMove('):]
 z=z.replace('m.type==2?fourFeas(s,m):','').replace('if(m.type==2)fourApply(s,m);else ','').replace('m.type==2?fourPrec(s,m):','')
 z=z[:z.index('  if(m.type==2){')]+z[z.index('  if(m.type){',z.index('  if(m.type==2){')):]
 assert 'fourPrec' not in z and 'm.type==2' not in z
 return z.replace("if(cell.key==index&&tide.at-cell.when", "if(cell.when&&cell.key==index&&tide.at-cell.when")
def siskin():return trimfour(seal(memo(peregrine())))
def linnet():return trimfour(seal(reuse(peregrine())))
if __name__=='__main__':
 if len(sys.argv)==1:
  for name,fn in [('siskin',siskin),('linnet',linnet)]:
   q=fn();(b/(name+'.cpp')).write_text(q)
   print(name,len(q),q.count('reply.write'))
 else:
  name=sys.argv[1];ship(name,dict(siskin=siskin,linnet=linnet)[name](),int(sys.argv[2]))

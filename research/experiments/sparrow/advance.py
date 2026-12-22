"""Compare structural changes with their own disabled build and four references.
Do not use the first panel to estimate expected improvement after selection."""
from duels import *
from triage50 import contrast
refs=['dunlin_min','dunlin_min:r','kagu_min','kagu_min:r']
def inspect(tags,op):
 a=read(tags);control=op+':0'
 assert all(control in r for r in a.values())
 arms=sorted(n for n in next(iter(a.values()))if n.startswith(op+':')and n!=control)
 out=[]
 for n in arms:
  x,s,panel,c,t=contrast(a,n,refs)
  z,y,w,d,l=contrast(a,n,[control])
  vals=[float(r[n]['points'])for r in a.values()]
  rk=st.mean(st.mean((.5 if abs(v-float(r[h]['points']))<1e-8 else float(v>float(r[h]['points']))) for h in arms+[control])for v,r in zip(vals,a.values()))
  out.append((.55*x+.2*z+.25*c-.35*s+.3*(rk-.5),n,x,s,panel,c,rk,z,y,d,l[0]))
 print('reference %+.3f'%contrast(a,control,refs)[0],'median family change %+.3f'%st.median(q[2]for q in out),'N',len(a))
 print('method vs D/K SE panels drop2 rank versus disabled SE drop2 W/L/T')
 for _,n,x,s,p,c,rk,z,y,d,q in sorted(out,reverse=True):
  print(n,'%+.3f %.3f'%(x,s),' '.join('%+.3f'%u for u in p),'%+.3f %.3f | %+.3f %.3f %+.3f'%(c,rk,z,y,d),q)
if __name__=='__main__':inspect(sys.argv[2:],sys.argv[1])

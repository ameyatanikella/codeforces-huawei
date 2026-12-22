"""Verified Codeforces totals and case differences, in test number order."""
from both import *
def contrast(a,b,ref):
 k,score,t=a;idx,base,p=b
 pairs=[y-z for y,z in zip(t,p)]
 x,se,w,l,z=effect(pairs)
 h,l0=max(pairs),min(pairs)
 print(f'{ref:<13s} {score-base:+.3f} unrounded {x:+.4f} {w}/{l}/{z} paired SE {se:.3f} excluding best {x-h:+.3f} worst {x-l0:+.3f}')
def show(n):
 q=obs();a=q[n]
 print(n,a[0],a[1])
 for k in ['dunlin','kagu','kagu_repeat','redwing']+[t for t in sys.argv[2:]if t in q]:
  if k!=n:contrast(a,q[k],k)
if __name__=='__main__':show(sys.argv[1])

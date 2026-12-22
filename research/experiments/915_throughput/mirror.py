"""mirror.py CENTER.json STEP : settings string moved STEP times the change, away from the centre (negative) or towards it (positive)"""
import json,sys,math
from tunable import P
d=json.load(open(sys.argv[1]));s=float(sys.argv[2]);only=sys.argv[3].split(',') if len(sys.argv)>3 else None;out=[]
MASK={k for k,(v,l,h,i) in P.items() if i and v>=255 and (v+1)&v==0}
for k,v in d.items():
    a,b=P[k][0],v[2]
    if abs(a-b)<1e-9*max(1,abs(a)) or (only and k not in only):continue
    if k in MASK:x=2**(round(math.log2(a+1)+s*(math.log2(b+1)-math.log2(a+1))))-1
    elif k in('q3','f3','l3'):x=max(0,round(a+s*(b-a)))
    elif a>0 and b>0:x=a*(b/a)**s
    else:x=a+s*(b-a)
    if P[k][3] and k not in MASK:x=max(1 if a>=1 else 0,round(x))
    lo,hi=P[k][1],P[k][2];span=hi-lo;x=min(max(x,lo-.0*span),hi+.0*span) if k not in('q3','f3','l3') else x
    out.append(f'{k}={int(x)}' if P[k][3] else f'{k}={x:.4g}')
print(','.join(out))

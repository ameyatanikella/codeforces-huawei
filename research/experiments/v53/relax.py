"""Make relaxed copies of an instance. mode 'atsp': all windows full, no precedence, pin=pout=0
(cost 0), so F = log(Q+G) - .002R is a pure max-value Hamiltonian path.  usage: relax.py IN OUT MODE"""
import sys
t=open(sys.argv[1]).read().split();mode=sys.argv[3];k=0
def take(c):
    global k; r=t[k:k+c]; k+=c; return r
n,I,B=map(int,take(3)); out=[f'{n} {I} {B}']
for _ in range(n):
    q,L,pi,po=take(4)
    out.append(f'{q} {L} 0 0' if mode=='atsp' else f'{q} {L} {pi} {po}')
for _ in range(2*n): out.append(' '.join(take(n)))
m=int(take(1)[0]); E=[take(2) for _ in range(m)]
W=[take(2) for _ in range(n)]
if mode=='atsp': out.append('0'); out+= [f'1 {n}']*n
else: out.append(str(m)); out+=[' '.join(e) for e in E]; out+=[' '.join(w) for w in W]
open(sys.argv[2],'w').write('\n'.join(out)+'\n')

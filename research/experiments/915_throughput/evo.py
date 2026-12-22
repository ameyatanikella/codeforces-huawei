# breed finished routes: child = search restricted to the span of two parents' positions
import sys,time
from corridor import *
from corridor3 import setup
def child(t,N,A,Z,W,out):
    b=len(t)-2*N;q=[]
    for i in range(N):
        l,h=int(t[b+2*i])-1,int(t[b+2*i+1])-1;l=max(l,min(A[i],Z[i])-W);h=min(h,max(A[i],Z[i])+W);q+=[str(l+1),str(h+1)]
    open(out,'w').write(' '.join(t[:b])+'\n'+' '.join(q)+'\n')
if __name__=='__main__':
    c=sys.argv[1];W=int(sys.argv[2]);TL=sys.argv[3];nch=int(sys.argv[4]);nw=int(sys.argv[5]);rg=random.Random(int(sys.argv[6]) if len(sys.argv)>6 else 1)
    f,b,t,N,r,rd,w=setup(c);pop=[(y,o) for y,o in r];start=[y for y,_ in pop];n0=len(pop);log=[];lock=__import__('threading').Lock()
    mean=lambda v:sum(v)/len(v)
    def step(k):
        with lock: (ya,a),(yb,z)=rg.sample(pop,2)
        q=SC+f'{b}_ev{W}_{k%64}_{os.getpid()}.in';child(t,N,rd(a),rd(z),W,q);y,o=run(f,q,rg.randrange(10**6),TL)
        with lock:
            log.append((y-max(ya,yb),y-min(ya,yb)))
            if all(abs(y-p[0])>1e-6 for p in pop):   # replace the worse parent if better
                worse=min((ya,a),(yb,z))
                if y>worse[0] and worse in pop: pop.remove(worse);pop.append((y,o))
            if len(log)%(nch//4)==0:
                v=sorted(p[0] for p in pop);print(f'{c} W{W} TL{TL} children {len(log)}: best {v[-1]:.4f} mean {mean(v):.4f} worst {v[0]:.4f} | recent beat both {mean([x[0]>1e-6 for x in log[-nch//4:]]):.2f}, beat worse {mean([x[1]>1e-6 for x in log[-nch//4:]]):.2f}',flush=True)
    print(f'{c} start: best {max(start):.4f} mean {mean(start):.4f} worst {min(start):.4f} n {n0}',flush=True)
    with ThreadPoolExecutor(nw) as ex:list(ex.map(step,range(nch)))
    y,o=max(pop);open(S+f'evo_{b}_{W}.route','w').write(open(o).read())

# free a fraction of the lightest (or heaviest) items, keep the rest within +-W of a given route
import sys
from corridor import *
def restrict2(case,route,W,frac,mode,out):
    t=tok(case);N=int(t[0]);p=[int(x)-1 for x in tok(route)];pos={v:k for k,v in enumerate(p)}
    O=[int(t[3+4*i+1]) for i in range(N)];P=[int(t[3+4*i+2]) for i in range(N)]
    mo,mp=sum(O)/N,sum(P)/N;w=[P[i]*mo+O[i]*mp for i in range(N)]
    order=sorted(range(N),key=lambda i:w[i] if mode=='light' else -w[i])
    if mode=='rand': random.Random(5).shuffle(order)
    free=set(order[:int(frac*N)]);b=len(t)-2*N;q=[]
    for i in range(N):
        l,h=int(t[b+2*i])-1,int(t[b+2*i+1])-1
        if i not in free: l=max(l,pos[i]-W);h=min(h,pos[i]+W)
        q+=[str(l+1),str(h+1)]
    open(out,'w').write(' '.join(t[:b])+'\n'+' '.join(q)+'\n');return sum(w[i] for i in free)/sum(w)
if __name__=='__main__':
    W=int(sys.argv[2]);ns=int(sys.argv[3]);nw=int(sys.argv[4]);TL=sys.argv[5];arms=[a.split(':') for a in sys.argv[6].split(',')]
    jobs=[];ref={};share={}
    for c in sys.argv[1].split(','):
        f=glob.glob(C+'relay1_fresh/'+c+'_s00*')[0];b=os.path.basename(f)[:-3]
        r=[(pts(f,o),o) for o in glob.glob(S+'*_'+b+'_*.out') if re.match(r'(int1|deep64|knob8)_',os.path.basename(o))];r.sort()
        ref[c]=(r[-1][0],sum(y for y,o in r)/len(r),r[0][0])
        for mode,fr in arms:
            q=SC+f'{b}_{mode}{fr}_{W}.in';share[c,mode,fr]=restrict2(f,r[0][1],W,float(fr),mode,q);jobs+=[(c,mode,fr,f,q,s) for s in range(ns)]
    with ThreadPoolExecutor(nw) as ex: R=list(ex.map(lambda j:run(j[3],j[4],j[5]+100,TL)[0],jobs))
    d={}
    for j,y in zip(jobs,R): d.setdefault(j[:3],[]).append(y)
    for c in ref:
        print(c,'best %.3f mean %.3f worst(start) %.3f |'%ref[c],' '.join(f"{m}{fr}[{share[c,m,fr]:.2f}]: {sum(d[c,m,fr])/ns:.3f}/{max(d[c,m,fr]):.3f}" for m,fr in arms))

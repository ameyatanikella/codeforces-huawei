# from the worst route, free exactly the items whose position differs from the best route by more than W
import sys
from corridor import *
def setup(c):
    f=glob.glob(C+'relay1_fresh/'+c+'_s00*')[0];b=os.path.basename(f)[:-3]
    r=[(pts(f,o),o) for o in glob.glob(S+'*_'+b+'_*.out') if re.match(r'(int1|deep64|knob8)_',os.path.basename(o))];r.sort()
    t=tok(f);N=int(t[0]);rd=lambda o:{int(x)-1:k for k,x in enumerate(tok(o))}
    O=[int(t[3+4*i+1]) for i in range(N)];P=[int(t[3+4*i+2]) for i in range(N)]
    mo,mp=sum(O)/N,sum(P)/N;w=[(P[i]*mo+O[i]*mp)/(2*mo*mp) for i in range(N)]
    return f,b,t,N,r,rd,w
def write(t,N,pos,W,free,out):
    b=len(t)-2*N;q=[]
    for i in range(N):
        l,h=int(t[b+2*i])-1,int(t[b+2*i+1])-1
        if i not in free: l=max(l,pos[i]-W);h=min(h,pos[i]+W)
        q+=[str(l+1),str(h+1)]
    open(out,'w').write(' '.join(t[:b])+'\n'+' '.join(q)+'\n')
if __name__=='__main__':
    W=int(sys.argv[2]);ns=int(sys.argv[3]);jobs=[];info={}
    for c in sys.argv[1].split(','):
        f,b,t,N,r,rd,w=setup(c);A,Z=rd(r[0][1]),rd(r[-1][1])
        D=[i for i in range(N) if abs(A[i]-Z[i])>W];hv=[i for i in D if w[i]>.3]
        q=SC+f'{b}_D.in';write(t,N,A,W,set(D),q);q2=SC+f'{b}_H.in';write(t,N,A,W,set(hv),q2);q3=SC+f'{b}_L.in';write(t,N,A,W,set(D)-set(hv),q3)
        info[c]=(r[0][0],r[-1][0],len(D),len(hv),sorted(((round(w[i],2),A[i],Z[i]) for i in D),reverse=True)[:16])
        for tag,x in (('all differing',q),('heavier only',q2),('lighter only',q3)): jobs+=[(c,tag,f,x,s) for s in range(ns)]
    with ThreadPoolExecutor(8) as ex: R=list(ex.map(lambda j:run(j[2],j[3],j[4]+100,1.1)[0],jobs))
    d={}
    for j,y in zip(jobs,R): d.setdefault((j[0],j[1]),[]).append(y)
    for c in info:
        a=info[c];print(c,'worst %.3f best %.3f; differing items %d, heavier %d; (weight,from,to):'%a[:4],a[4])
        for tag in ('all differing','heavier only','lighter only'): print('   free',tag,' '.join('%.3f'%y for y in sorted(d[c,tag])))

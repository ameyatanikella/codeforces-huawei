import sys,math,os
C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
def load(c):
    t=open(C+c+'.in').read().split('\n');n,L0,B=t[0].split();n=int(n);L0=int(L0);B=int(B);ag=[l.split() for l in t[1:1+n]];S=t[1+n:1+2*n];R=t[1+2*n:1+3*n];m=int(t[1+3*n]);w=[tuple(map(int,x.split())) for x in t[2+3*n+m:2+3*n+m+n]]
    return n,L0,B,[(float(a[0]),int(a[1]),int(a[2]),int(a[3])) for a in ag],S,R,w
def parts(c,routes):
    n,L0,B,ag,S,R,w=load(c);Q=sum(a[0] for a in ag);rs={};out=[]
    def row(M,k,i):
        if (k,i) not in rs:rs[k,i]=[float(x) for x in M[i].split()]
        return rs[k,i]
    for r in routes:
        G=sum(row(S,0,a)[b] for a,b in zip(r,r[1:]));E=sum(row(R,1,a)[b] for a,b in zip(r,r[1:]));t=L0;co=0
        for a in r:co+=ag[a][2]*t+ag[a][3]*ag[a][1];t+=ag[a][1]
        up=Q+100*(n-1);F=math.log((Q+G)/up)-co/B-.002*E;out.append((100*math.exp(F),math.log((Q+G)/up),-co/B,-.002*E))
    return out
if __name__=='__main__':
    c=sys.argv[1];rs=[[int(x)-1 for x in l.split()] for f in sys.argv[2:] for l in open(f) if l.strip()]
    for p in parts(c,rs):print(f'{c}: points {p[0]:.4f}  quality {p[1]:.5f}  cost {p[2]:.5f}  risk {p[3]:.5f}')

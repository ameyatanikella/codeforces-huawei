import glob,os,sys
from concurrent.futures import ProcessPoolExecutor
def f(c):
    t=open(c).read().split();it=iter(t);N=int(next(it));next(it);next(it)
    p=3+4*N+2*N*N;M=int(t[p]);p+=1
    E=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(M)];p+=2*M
    lo=[int(t[p+2*i])-1 for i in range(N)];hi=[int(t[p+2*i+1])-1 for i in range(N)]
    s=[[] for _ in range(N)];d=[0]*N
    for a,b in E:s[a].append(b);d[b]+=1
    o=[i for i in range(N) if d[i]==0]
    for x in o:
        for y in s[x]:
            lo[y]=max(lo[y],lo[x]+1);d[y]-=1
            if d[y]==0:o.append(y)
    for x in reversed(o):
        for y in s[x]:hi[x]=min(hi[x],hi[y]-1)
    K=[sum(lo[j]<=k<=hi[j] for j in range(N)) for k in range(0,N,7)]
    return os.path.basename(c)[:-3],N,M,max(K),sum(K)/len(K)
if __name__=='__main__':
    C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
    fs=sorted(glob.glob(C+'plain1/*.in'))+sorted(glob.glob(C+'hyp1/*.in'))
    with ProcessPoolExecutor(8) as ex:r=list(ex.map(f,fs))
    for x in r[:18]:print(*x[:4],'%.0f'%x[4],end=' ; ')
    print();h=r[18:];print('hyp1 max K sorted:',sorted(x[3] for x in h));print('hyp1 N sorted:',sorted(x[1] for x in h)[::5])

import sys,statistics as st
def load(p):
    t=open(p).read().split();k=0
    def nx():
        nonlocal k;k+=1;return t[k-1]
    n=int(nx());I=int(nx());B=int(nx())
    A=[(float(nx()),int(nx()),int(nx()),int(nx())) for _ in range(n)]
    g=[[float(nx()) for _ in range(n)] for _ in range(n)]
    r=[[float(nx()) for _ in range(n)] for _ in range(n)]
    m=int(nx());E=[(int(nx()),int(nx())) for _ in range(m)]
    W=[(int(nx()),int(nx())) for _ in range(n)]
    return n,I,B,A,g,r,E,W
def corr(x,y):
    mx,my=st.mean(x),st.mean(y);sx=sum((a-mx)**2 for a in x)**.5;sy=sum((b-my)**2 for b in y)**.5
    return sum((a-mx)*(b-my) for a,b in zip(x,y))/(sx*sy) if sx and sy else float('nan')
print('| case | N | gain nz% | gain sym corr | risk sym corr | gain-risk corr | prec | win width mean | win full% |')
print('|---|---|---|---|---|---|---|---|---|')
for p in sys.argv[1:]:
    n,I,B,A,g,r,E,W=load(p)
    pairs=[(i,j) for i in range(n) for j in range(i+1,n)]
    if len(pairs)>40000: pairs=pairs[::len(pairs)//40000]
    gn=sum(1 for i in range(n) for j in range(n) if i!=j and g[i][j]!=0)/(n*(n-1))
    gs=corr([g[i][j] for i,j in pairs],[g[j][i] for i,j in pairs])
    rs=corr([r[i][j] for i,j in pairs],[r[j][i] for i,j in pairs])
    gr=corr([g[i][j] for i,j in pairs],[r[i][j] for i,j in pairs])
    ww=st.mean(b-a+1 for a,b in W);full=sum(1 for a,b in W if a<=1 and b>=n)/n
    print(f'| {p.split("/")[-1][:12]} | {n} | {100*gn:.1f} | {gs:.2f} | {rs:.2f} | {gr:.2f} | {len(E)} | {ww:.0f} | {100*full:.0f} |')

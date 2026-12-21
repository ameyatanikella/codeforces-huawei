import csv, math, statistics as st, random, sys
rows=list(csv.DictReader(open(sys.argv[1])))
D={}
for r in rows: D.setdefault(r['version'],[None]*25)[int(r['test'])-1]=(int(r['time_ms']),int(r['mem_mb']),float(r['points']))
P={v:[x[2] for x in D[v]] for v in D}; T={v:[x[0] for x in D[v]] for v in D}; M={v:[x[1] for x in D[v]] for v in D}
g1=[math.log(b/a) for a,b in zip(P['v0'],P['v2'])]; g2=[math.log(b/a) for a,b in zip(P['v2'],P['v3'])]
def rank(x):
    o=sorted(range(len(x)),key=lambda i:x[i]); r=[0]*len(x)
    for k,i in enumerate(o): r[i]=k
    return r
def spear(x,y): return st.correlation(rank(x),rank(y))
def perm_p(x,y,f,n=20000):
    obs=f(x,y); y=list(y); c=0
    for _ in range(n):
        random.shuffle(y)
        if f(x,y)>=obs: c+=1
    return obs,c/n
random.seed(1)
print('== persistence of responsiveness (log gain v0->v2 vs v2->v3)')
print(' pearson r=%.3f perm p=%.4f'%perm_p(g1,g2,st.correlation))
print(' spearman=%.3f perm p=%.4f'%perm_p(g1,g2,spear))
# CPU ratio per submission
print('== judge CPU / timer budget')
for v,bud in (('v0',4300),('v2',4300),('v3',4550)):
    r=[t/bud for t in T[v]]; print(' %s min %.2f median %.2f max %.2f  sd %.3f'%(v,min(r),st.median(r),max(r),st.stdev(r)))
print(' corr CPU v0 vs v2 (same timer):',round(st.correlation(T['v0'],T['v2']),3),' spearman',round(spear(T['v0'],T['v2']),3))
# size proxy
size=[M['v0'][i]+M['v2'][i]+M['v3'][i] for i in range(25)]
print('== size proxy (sum of mem) correlations')
print(' size vs v3 points r=%.3f'%st.correlation(size,P['v3']))
print(' size vs total log gain v0->v3 r=%.3f  spearman %.3f'%(st.correlation(size,[a+b for a,b in zip(g1,g2)]),spear(size,[a+b for a,b in zip(g1,g2)])))
print(' size vs v3 time r=%.3f'%st.correlation(size,T['v3']))
print(' points vs total gain r=%.3f'%st.correlation(P['v0'],[a+b for a,b in zip(g1,g2)]))
# regression g2 ~ g1 + dlogCPU
dt=[math.log(a/b) for a,b in zip(T['v3'],T['v2'])]
X=[[1,a,b] for a,b in zip(g1,dt)]
def ols(X,y):
    k=len(X[0]); A=[[sum(X[r][i]*X[r][j] for r in range(len(X))) for j in range(k)] for i in range(k)]; b=[sum(X[r][i]*y[r] for r in range(len(X))) for i in range(k)]
    # gauss
    n=k; M_=[A[i]+[b[i]] for i in range(n)]
    for c in range(n):
        p=max(range(c,n),key=lambda r:abs(M_[r][c])); M_[c],M_[p]=M_[p],M_[c]
        for r in range(n):
            if r!=c:
                f=M_[r][c]/M_[c][c]; M_[r]=[a-f*b for a,b in zip(M_[r],M_[c])]
    beta=[M_[i][n]/M_[i][i] for i in range(n)]
    res=[y[r]-sum(beta[i]*X[r][i] for i in range(k)) for r in range(len(X))]
    s2=sum(e*e for e in res)/(len(X)-k)
    # inverse for se
    I=[[float(i==j) for j in range(k)] for i in range(k)]; Mi=[A[i][:]+I[i] for i in range(k)]
    for c in range(k):
        p=max(range(c,k),key=lambda r:abs(Mi[r][c])); Mi[c],Mi[p]=Mi[p],Mi[c]
        d=Mi[c][c]; Mi[c]=[x/d for x in Mi[c]]
        for r in range(k):
            if r!=c:
                f=Mi[r][c]; Mi[r]=[a-f*b for a,b in zip(Mi[r],Mi[c])]
    se=[math.sqrt(s2*Mi[i][k+i]) for i in range(k)]
    sst=sum((v-st.mean(y))**2 for v in y); r2=1-sum(e*e for e in res)/sst
    return beta,se,r2
b,se,r2=ols(X,g2)
print('== regression: loggain(v2->v3) = a + b*loggain(v0->v2) + c*log(CPU v3/v2)')
for n_,bb,ss in zip(['a','b','c'],b,se): print('  %s = %.4f  (se %.4f, t %.2f)'%(n_,bb,ss,bb/ss))
print('  R2 = %.3f'%r2)
# implied: points from time alone
tot=sum(P['v2'][i]*(math.exp(b[2]*dt[i])-1) for i in range(25))
print('  implied points from extra CPU alone: %.2f of %.2f'%(tot,sum(P['v3'])-sum(P['v2'])))
# same idea on v0->v2
dt0=[math.log(a/b) for a,b in zip(T['v2'],T['v0'])]
print(' corr(log CPU v2/v0, gain v0->v2) r=%.3f'%st.correlation(dt0,g1))
# concentration
G=sorted([P['v3'][i]-P['v0'][i] for i in range(25)],reverse=True); s=sum(G); c=0
print('== concentration of v0->v3 gain: top5 %.0f%%, top10 %.0f%%'%(100*sum(G[:5])/s,100*sum(G[:10])/s))
print('== per test table (size rank, total gain %, v0->v2 %, v2->v3 %, CPU v2/v0/v3)')
order=sorted(range(25),key=lambda i:-size[i])
for i in order: print(' #%-2d size%-3d %6.2f%% %6.2f%% %6.2f%%  %4d %4d %4d  pts %.2f'%(i+1,size[i],100*(g1[i]+g2[i]),100*g1[i],100*g2[i],T['v0'][i],T['v2'][i],T['v3'][i],P['v3'][i]))

import json,statistics as st,collections
F=list(json.load(open('wd1.json'))['factors']);n=len(F);R=[json.loads(l) for l in open('wd1.jsonl')];R=[r for r in R if r[2]>0]
P=[(c,y,[0 if ch=='0' else (1 if ch=='+' else -1) for ch in z]) for c,s,y,t,z in R if t=='P']
g=collections.defaultdict(list)
for c,y,x in P:g[c].append(y)
sd={c:st.stdev(v) for c,v in g.items() if len(v)>5}
q=sorted(sd.values());print('cases',len(sd),'per-case sd quartiles',[round(q[int(len(q)*f)],4) for f in (0,.25,.5,.75,.95)])
def sl(sel,norm=0):
    d=[((y-st.mean(g[c]))/(sd[c] if norm else 1),x) for c,y,x in P if sel(c) and c in sd and sd[c]>.002];s=st.stdev([a for a,_ in d]);k=(len(d)*.5)**.5
    b=[sum(a*x[i] for a,x in d)/sum(x[i]**2 for a,x in d) for i in range(n)];return b,s/k,len(d)
def cor(u,v):return sum(a*b for a,b in zip(u,v))/(sum(a*a for a in u)*sum(b*b for b in v))**.5
z,sz,nz=sl(lambda c:c[0]=='z');w,sw,nw=sl(lambda c:c[0]!='z');a,sa,na=sl(lambda c:1);m,sm,nm=sl(lambda c:1,1)
t2=lambda b,s:st.mean([(x/s)**2 for x in b])
print('zero-value: runs %d t2 %.2f | other wide: runs %d t2 %.2f | all: runs %d t2 %.2f | scaled by case noise t2 %.2f'%(nz,t2(z,sz),nw,t2(w,sw),na,t2(a,sa),t2(m,sm)));print('agreement zero-value vs other wide r=%.2f'%cor(z,w))
o=sorted(range(n),key=lambda i:-abs(m[i]/sm))[:16];print(' '.join('%s:%+.1f(z%+.1f,w%+.1f)'%(F[i],m[i]/sm,z[i]/sz,w[i]/sw) for i in o))

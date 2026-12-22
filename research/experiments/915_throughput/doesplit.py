import json,random,statistics as st,collections,sys
F=list(json.load(open('wd1.json'))['factors']);n=len(F);R=[json.loads(l) for l in open('wd1.jsonl')]
R=[r for r in R if r[2] and r[2]>0]
base=collections.defaultdict(list)
for c,s,y,t,z in R:base[c].append(y)
mu={c:st.mean(v) for c,v in base.items()}
P=[(c,y,[0 if ch=='0' else (1 if ch=='+' else -1) for ch in z],s) for c,s,y,t,z in R if t=='P']
C=[y-mu[c] for c,s,y,t,z in R if t=='C'];O=[y-mu[c] for c,s,y,t,z in R if t=='O'];Pd=[y-mu[c] for c,y,x,s in P]
print('runs',len(P),'perturbed - centre %+.4f ± %.4f'%(st.mean(Pd)-st.mean(C),(st.variance(Pd)/len(Pd)+st.variance(C)/len(C))**.5),' perturbed - Crowd %+.4f'%(st.mean(Pd)-st.mean(O)),'sd P %.4f C %.4f'%(st.stdev(Pd),st.stdev(C)))
def slopes(rows):
    g=collections.defaultdict(list)
    for c,y,x,s in rows:g[c].append(y)
    m={c:st.mean(v) for c,v in g.items()}
    d=[(y-m[c],x) for c,y,x,s in rows if len(g[c])>1]
    b=[]
    for i in range(n):
        sx=sum(x[i]**2 for _,x in d);b.append(sum(y*x[i] for y,x in d)/sx)
    sd=st.stdev([y for y,_ in d]);return b,sd/(len(d)*2/3)**.5
b,se=slopes(P);t2=[(x/se)**2 for x in b];print('slope SE %.4f, mean t^2 %.2f (1.00 = pure noise, ±%.2f), without the top one %.2f'%(se,st.mean(t2),(2/n)**.5,(sum(t2)-max(t2))/(n-1)))
random.seed(5);cs=[]
for k in range(12):
    Q=P[:];random.shuffle(Q);h=len(Q)//2;u,_=slopes(Q[:h]);v,_=slopes(Q[h:])
    cs.append((sum(x*y for x,y in zip(u,v))/(sum(x*x for x in u)*sum(y*y for y in v))**.5))
print('agreement between halves: r = %.3f (0 = nothing real)'%st.mean(cs))
# out-of-sample: move predicted by one half, measured by projection in the other

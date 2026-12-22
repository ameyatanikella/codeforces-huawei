import csv,collections,glob,os,re,statistics as st,sys
from btune import ref,H
C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
def feats(f):
    t=open(f).read().split();n=int(t[0]);p=3+4*n+2*n*n;m=int(t[p]);E=[(int(t[p+1+2*i])-1,int(t[p+2+2*i])-1) for i in range(m)];q=p+1+2*m;lo=[int(t[q+2*i])-1 for i in range(n)];hi=[int(t[q+2*i+1])-1 for i in range(n)]
    succ=[[] for _ in range(n)];pred=[[] for _ in range(n)]
    for a,b in E:succ[a].append(b);pred[b].append(a)
    deg=[len(x) for x in pred];o=[x for x in range(n) if not deg[x]]
    for x in o:
        for y in succ[x]:
            lo[y]=max(lo[y],lo[x]+1);deg[y]-=1
            if not deg[y]:o.append(y)
    for x in reversed(o):
        for y in succ[x]:hi[x]=min(hi[x],hi[y]-1)
    act=0;viol=0
    for a,b in E:
        if hi[a]>=lo[b]:
            act+=1;w=0;la,ha,lb,hb=lo[a],hi[a],lo[b],hi[b];tot=(ha-la+1)*(hb-lb+1);bad=sum(max(0,min(hb,x)-lb+1) for x in range(la,ha+1));viol+=bad/tot
    K=max(sum(l<=k<=h for l,h in zip(lo,hi)) for k in range(0,n,5));share=st.mean(h-l+1 for l,h in zip(lo,hi))/n
    return dict(N=n,M=m/n,K=K,KN=K/n,act=act/n,viol=viol/n,share=share)
if __name__=='__main__':
    fa={r[0]:float(r[3]) for r in csv.reader(open(H+'fast3ref.csv'))};d=collections.defaultdict(dict)
    for f in ('h2','sw1'):
        for c,a,y,i in csv.reader(open(f+'.csv')):d[a][c]=float(y)
    import json
    fj='feats.json';F=json.load(open(fj)) if os.path.exists(fj) else {}
    for s in ('plain1','hyp1','pA'):
        for f in glob.glob(C+s+'/*.in'):
            c=os.path.basename(f)
            if c not in F:F[c]=feats(f)
    json.dump(F,open(fj,'w'));R=[]
    for c,f in F.items():
        if c in d['sw280']:
            cold=(d['fast3.9'][c]+d['crowd.9'][c]+ref[c]+fa[c])/4;R.append((c,f,(d['nocap'][c] if f['K']>280 else (d['sw280'][c]+d['sw280b.5'][c])/2)-d['fast3.9'][c]))
        elif c in d['b.4']:R.append((c,f,(d['b.4'][c]+d['hyb.23'][c])/2-(ref[c]+fa[c])/2))
    print(len(R));cl=lambda x:max(-.5,min(.5,x))
    for name in ('K','KN','share','M','act','viol'):
        v=sorted(R,key=lambda r:r[1][name]);q=len(v)//8;print(name.ljust(6),' '.join('%.2f:%+.3f'%(v[i][1][name],st.mean(cl(r[2]) for r in v[i:i+q])) for i in range(0,q*8,q)))
    print('grid: gain by K/N (rows) and expected broken rules per agent (cols)')
    ce=[-1,.001,.02,.05,.1,.2,9]
    for lo_,hi_ in ((0,.1),(.1,.2),(.2,.3),(.3,.4),(.4,.55),(.55,1.1)):
        print(f'{lo_:.2f}-{hi_:.2f}',' | '.join('%6s'%('%+.3f'%st.mean(z) if z else '')+'(%2d)'%len(z) for z in ([cl(r[2]) for r in R if lo_<=r[1]['KN']<hi_ and ce[j]<r[1]['viol']<=ce[j+1]] for j in range(len(ce)-1))))

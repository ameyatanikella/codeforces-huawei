import sys,json,collections,math
def load(out):
    cf=json.load(open(out+'.cfg'));names=list(cf['factors'])+list(cf['toggles']);R=[]
    for l in open(out+'.jsonl'):
        c,s,y,t,z=json.loads(l)
        if y>0:R.append((c,c.split('/')[1][:3],y,t,z))
        else:R.append((c,c.split('/')[1][:3],None,t,z))
    return cf,names,R
def analyse(out,fams=None,show=40):
    cf,names,R=load(out);bad=sum(r[2] is None for r in R);R=[r for r in R if r[2] is not None and (not fams or r[1] in fams)]
    by=collections.defaultdict(list)
    for r in R:by[r[0]].append(r)
    F=collections.defaultdict(list)
    for c,v in by.items():
        P=[r[2] for r in v if r[3]=='P']
        if len(P)<3:continue
        m=sum(P)/len(P)
        for r in v:F[r[1]].append((r[2]-m,r[3],r[4]))
    mean=lambda v:sum(v)/len(v)
    tot={}
    for t in 'OC':
        s=vv=0
        for f,v in F.items():
            a=[e for e,g,_ in v if g==t]
            if len(a)>1:s+=mean(a);vv+=sum((x-mean(a))**2 for x in a)/(len(a)-1)/len(a)
        tot[t]=(s,vv**.5)
    print(f'{out}: runs {len(R)} invalid {bad}; Crowd {tot["O"][0]:+.3f}±{tot["O"][1]:.3f}, centre {tot["C"][0]:+.3f}±{tot["C"][1]:.3f} versus the perturbed average -> centre minus Crowd {tot["C"][0]-tot["O"][0]:+.3f}±{(tot["O"][1]**2+tot["C"][1]**2)**.5:.3f}')
    rows=[]
    for k,n in enumerate(names):
        lo=hi=vl=vh=0
        for f,v in F.items():
            g={x:[e for e,t,z in v if t=='P' and z[k]==x] for x in '-0+'}
            s2=mean([e*e for e,t,_ in v if t=='P'])
            if not g['0']:continue
            for x in '-+':
                if g[x]:
                    d=mean(g[x])-mean(g['0']);w=s2*(1/len(g[x])+1/len(g['0']))
                    if x=='-':lo+=d;vl+=w
                    else:hi+=d;vh+=w
        rows.append((n,lo,vl**.5,hi,vh**.5))
    return cf,names,F,rows
if __name__=='__main__':
    fams=sys.argv[2].split(',') if len(sys.argv)>2 else None
    cf,names,F,rows=analyse(sys.argv[1],fams)
    lev={**{k:v for k,v in cf['factors'].items()},**{k:[None,v[0],v[1]] for k,v in cf['toggles'].items()}}
    key=lambda r:-max(abs(r[1])/(r[2] or 9),abs(r[3])/(r[4] or 9),abs(r[3]-r[1])/((r[2]**2+r[4]**2)**.5 or 9))
    print('setting (low|centre|high): change at low, change at high, per 25 tests')
    for n,l,sl,h,sh in sorted(rows,key=key)[:int(sys.argv[3]) if len(sys.argv)>3 else 30]:
        a,b,c=lev[n];print(f'{n:9s} {a if a is not None else "":>7} |{b:g}|{c:g}'.ljust(34),(f'{l:+.3f}±{sl:.3f}' if sl else ' '*12),f'{h:+.3f}±{sh:.3f}',f' slope t {(h-l)/((sl*sl+sh*sh)**.5 or 1):+.1f}' if sl else f' t {h/(sh or 1):+.1f}')

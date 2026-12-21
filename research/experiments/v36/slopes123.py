"""Honest held-out direction predictions for the original antithetic experiment."""
from contrasts import names,D,root,vec,diff,reverse,middle,dot
from pathlib import Path
import statistics as st,math,csv,collections as co
from landscape import features
from designb import assign, random

def fmt(x): return f'{x:.5f}'
def cases():
    dirs=[D/r/n for r in ("world36442","axes36442") for n in ("block","ind","risk","mix","tight","budget","gain","hazard","roles","ties")]
    shifted={f.stem:f for d in dirs for f in d.glob("*.in")}
    assert len(shifted)==70
    data=co.defaultdict(dict)
    for r in csv.DictReader(open('dynamics1.csv')):
        assert r["valid"]=="1";data[r["file"]][r["arm"]]=r
    assert len(data)==370
    rng=random.Random(36957891)
    for file,rows in data.items():
        assert len(rows)==21
        hold=file in shifted
        path=shifted[file] if hold else D/file.split('_')[0]/(file+'.in')
        fields=features(path)
        n=int(path.open().readline().split()[0])
        group=file.split('_')[0] if hold else file.split('_')[1]
        X=[fields[k]for k in ("size","tight","degree","charge","affinity")]
        pairs=[]
        design=assign(rng)
        assert set(design)==set(rows),file
        for arm in design[5::2]:
            z=vec(arm);fixed=reverse(arm)
            score,*terms=[v*.5 for v in diff(rows[arm],rows[fixed])]
            pairs.append((z,score,terms))
        assert len(pairs)==8
        yield (file,hold,group,n,X,pairs)

def clip(x,a):return max(-a,min(x,a))
def fit(data):
    p=len(data[0][4]);m=len(names)
    x0=[st.fmean(r[4][j]for r in data)for j in range(p)]
    sd=[max(1.e-10,st.pstdev(r[4][j]for r in data))for j in range(p)]
    def scale(x):
        return [1.]+[clip((a-b)/c,2)for a,b,c in zip(x,x0,sd)]
    val=[[0.]*(p+1)for _ in range(m)]
    info=[[0.]*(p+1)for _ in range(m)]
    for _,_,_,_,x,pairs in data:
        z=scale(x)
        for action,y,_ in pairs:
            for j,d in enumerate(action):
                if not d:continue
                for k,f in enumerate(z):
                    val[j][k]+=f*d*clip(y,.60);info[j][k]+=f*f
    W=[[v*(.24 if k else 1.)/max(a,10.)for k,(v,a) in enumerate(zip(row,info[i]))]for i,row in enumerate(val)]
    def predict(x):
        z=scale(x)
        return [[r[0]for r in W],[dot(z,r)for r in W]]
    return predict,W,x0,sd

def evaluate(c):
    fit_pool=[r for r in c if r[3]>=50 and not r[1]]
    groups=sorted({r[2]for r in c if not r[1]})
    predictions=[]
    for g in groups+["external"]:
        draw=[r for r in fit_pool if r[2]!=g]
        pred,W,mu,sd=fit(draw)
        if g=="external":
            with open("cfstat/paired_slopes.csv","w",newline="")as f:
                w=csv.writer(f);w.writerow(["variable","slope","size","tight","degree","charge","affinity"])
                w.writerow(["mean","",*mu]);w.writerow(["sd","",*sd])
                for k,v in zip(names,W):w.writerow([k,*v])
        for file,hold,group,n,x,pairs in c:
            if (hold and g!='external') or (not hold and group!=g):continue
            a,b=pred(x)
            for i,(z,y,terms) in enumerate(pairs):
                t=dot(z,a);u=dot(z,b)
                xs=1 if t>0 else -1 if t<0 else 0
                ys=1 if u>0 else -1 if u<0 else 0
                rr=clip(y,.6)
                costs=[q*ys for q in terms]
                predictions.append(dict(file=file,group=group,hold=int(hold),n=n,block=i,active=sum(bool(q)for q in z),
                   common=t,adapt=u,observed=y,value0=xs*y,value1=ys*y,effect=(ys-xs)*y,
                   sq0=(t-rr)**2,sq1=(u-rr)**2,reduction=(t-rr)**2-(u-rr)**2,
                   robust=(ys-xs)*rr,changed=int(xs!=ys),gain=costs[0],cost=costs[1],risk=costs[2]))
    assert len(predictions)==2960
    with open("cfstat/paired_policy.csv","w",newline="")as f:
        w=csv.DictWriter(f,list(predictions[0]));w.writeheader();w.writerows(predictions)
    return predictions

def groupmean(rows,key):
    d=co.defaultdict(list)
    for r in rows:d[r["group"]].append(r[key])
    overall=st.fmean(r[key]for r in rows)
    v=sum((sum(x)-overall*len(x))**2 for x in d.values())
    return overall,math.sqrt(v*len(d)/(len(d)-1))/len(rows)

def report(raw):
    print('domain block pairs decisive changed win0 win1 value0 value1 change SE clipped SE reduction SE')
    summary=[]
    for test in [0,1]:
        for block in [-1,0,1,2,3,4]:
            rows=[r for r in raw if r["hold"]==test and (block<0 or min(4,r["block"])==block)]
            meaningful=[r for r in rows if abs(r['observed'])>1.e-9]
            basic=dict(test=test,block=block,pairs=len(rows),decisive=len(meaningful),changed=st.fmean(r['changed'] for r in rows))
            for j in [0,1]:basic['win'+str(j)]=st.fmean(r["value"+str(j)]>0 for r in meaningful)
            for key in ["value0","value1","effect","robust","reduction","gain","cost","risk","sq0","sq1"]:
                x,se=groupmean(rows,key);basic[key]=x
                if key not in ('value0','value1'):basic[key+'_se']=se
            summary.append(basic)
            if block==-1 or not test:print(*[round(x,5)for x in list(basic.values())[:15]])
    with open("cfstat/paired_policy_eval.csv","w",newline="")as f:
        w=csv.DictWriter(f,list(summary[0]));w.writeheader();w.writerows(summary)

if __name__=='__main__':report(evaluate(list(cases())))

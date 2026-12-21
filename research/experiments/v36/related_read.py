"""Match each archived change to every treatment and hold out whole size families."""
import csv, random, statistics as st, collections as co
from pathlib import Path

def read():
    d=co.defaultdict(dict)
    for r in csv.DictReader(open('related116.csv')):
        i=(r['file'],r['left'],r['right'],r['gain'],r['freq'],r['weak'],r['span'])
        a=r['arm'].split(':')[0]
        while i in d[a]:i=(*i,1)
        d[a][i]=r
    assert all(set(d[a])==set(d['ordinary']) for a in d)
    assert len(d['ordinary'])==646
    return d

def key(label):
    return int(label[0].split('_')[1])

def stats(k,data,ids):
    vals=[r for i,r in data[k].items()if key(i)in ids]
    tot=sum(float(r['gain']) for r in vals)
    def score(f):return sum(float(r['gain'])*f(r) for r in vals)/tot
    def prop(r,c):return float(r[c])/float(r['draws'])
    return dict(arm=k,n=len(vals),gain=tot,region=score(lambda r:prop(r,'region')),
           covered=score(lambda r:prop(r,'possible')),admitted=score(lambda r:prop(r,'valid')),
           p100=score(lambda r:1-(1-prop(r,'valid'))**100),
           possible100=score(lambda r:1-(1-prop(r,'possible'))**100),
           any=score(lambda r:float(r['valid'])>0))

def study():
    data=read()
    ids=sorted({key(i)for i in data['ordinary']});random.Random(129037).shuffle(ids)
    train=ids[:len(ids)//2];test=ids[len(ids)//2:]
    print('train',train,'test',test)
    all=[]
    for label,g in [('train',train),('test',test),('all',ids)]:
        v=[dict(sample=label,**stats(k,data,g))for k in data]
        all.extend(v)
        if label=='train':chosen=max((r for r in v if r['arm']not in ('ordinary','dense','denseb')),key=lambda r:r['p100'])['arm']
        for r in v:
            if label=='all' or r['arm'] in (chosen,'ordinary','balanced','dense','denseb'):
                print(label,r['arm'],r['n'],*[round(r[k],5) for k in ('region','covered','admitted','p100','possible100','any')])
    print('selected',chosen)
    for arm,ref in [(chosen,'ordinary'),('balanced','ordinary'),('denseb','dense')]:
        diff=[stats(arm,data,[i])['p100']-stats(ref,data,[i])['p100']for i in test]
        print('held by profile',arm,ref,round(st.mean(diff),6),round(st.stdev(diff)/len(diff)**.5,6),sum(x>1.e-10 for x in diff),sum(x< -1.e-10 for x in diff))
    with Path('cfstat/related116_summary.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,list(all[0]));w.writeheader();w.writerows(all)
if __name__=='__main__':study()

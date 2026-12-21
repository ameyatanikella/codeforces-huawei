from panel import *
def offline(arm,tag,path,orders,col,**kwargs):
    run=b/tag;run.mkdir(exist_ok=True)
    files=sorted(Path(path).glob('*.in'))
    def probe(f):
        raw=b/orders/(f.stem+'.'+str(col)+'.out')
        if not raw.exists():return []
        old,_=score(b/'scorer',f,raw)
        assert old['valid']=='yes'
        out=run/(f.stem+'.out')
        log=run/(f.stem+'.log')
        with open(f) as inp,open(out,'w')as dest,open(log,'w')as err:
            sp=subprocess.run([b/arm],env=os.environ|kwargs|dict(ORDER=str(raw)),stdin=inp,stdout=dest,stderr=err)
            if sp.returncode:raise ValueError(f.stem,sp.returncode,log.read_text()[-500:])
        new,_=score(b/'scorer',f,out)
        assert new['valid']=='yes'
        q=float(new['points'])-float(old['points'])
        assert q>=-1e-9
        return [f.stem,old['points'],new['points'],q]
    with ThreadPoolExecutor(3) as ex:
        rows=[r for r in ex.map(probe,files) if r]
    with (d/(tag+'.csv')).open('w') as of:
        w=csv.writer(of);w.writerow(['name','old','new','gain']);w.writerows(rows)
    g=[r[3] for r in rows]
    print(tag,len(g),'gains',sum(x>1e-9 for x in g),'total per25',round(st.mean(g)*25,6),'max',round(max(g),6))
if __name__=='__main__':offline(*sys.argv[1:6],**dict(k.split('=')for k in sys.argv[6:]))

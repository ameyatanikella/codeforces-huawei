from panel import *
def frozen(arm,tag,params,archive='walk',inputs='dev'):
 h=Path(inputs) if '/' in inputs else b/inputs
 files=sorted((b/archive).glob('*.seq'));assert files
 out=b/tag;out.mkdir(exist_ok=True)
 for i,q in enumerate(params):
    cfg=dict(k.split('=') for k in q.split(','))
    def one(archivefile):
        name=archivefile.name.split('.')[0]
        f=h/(name+'.in');dest=out/(name+'.'+str(i)+'.out');err=dest.with_suffix('.log')
        with open(f)as inp,open(dest,'w')as o,open(err,'w')as log:
            code=subprocess.run([b/arm],env=os.environ|cfg|dict(SEQ=str(archivefile)),stdin=inp,stdout=o,stderr=log)
        assert code.returncode==0,(code.returncode,str(archivefile),err.read_text()[-300:])
        scr,_=score(b/'scorer',f,dest)
        lines=err.read_text().splitlines()
        prior,post,end,initial,best,elapsed=map(float,lines[-1].split()[1:])
        assert scr['valid']=='yes' and abs(float(scr['points'])-best)<1.e-7 and best>=initial-1e-10
        return [name,q,prior,post,end,initial,best,best-initial,elapsed,lines[-2]]
    with ThreadPoolExecutor(5)as pool:rows=list(pool.map(one,files))
    with open(d/(tag+'.csv'),'w' if not i else 'a')as f:
        w=csv.writer(f)
        if not i:w.writerow(['name','settings','prior','post','end','initial','best','delta','elapsed','stats'])
        w.writerows(rows)
    g=[t[7]for t in rows];ts=[t[8]for t in rows]
    print(tag,q,'n',len(rows),'wins',sum(d>1e-9 for d in g),'vs start %.4f max %.4f mean s %.5f vs original finish %.4f'%(sum(g)*.5,max(g),st.mean(ts),sum(t[6]-t[4]for t in rows)*.5),flush=True)
if __name__=='__main__':frozen(sys.argv[1],sys.argv[2],sys.argv[3:])

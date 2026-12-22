"""ab.py TAG WORKERS SEEDS CASEGLOB[,GLOB] 'name|bin|TL' ... ; paired runs, results in runs/TAG.csv"""
import sys,os,glob,csv,re,subprocess as sp,tempfile,collections,math,statistics as st
from concurrent.futures import ThreadPoolExecutor
R='/Users/ameya/Downloads/files/';C=R+'bin/cf_local/cases/';H=os.path.dirname(os.path.abspath(__file__))+'/'
def report(tag):
    d=collections.defaultdict(dict);arms=[]
    for c,a,s,p in list(csv.reader(open(H+'runs/'+tag+'.csv'))):
        if a not in arms: arms.append(a)
        d[a][c,s]=float(p)
    ref=arms[0];fam=lambda k:os.path.basename(k[0])[:3]
    fams=sorted({fam(k) for k in d[ref]})
    print('|fam|'+'|'.join(arms[1:])+'|\n|-'*1+'|-'*len(arms)+'|');T={}
    for f in fams:
        row=[]
        for a in arms[1:]:
            by=collections.defaultdict(list)
            for k in d[ref]:
                if fam(k)==f and k in d[a]: by[k[0]].append(d[a][k]-d[ref][k])
            m=[st.mean(v) for v in by.values()]
            if not m: row.append('');continue
            se=st.stdev(m)/len(m)**.5 if len(m)>1 else float('nan')
            T.setdefault(a,[]).append((st.mean(m),se));row.append(f'{st.mean(m):+.4f}')
        print('|'+f+'|'+'|'.join(row)+'|')
    print('|sum|'+'|'.join(f"{sum(x for x,_ in T[a]):+.3f}±{sum(e*e for _,e in T[a])**.5:.3f}" for a in arms[1:])+'|')
if __name__=='__main__':
    if len(sys.argv)==2: report(sys.argv[1]);sys.exit()
    tag,W,S,gl,*arms=sys.argv[1:];os.makedirs(H+'runs',exist_ok=True)
    cases=[c for g in gl.split(',') for c in sorted(glob.glob(C+g))];arms=[a.split('|') for a in arms]
    jobs=[(c,a,s) for s in range(int(S)) for c in cases for a in arms]
    def run(j):
        c,(n,b,tl,*ev),s=j;e=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=str(12345+911*s));e.update(x.split('=') for x in ev)
        with tempfile.NamedTemporaryFile(suffix='.out') as t:
            t.write(sp.run([H+b],stdin=open(c),capture_output=True,env=e).stdout);t.flush()
            q=sp.run([R+'bin/scorer',c,t.name],capture_output=True,text=True).stdout
        m=re.search(r'points: (\S+)',q);return c[len(C):],n,s,float(m[1]) if m and 'valid: yes' in q else -1.
    with open(H+'runs/'+tag+'.csv','w') as h,ThreadPoolExecutor(int(W)) as ex:
        w=csv.writer(h)
        for r in ex.map(run,jobs): w.writerow(r);h.flush()
    report(tag)

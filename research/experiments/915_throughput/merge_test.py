import subprocess as sp,os,re,glob,sys
from concurrent.futures import ThreadPoolExecutor
S='/private/tmp/claude-501/s/648241982013/scratchpad/m_'
cs=[f for p in sys.argv[2].split(',') for f in glob.glob(f'/Users/ameya/Downloads/files/bin/cf_local/cases/riffle6915/{p}_s0{sys.argv[1]}*.in')]
def go(f,name,tl,seed,**e):
    o=S+os.path.basename(f)[:-3]+'_'+name
    if not os.path.exists(o) or name.startswith('M'):
        p=sp.run(['./donor'],stdin=open(f),capture_output=True,env=dict(os.environ,ROUTE_TL=str(tl),ROUTE_RNG=str(seed),**e));open(o,'wb').write(p.stdout)
    return float(re.search(r'points: (\S+)',sp.run(['/Users/ameya/Downloads/files/bin/scorer',f,o],capture_output=True,text=True).stdout)[1]),o
def case(f):
    r={}
    k=12
    d=[go(f,f'd{i}',.5,100+i) for i in range(k)]
    files=','.join(o for _,o in d)
    r['best12x.5']=max(x for x,_ in d); r['mean.5']=sum(x for x,_ in d)/k
    for fr in ('0.3','0.45','0.6'):
        r['M'+fr]=sum(go(f,f'M{fr}_{q}',2,q,DONORS=files,FR0=fr,FREEZE='0.8')[0] for q in (1,2))/2
    r['L8']=sum(go(f,f'L8_{q}',8,q)[0] for q in (1,2))/2
    r['L1']=sum(go(f,f'L1_{q}',1,q)[0] for q in (1,2,3,4))/4
    return os.path.basename(f)[:3],r
tot={}
with ThreadPoolExecutor(6) as P:
    for c,r in P.map(case,cs):
        print(c,' '.join(f'{k}:{v-r["L1"]:+.3f}' for k,v in r.items()),flush=True)
        for k,v in r.items(): tot[k]=tot.get(k,0)+v-r['L1']
print('SUM',' '.join(f'{k}:{v:+.3f}' for k,v in tot.items()))

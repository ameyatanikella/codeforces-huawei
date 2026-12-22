import sys,glob,re,os,subprocess as sp,random
from concurrent.futures import ThreadPoolExecutor
C='/Users/ameya/Downloads/files/bin/cf_local/cases/';S='/private/tmp/claude-501/s/648241982013/scratchpad/';SC=S+'corr/';os.makedirs(SC,exist_ok=True)
def tok(f):return open(f).read().split()
def restrict(case,route,W,out):
    t=tok(case);N=int(t[0]);p=[int(x)-1 for x in tok(route)];pos={v:k for k,v in enumerate(p)}
    b=len(t)-2*N;w=[]
    for i in range(N):
        l,h=int(t[b+2*i])-1,int(t[b+2*i+1])-1;l=max(l,pos[i]-W);h=min(h,pos[i]+W);w+=[str(l+1),str(h+1)]
    open(out,'w').write(' '.join(t[:b])+'\n'+' '.join(w)+'\n')
def pts(case,o):
    s=sp.run(['/Users/ameya/Downloads/files/bin/scorer',case,o],capture_output=True,text=True).stdout
    m=re.search(r'points: (\S+)',s);return float(m[1]) if m and 'valid: yes' in s else -1.
def run(case,inp,seed,tl,bin='./crowd_i',env={}):
    o=SC+f'o{random.randrange(10**12)}.out';e=dict(os.environ,ROUTE_TL=str(tl),ROUTE_RNG=str(seed),**env)
    open(o,'wb').write(sp.run([bin],stdin=open(inp),capture_output=True,env=e).stdout);y=pts(case,o);return y,o
if __name__=='__main__':
    fam=sys.argv[1].split(',');Ws=[int(x) for x in sys.argv[2].split(',')];ns=int(sys.argv[3]);nw=int(sys.argv[4]);TL=sys.argv[5] if len(sys.argv)>5 else '1.1'
    jobs=[];ref={}
    for c in fam:
        f=glob.glob(C+'relay1_fresh/'+c+'_s00*')[0];b=os.path.basename(f)[:-3]
        r=[(pts(f,o),o) for o in glob.glob(S+'*_'+b+'_*.out') if re.match(r'(int1|deep64|knob8)_',os.path.basename(o))]
        r.sort();ref[c]=(r[-1][0],r[len(r)//2][0],r[0][0])
        for tag,(y,o) in (('best',r[-1]),('mid',r[len(r)//2]),('worst',r[0])):
            for W in Ws:
                q=SC+f'{b}_{tag}_{W}.in';restrict(f,o,W,q);jobs+=[(c,tag,W,f,q,s) for s in range(ns)]
    with ThreadPoolExecutor(nw) as ex: R=list(ex.map(lambda j:run(j[3],j[4],j[5]+100,TL)[0],jobs))
    d={}
    for j,y in zip(jobs,R): d.setdefault((j[0],j[1],j[2]),[]).append(y)
    for c in fam:
        print(c,'reference best/mid/worst %.3f %.3f %.3f'%ref[c])
        for t in ('best','mid','worst'): print('  around',t,' '.join(f"W{W}: {sum(d[c,t,W])/ns:.3f} (max {max(d[c,t,W]):.3f})" for W in Ws))

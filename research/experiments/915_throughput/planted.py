import sys,json,subprocess as sp,re
sys.path.insert(0,'/Users/ameya/Downloads/files/research/tools')
import cfbench.families as fam
from zgen import K,P
S='/private/tmp/claude-501/s/648241982013/scratchpad/'
def score(f,o):
    q=sp.run(['/Users/ameya/Downloads/files/bin/scorer',f,o],capture_output=True,text=True).stdout;m=re.search(r'points: (\S+)',q);return ('valid: yes' in q),float(m[1]) if m else 0
for kind,i in (('z10',0),('z10',1),('z23',0),('z23t',1),('z10g',0),('z23s',0)):
    t,x=K[kind];n=P[t]['n'];p=P[t]['params']|x;seed=31
    txt=wit=None
    for j in range(20):
        try:txt,wit,facts=fam.made(n,seed*1000+i*37+j,p);break
        except ValueError:pass
    f=f'/Users/ameya/Downloads/files/bin/cf_local/cases/zT/{kind}_{i}_N{n}.in'
    same=open(f).read()==txt
    # hidden route with the same small shuffles the planted links use is not returned, only the witness; score it
    open(S+'w.out','w').write(' '.join(str(v+1) for v in wit));print(kind,i,'same file',same,'witness',score(f,S+'w.out'),{k:v for k,v in facts.items() if k in('mean_span','arcs')})

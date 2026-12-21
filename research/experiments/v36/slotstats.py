import itertools
from factorc import analyze
import sys

def settings():
    out={}
    for i,name in enumerate(('contact','start','ranking')):
        def arm(p,k):
            z=list(p);z.insert(i,k)
            return 'sl'+''.join(map(str,z))
        out[name]=[(arm(p,1),arm(p,0)) for p in itertools.product(range(2),repeat=2)]
    out['start_and_rank']=[('sl111','sl100'),('sl011','sl000')]
    out['start_and_rank_vs_start']=[('sl111','sl110'),('sl011','sl010')]
    out['wider_start']=[('slb0','sl011'),('slb2','slb1')]
    out['second']=[('slb1','sl011'),('slb2','slb0')]
    return out
if __name__=='__main__':analyze(sys.argv[1],settings())

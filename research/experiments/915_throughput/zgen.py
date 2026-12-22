"""zgen.py DIR SEED COUNT : wide cases with zero (or small) agent value and sparse high links, as the ordinary scores of tests 10 and 23 suggest"""
import sys,os,json
sys.path.insert(0,'/Users/ameya/Downloads/files/research/tools')
from cfbench.families import made
from concurrent.futures import ProcessPoolExecutor
P={p['profile']:p for p in json.load(open('/Users/ameya/Downloads/files/research/tools/cfbench/profiles.json'))['profiles']}
K={'z10':(10,dict(qmax=0)),'z23':(23,dict(qmax=0)),'z23s':(23,dict(qmax=0,gscale=.3,clus=.8,ncl=20,plant=.9)),'z23t':(23,dict(qmax=0,gexp=8,gscale=1.,clus=0,plant=.9)),
   'z10g':(10,dict(qmax=0,clus=0,gexp=8)),'z10c':(10,dict(qmax=0,plant=0,chain=0))}
def one(a):
    d,k,i,seed=a;t,x=K[k];n=P[t]['n'];p=P[t]['params']|x
    for j in range(20):
        try:s=made(n,seed*1000+i*37+j,p)[0];break
        except ValueError:pass
    open(f'{d}/{k}_{i}_N{n}.in','w').write(s);return k
if __name__=='__main__':
    d=sys.argv[1];os.makedirs(d,exist_ok=True)
    with ProcessPoolExecutor(8) as ex:print(len(list(ex.map(one,[(d,k,i,int(sys.argv[2])) for k in K for i in range(int(sys.argv[3]))]))),'cases')

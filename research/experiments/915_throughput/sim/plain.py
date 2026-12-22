"""plain.py DIR SEED : plain random cases, six kinds x 3 siblings"""
import sys,os
sys.path.insert(0,'/Users/ameya/Downloads/files/research/tools')
from cfbench.families import made
from concurrent.futures import ProcessPoolExecutor
B=dict(L0=2000,anti=0,bmode=0,chain=0,clus=0,edges=1,gexp=1,gscale=1,hnoise=99,ncl=8,omax=3000,omu=6.5,otail=0,pin=200,pinlog=0,plant=0,pout=200,qmax=100,rcorr=0,rmax=1,slack=1.3,smooth=0,span=0,win=.45)
K=dict(basic=(497,{}),small=(335,{}),sparse=(406,dict(gexp=3)),tightwin=(497,dict(win=.12)),dense=(450,dict(edges=8)),tightcost=(406,dict(hnoise=.5,slack=1.08)))
def one(a):
    d,k,i,seed=a;n,p=K[k];open(f'{d}/{k}_s{i:02d}_N{n}.in','w').write(made(n,seed*100+i,B|p)[0]);return k
if __name__=='__main__':
    d=sys.argv[1];os.makedirs(d,exist_ok=True)
    with ProcessPoolExecutor(6) as ex:print(len(list(ex.map(one,[(d,k,i,int(sys.argv[2])) for k in K for i in range(3)]))),'cases')

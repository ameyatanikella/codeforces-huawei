from common import *
def lattice(s):
 return sub(s,' int size=3840;', (d/'lattice.inc').read_text()+' int size=3840;')
if __name__=='__main__':
 import replay
 replay.b=b
 replay.base=lambda:lattice(base())
 replay.build('','laws','''
 PREFN.assign(N,0);initQ(6);
 int orig=net.n;
 int sample=atoi(envs("SAMPLE","1280"));
 for(int i=0;i<sample;i++)copy_n(net.p[int(ll(i)*orig/sample)],N,net.p[i]);
 net.n=sample;
 int lag=atoi(envs("LAG","0"));
 if(lag)net.extend(lag,2,atoi(envs("STYLE","0")));
 net.solve(s,elapsed()+10);
 ''')

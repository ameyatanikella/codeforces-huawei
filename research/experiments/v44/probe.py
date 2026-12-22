"""Rebuild a private speed check from the published v38 source with generated data."""
from pathlib import Path
import sys
def checksum(t):
 h=0
 for c in t:h=(h*31+ord(c))%2**32
 return h
head='''int main(){T_START=chrono::steady_clock::now();CPU_START=clock();RNG gen(6182166171ULL),rng(393722975271ULL);N=497;L0=2000;succ.resize(N);pred.resize(N);lo.resize(N);hi.resize(N);O.resize(N);PIN.resize(N);POUT.resize(N);SR.resize(N*N);vector<int>route(N);iota(route.begin(),route.end(),0);for(int i=0;i<N;i++){Qsum+=.001*gen.range(100001);O[i]=5+gen.range(3100);PIN[i]=1+gen.range(200);POUT[i]=1+gen.range(200);int w=gen.range(337);lo[i]=max(0,i-gen.range(1+w));hi[i]=min(N-1,i+gen.range(1+w));if(i&&gen.range(5)){int x=gen.range(i);pred[i].push_back(x);succ[x].push_back(i);}for(int j=0;j<N;j++)if(j!=i){unsigned g=gen.range(100001),r=gen.range(1001);if(i+1==j&&gen.range(2))g=90000+gen.range(10001),r=gen.range(25);SR[i*N+j]=g|(r<<17);}}B=fullCost(route)*116/100;'''
tail='''State s;s.init(route);offerBest(s);double u=processCPU(),w=elapsed();anneal(s,rng,2.62,.7);unsigned h=0;for(int v:BEST.p)h=h*65599u+v;printf(" h=%08x cpu=%.6f wall=%.6f total=%.6f",h,processCPU()-u,elapsed()-w,elapsed());}'''
def build(t):
 assert checksum(t)==695045139
 s=t[:t.index('Zc main()')]+head+t[t.index('U=Qsum+100.0*'):t.index('makeCandidates();Zg<pair')+len('makeCandidates();')]+tail
 s=s.replace('Za frac=(t-start)*invDur;fraction=frac;', 'if(iters>=3145728)break;Za frac=iters/3145728.;fraction=frac;')
 s=s.replace('closeWindows();Yf BADN=0;', 'closeWindows();Yf BADN=0;printf("Work=%ld accepted=%ld",iters,accepted);')
 return s
if __name__=='__main__':
 s=build(Path('versions/compact/v38_original.cpp').read_text().rstrip())
 print(len(s),checksum(s));Path('bin/v44_study/probe.cpp').write_text(s)

from common import *
gen="""int trialType=1;int reads=scanf("%d",&trialType);N=465;RNG sim(67893439);lo.resize(N);hi.resize(N);jq.resize(N);m6.resize(N);he.resize(N);L0=3500;ll priorTokens=0;for(int i=0;i<N;i++){jq[i]=100+sim.qi(2001);m6[i]=200+sim.qi(1800);he[i]=100+sim.qi(5300);vv+=jq[i]*L0+he[i]*m6[i];kw+=20+sim.qi(56);B+=priorTokens*jq[i];priorTokens+=he[i];lo[i]=0;hi[i]=N-1;}B=(B+vv)*11/10;SR.resize(N*N);for(int i=0;i<N*N;i++){int gainx=sim.qi(100001),riskx=sim.qi(1001);SR[i]=gainx+(riskx<<17);}xz.resize(N);zv.resize(N);int M=trialType==2?4*N:trialType?N:0;for(int i=0;i<M;i++){int x=sim.qi(N),y=sim.qi(N);if(x==y)continue;if(x>y)swap(x,y);if(find(xz[x].begin(),xz[x].end(),y)==xz[x].end()){xz[x].push_back(y);zv[y].push_back(x);}}if(trialType)for(int i=0;i<N;i++){if(trialType==1&&sim.qi(3)==0)continue;int spanx=1+sim.qi(trialType==2?93:270);lo[i]=max(0,i-sim.qi(spanx));hi[i]=min(N-1,i+sim.qi(spanx));}"""
def make():
 z=Path('versions/compact/pathlk07.cpp').read_text().strip()
 z=z[:z.index('bz();N=')]+gen+z[z.index('h0=kw+100.'):]
 z=z.replace('pn.f3();kq();qm(s);','printf("steps %ld accepted %ld ",ze,z6);pn.f3();kq();qm(s);')
 z=z[:z.index('c9(kh,qu,TL*')]+'''printf("init %.4f %.6f ",elapsed(),100*exp(xl)/h0);c9(kh,qu,TL*pl,.7);printf("end %.4f score %.8f valid %d",elapsed(),100*exp(xl)/h0,int(q0(xh.p)&&zq(xh.p)<=B));}}return 0;}'''
 return z
if __name__=='__main__':
 z=make()
 print(len(z),z.count('{')-z.count('}'),flush=True)
 write('lkspeed',z)

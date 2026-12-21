from replay import *
from branch import counts
def source(config=None):
 src=(d/'quench.inc').read_text()
 par=dict(WIDTH=6,DEPTH=2,BURDEN=1.7,RANK=.13,BIAS=8,STEPS=15,KICK=2,LOCK=5)
 names=''
 for k,v in par.items():
    name='A'+k
    if config is None:
     typ='int'if type(v)is int else 'double'
     names+='static const '+typ+' '+name+'='+('atoi' if typ=='int' else 'atof')+'(envs("A_'+k+'","'+str(v)+'"));\n'
    else:name=str(config.get(k,v))
    src=src.replace(k,name)
 return names+src
main=r'''
 static Patch44 h;
 WindowPenalty win;fill_n(win.multiplier,N,4);win.init(s);
 QG_EST=Qsum+s.G;toll=.15;slotPrices();edgePrices(s.invQG);makeCandidates();prepareIncoming();
 initQ(6);
 for(double& z:shock)z=-log(-log((rng.range(1048576)+.5)/1048576.));
 double scale=.001+38*s.invQG;
 for(int it=0;it<rep;it++){
  if(!(it&63)){
   for(int j=0;j<N;j++){
    BESTV[j]=-1e9;
    for(int c:preferred[j])BESTV[j]=max(BESTV[j],sv(j,c)*s.invQG-0.002*rv(j,c)-gammaX*bid[c]);
    rerank(s,j);
   }
   refreshBad(s);
  }
  double ht=atof(envs("A_TEMP",".18")),wp=atof(envs("A_PEN",".04"));
  if(h.tryIt(s,win,rng,1,wp*scale,ht*scale,0)){
   if(!validOrder(s.p)||abs(scoreF(s.p)-s.F())>1e-10||fullCost(s.p)!=s.cost)return 6;
  }
 }
 fprintf(stderr,"patch %d %d %d %d\n",h.total,h.destroyed,h.changed,h.improvements);
'''
if __name__=='__main__':build(source(),'quench',main)

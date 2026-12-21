"""Synthetic CPU and throughput trial for Codeforces Custom Invocation.
Mode 0 free, 1 mixed, 2 narrow, 3 wide sparse, 4 wide independent.
Only the profile invocation uses this file."""
from meter2 import publish,timed
from frost import frost,vireo
from petrel import trim_compile
def source():
 z=timed(frost(trim_compile(vireo())),'meter')
 z=z[:z.index(' void audit(const State&')]+z[z.index(' RNG alt{2692055};'):]
 z=z[:z.index('  fprintf(stderr,"frost ')]+z[z.index('  if(n>1){',z.index('  fprintf(stderr,"frost ')):]
 z=z.replace(' if(frost.mode&16)frost.audit(s,w,m);','').replace(' if(frost.mode&16)frost.classify(w,m,diff);','')
 z=z.replace('method=mode=atoi(envs("MODE","0"));','method=mode=8;')
 z=z.replace('fprintf(stderr,"glaze %d",n);','printf("steps %ld ac %ld timing %d",it,ok,n);')
 z=z.replace('fprintf(stderr," %.3f %.3f",a,b);','printf(" %.2f %.2f",a,b);')
 z=z.replace('   anneal(cur,rng,TL*cutoff,.7);','   chronicle.active=mobility>.26*N*N&&M<2*N;anneal(cur,rng,TL*cutoff,.7);')
 z=z.replace('int M=modeCF==2?4*N:modeCF?N:0;', 'int M=modeCF==2?4*N:modeCF==3?N/5:modeCF==4?0:modeCF?N:0;')
 z=z.replace('int z=1+sim.range(modeCF==2?93:270);','int z=modeCF>=3?360:1+sim.range(modeCF==2?93:270);')
 z=z[:z.index('   printf("T %.4f')]+'''   printf(" pts %.6f ok %d\\n",100*exp(BEST_F)/U,int(validOrder(BEST.p)&&fullCost(BEST.p)<=B));
   return 0;
}
'''
 for k in ('frost.step','frost.show','chronicle.active=mobility','"meter p%','method=mode=8','timing %d'):assert k in z,k
 assert 'frost.audit' not in z and z.count('{')==z.count('}')
 return z
if __name__=='__main__':publish('meter3',source())

from falcon import *
def heat(z):
 z=z.replace('static void makeCandidates(){', (d/'flint.inc').read_text()+'\nstatic void makeCandidates(){')
 z=z.replace(' const double curve=0.11,', ' flint.init();double updateHeat=.0;\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=adjustAt){', '''   if(soft){
    flint.sample(s,iters,frac);
    if(flint.flip!=mirrored||frac>=updateHeat){
     updateHeat=frac+.046;
     if(flint.refresh(s,frac)){
      for(int u=0;u<N;u++){
       flint.expand(u);
       rerank(s,u);fillQ(u,shortlist);
      }
      prepareIncoming();
     }
    }
   }
   if(soft&&frac>=adjustAt){''')
 z=z.replace('  int k=count++;\n  while(k&&key[k-1]<value){','  if(flint.active)value+=flint.out(u,v);\n  int k=count++;\n  while(k&&key[k-1]<value){')
 z=z.replace('double x=weight[u][v]-alpha*res[u];int t=min(11,n);','double x=weight[u][v]-alpha*res[u]+flint.incoming(u,v);int t=min(11,n);')
 z=z.replace('purse.reset();closeWindows();','flint.show(iters,accepted);purse.reset();closeWindows();')
 for x in ('init','sample','refresh','expand','out','incoming','show'):assert z.count('flint.'+x+'(')==1,x
 return z
if __name__=='__main__':(b/'flint.cpp').write_text(heat(falcon()))

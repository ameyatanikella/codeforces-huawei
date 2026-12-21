from nightjar import *
def radar(z):
 z=z.replace('static void rerank(', (d/'radar.inc').read_text()+'\nstatic void rerank(')
 z=z.replace('  int k=count++;\n  while(k&&key[k-1]<value){','''  if(!(radar.mode&128)){
   double pred=radar.rank(s,u,v,false,r);
   double l=radar.mode&256?.50:radar.mode&512?.20:1.;
   value=(1.-l)*value+l*.46*pred;
  }
  int k=count++;
  while(k&&key[k-1]<value){''')
 z=z.replace('   rank[t]=x;invQ[v][t]=u;n=min(12,n+1);','   rank[t]=x;invQ[v][t]=u;n=min(12,n+1);')
 z=z.replace('  nr[v]=n;\n }\n}', '''  nr[v]=n;copy_n(invQ[v],n,radar.nb[v]);
 }
}
static void rerankInv(const State&s,int v){
 double key[12],r=1./(.001+38*min(.01,s.invQG));
 for(int i=0;i<nr[v];i++){
  int u=radar.nb[v][i];
  double q=radar.rank(s,u,v,true,r);
  int k=i;
  while(k&&key[k-1]<q){key[k]=key[k-1];invQ[v][k]=invQ[v][k-1];k--;}
  invQ[v][k]=u;key[k]=q;
 }
}''')
 z=z.replace(' const double curve=0.11',''' radar.mode=atoi(envs("MODE","0"));
 const double curve=0.11''')
 z=z.replace('    if((iters&511)==0){\n     int u=', '''    if((radar.mode&1)&&!(iters&8191))radar.intervals(s);
    if((iters&511)==0){
     int u=''')
 z=z.replace('     rerank(s,u);', '''     if(radar.mode&1024){rerankInv(s,u);rerankInv(s,(u+1)%N);}
     rerank(s,u);''')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   if(radar.mode&2048)radar.mode=frac<.48?(radar.mode|4):(radar.mode&~4);''')
 assert 'radar.rank(s,u,v,false' in z and 'static void rerankInv' in z and 'radar.intervals' in z and 'rerankInv(s,u);' in z
 return z
if __name__=='__main__':(b/'radar.cpp').write_text(radar(nightjar(swift(rook()))))

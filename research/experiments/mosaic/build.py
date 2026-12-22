from pathlib import Path
import sys
d=Path(__file__).parent
base=(d/'base.cpp').read_text()
assert base==Path('research/sources/former_names/solver_v38_original.cpp').read_text()
tag=sys.argv[1]
s=base
if tag=='circuit':
 c=(d/'circuit.inc').read_text()
 s=s.replace('static void anneal(',c+'''
static Circuits circuit;
static void anneal(''')
 s=s.replace('   double cutoff=.82;', '''   double cutoff=.82;
   if(N>=50&&!BEST.p.empty()){
    double f=BEST_F,t=elapsed();circuit.solve(cur,min(TL*.17,t+TL*.055));
    fprintf(stderr,"stage %.7f %.4f\\n",100*(exp(BEST_F)-exp(f))/U,elapsed()-t);
   }''')
 s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625,at=getenv("INWALK")?.28:2;''')
 s=s.replace('   if(soft&&dual.mode', '''   if(soft&&frac>=at&&!BEST.p.empty()){
    at+=.275;
    State b=BEST;
    double f=BEST_F,tm=elapsed();
    circuit.solve(b,min(deadline,tm+.02));
    if(BEST_F>f&&BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B){
     s=BEST;win.total=0;win.init(s);
    }
    fprintf(stderr,"stage %.7f %.4f\\n",100*(exp(BEST_F)-exp(f))/U,elapsed()-tm);
   }
   if(soft&&dual.mode''')
elif tag=='projection':
 k='    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));'
 assert k in s
 s=s.replace(k,'''    if(net.n){
      double b0=BEST_F;
      if(getenv("TWICE"))net.solve(cur,min(TL*.91,tm+TL*.048));
      int band=atoi(envs("BAND","48")),stride=atoi(envs("STRIDE","1"));
      for(int i=0;i<net.n;i+=stride){
       int start[505],tmp[505],delta=((i/stride)*13)%band;
       for(int j=0;j<=N/band+1;j++)start[j]=max(0,j*band-delta);
       for(int j=0;j<N;j++){
        int v=net.p[i][j];tmp[start[(cur.pos[v]+delta)/band]++]=v;
       }
       copy_n(tmp,N,net.p[i]);
      }
      double mid=BEST_F;
      net.solve(cur,min(TL*.957,elapsed()+TL*.055));
      fprintf(stderr,"project %.6f %.6f %.4f\\n",100*(exp(mid)-exp(b0))/U,100*(exp(BEST_F)-exp(mid))/U,elapsed()-tm);
    }''')
else:
 exec((d/(tag+'.py')).read_text())
Path('bin/mosaic/'+tag+'.cpp').write_text(s)

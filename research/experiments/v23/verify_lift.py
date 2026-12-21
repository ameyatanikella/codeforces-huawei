from pathlib import Path
s=Path('verify.cpp').read_text().replace('#include "candidate.cpp"','#include "lab.cpp"')
s=s.replace('int checks[4]', 'int lifted=0,scanned=0;int checks[4]')
s=s.replace('   for(int it=0;it<2000;it++){','''   maxBlock=10;extendC=run%3*5;exploreC=run%4*4;lenG=9;keepG=6;therm=1;baseNoise=1;
   for(auto &v:shock)v=-log(-log((g.range(1048576)+.5)/1048576.));
   for(int it=0;it<2000;it++){''')
s=s.replace('    checks[k]++;','''    if(k==0){
     State o=a;
     if(lift(o,m,wp,100.,1.,1.,g)){
      State full;full.init(o.p);assert(o.p==full.p&&o.pos==full.pos&&o.PP==full.PP&&o.PO==full.PO);
      assert(o.Gi==full.Gi&&o.Ei==full.Ei&&o.cost==full.cost);
      int d=0;
      for(int i=0;i<N;i++){
       d+=wp.distance(o.p[i],i)*4;
       for(int v:succ[o.p[i]])assert(o.pos[v]>i);
      }
      assert(d==wp.total);lifted++;
     }
     Move m2;
     if(heatBath(a,g,m2,500.,1.,.0,carry)){
      State q=a;applyMove(q,m2);State full;full.init(q.p);
      assert(q.pos==full.pos&&q.Gi==full.Gi&&q.Ei==full.Ei&&q.cost==full.cost&&precedenceBlock(a,m2));scanned++;
     }
    }
    checks[k]++;''')
s=s.replace(' printf("%d small',r''' printf("lifted %d, gap checks %d\n",lifted,scanned);
 printf("%d small''')
Path('verify_lift.cpp').write_text(s)

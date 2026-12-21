   // Rebuild everything independently after both accepted and rejected paths.
   {
    State route=a;WindowPenalty wh;
    fill_n(wh.multiplier,N,4);wh.init(route);
    RNG hr(run*12349+73);
    for(int i=0;i<600;i++){
     int at=hr.range(N);
     double grant=i%7?scal*.3:scal*4;
     State before=route;
     ll save=B;
     if(i%4==0)B=route.cost;
     INV_B=1./B;
     bool ok=hole(route,wh,at,grant,1.);
     if(ok){
      ++nHole;assert(validOrder(route.p)&&route.cost<=B);
      assert(route.F()+grant>=before.F()-1.e-10);
      State r;r.init(route.p);
      assert(route.Gi==r.Gi&&route.Ei==r.Ei&&route.cost==r.cost);
      assert(route.pos==r.pos&&route.PP==r.PP&&route.PO==r.PO);
      int changes=0;
      for(int j=0;j<N;j++){
       assert(wh.D[j]==0&&wh.weight[j]==4&&wh.LOK[j]==lo[route.p[j]]&&wh.HIK[j]==hi[route.p[j]]);
       changes+=before.p[j]!=route.p[j];
      }
      assert(changes>=2);longH+=changes>=3;
     }else{
      ++noHole;assert(route.p==before.p&&route.pos==before.pos&&route.PO==before.PO&&route.PP==before.PP);
      assert(route.Gi==before.Gi&&route.Ei==before.Ei&&route.cost==before.cost);
     }
     B=save;INV_B=1./B;
    }
   }

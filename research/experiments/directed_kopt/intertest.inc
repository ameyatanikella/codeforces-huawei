int checkMerge(){
 vector<int>a(N),b(N);
 for(int&x:a)x=readInt()-1;for(int&x:b)x=readInt()-1;
 if(!validOrder(a)||!validOrder(b))return 1;
 State first,second;first.init(a);second.init(b);
 State base=first.F()>second.F()?first:second;
 RNG r(773190173);
 auto points=[](State&s){return 100.*exp(s.F())/U;};
 auto &p=interlace;
 for(int method:{0,1,2,3,4,5,6,7}){
  State best=base;
  p.plan=(int[]){0,1,8,9,4,25,10,0}[method];
  p.width=method==7?1024:256;
  p.generated=p.kept=p.full=p.delta=0;
  double t0=elapsed();p.combine(first,second,r,best,t0+.195);
  printf("%d %d %d %lld %lld %.6f %.10f %.10f %.10f %.10f %d\n",method,p.n,p.full,p.generated,p.kept,elapsed()-t0,points(first),points(second),points(base),points(best),p.delta);
 }
 return 0;
}

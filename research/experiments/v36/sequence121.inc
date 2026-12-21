// Collect local, historical and paired evidence at one instant.
struct Disappear {
 static constexpr int F=16;
 static void attributes(const State&s,const WindowPenalty&w,int i,double step,
                        unsigned seen,unsigned last,double *a){
  int u=s.p[i],v=s.p[i+1];
  double r=1./(.001+38*min(.01,s.invQG));
  double value=(sv(u,v)*s.invQG-.002*rv(u,v))*r;
  double regret=(res[u]+bid[v])*r-value;
  double repl=max(0.,BESTV[u]*r-value)+gammaX*bid[v]*r;
  double scale=1./max(1,recent.count);
  int count=__builtin_popcount(seen);
  double keep=scale*count;
  double mis=min(3,w.D[i]+w.D[i+1]);
  double area=min(i-lo[u],hi[u]-i);
  area=min(area,double(min(i+1-lo[v],hi[v]-i-1)));
  a[0]=1;
  a[1]=step-.5;
  a[2]=keep;
  a[3]=count==0;
  a[4]=count==recent.count;
  a[5]=clamp(value,-2.,2.);
  a[6]=min(1.,rv(u,v)*4.);
  a[7]=clamp(regret,-2.,2.);
  // A job without possible incoming edges carries a sentinel bid during a window excursion.
  a[8]=clamp(repl,-2.,2.);
  a[9]=min(2.,tax[u][v]*r);
  a[10]=mis/3.;
  a[11]=area<3;
  a[12]=clamp(min(area,50.)*.02,-.2,1.);
  a[13]=__builtin_popcount(seen&65535u&~(seen<<1))*.25;
  a[14]=1.;
  a[15]=__builtin_popcount(seen^last)*scale;
 }
};
